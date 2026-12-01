#include "CharacterBase.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "TimerManager.h"

ACharacterBase::ACharacterBase() {
	PrimaryActorTick.bCanEverTick = true;

	MaxHealth = 100.f;
	CurrentHealth = MaxHealth;
}

void ACharacterBase::BeginPlay() {
	Super::BeginPlay();

	SetHealth(MaxHealth);
	CurrentStamina = MaxStamina;
	bIsDead = false;
	CurrentRespawnTransform = GetActorTransform();

	if (UCameraComponent* Camera = GetComponentByClass<UCameraComponent>()) {
		InitialCameraParent = Camera->GetAttachParent();
		InitialCameraSocketName = Camera->GetAttachSocketName();
		InitialCameraRelativeTransform = Camera->GetRelativeTransform();
	}

	if (UCharacterMovementComponent* MovementComp = GetCharacterMovement()) {
		MovementComp->MaxWalkSpeed = WalkSpeed;
	}
}

void ACharacterBase::Tick(float DeltaTime) {
	Super::Tick(DeltaTime);

	if (bUseStamina) {
		if (bIsSprinting) {
			CurrentStamina -= StaminaConsumeRate * DeltaTime;
			CurrentStamina = FMath::Clamp(CurrentStamina, 0.0f, MaxStamina);

			if (CurrentStamina <= 0.0f) {
				StopSprint();
			}
		}
		else {
			CurrentStamina += StaminaRegenRate * DeltaTime;
			CurrentStamina = FMath::Clamp(CurrentStamina, 0.0f, MaxStamina);
		}
	}
}

float ACharacterBase::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) {
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	if (bIsDead || ActualDamage <= 0.f) {
		return 0.f;
	}

	SetHealth(CurrentHealth - ActualDamage);
	OnTookDamage(ActualDamage, DamageCauser);

	if (CurrentHealth <= 0.f) {
		CurrentHealth = 0.f;
		bIsDead = true;
		OnDied();
	}

	return ActualDamage;
}

void ACharacterBase::Jump() {
	if (bUseStamina) {
		if (CurrentStamina >= JumpStaminaCost) {
			CurrentStamina -= JumpStaminaCost;
			Super::Jump();
		}
	}
	else {
		Super::Jump();
	}
}

void ACharacterBase::StartSprint() {
	UCharacterMovementComponent* MovementComp = GetCharacterMovement();
	if (bUseStamina && CurrentStamina <= 0.0f) {
		return;
	}

	if (MovementComp && !bIsSprinting) {
		bIsSprinting = true;
		MovementComp->MaxWalkSpeed = SprintSpeed;
	}
}

void ACharacterBase::StopSprint() {
	UCharacterMovementComponent* MovementComp = GetCharacterMovement();
	if (MovementComp) {
		bIsSprinting = false;
		MovementComp->MaxWalkSpeed = WalkSpeed;
	}
}

void ACharacterBase::SetWalkSpeed(float NewWalkSpeed) {
	WalkSpeed = NewWalkSpeed;

	if (!bIsSprinting) {
		if (UCharacterMovementComponent* MovementComp = GetCharacterMovement()) {
			MovementComp->MaxWalkSpeed = WalkSpeed;
		}
	}
}

void ACharacterBase::SetSprintSpeed(float NewSprintSpeed) {
	SprintSpeed = NewSprintSpeed;

	if (bIsSprinting) {
		if (UCharacterMovementComponent* MovementComp = GetCharacterMovement()) {
			MovementComp->MaxWalkSpeed = SprintSpeed;
		}
	}
}

void ACharacterBase::Die(float WaitTime, bool bEnableRespawn, bool bEnableRagdoll) {
	if (APlayerController* PC = Cast<APlayerController>(GetController())) {
		DisableInput(PC);
	}

	if (UCameraComponent* Camera = GetComponentByClass<UCameraComponent>()) {
		Camera->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
	}

	if (bEnableRagdoll) {
		GetCapsuleComponent()->SetCollisionResponseToAllChannels(ECR_Ignore);
		GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
		GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Block);

		if (USkeletalMeshComponent* CharacterMesh = GetMesh()) {
			CharacterMesh->SetCollisionProfileName(TEXT("Ragdoll"));
			CharacterMesh->SetSimulatePhysics(true);
		}
	}

	if (bEnableRespawn) {
		GetWorldTimerManager().SetTimer(
			RespawnTimerHandle,
			this,
			&ACharacterBase::Respawn,
			WaitTime,
			false
		);
	}
	else {
		SetLifeSpan(WaitTime);
	}
}

void ACharacterBase::Respawn() {
	GetCapsuleComponent()->SetCollisionProfileName(TEXT("Pawn"));

	if (USkeletalMeshComponent* CharacterMesh = GetMesh()) {
		CharacterMesh->SetSimulatePhysics(false);
		CharacterMesh->SetCollisionProfileName(TEXT("CharacterMesh"));
		CharacterMesh->AttachToComponent(GetCapsuleComponent(), FAttachmentTransformRules::SnapToTargetNotIncludingScale);
		CharacterMesh->SetRelativeLocationAndRotation(FVector(0.f, 0.f, -90.f), FRotator(0.f, -90.f, 0.f));
	}

	if (UCameraComponent* Camera = GetComponentByClass<UCameraComponent>()) {
		if (InitialCameraParent) {
			Camera->AttachToComponent(InitialCameraParent, FAttachmentTransformRules::KeepRelativeTransform, InitialCameraSocketName);
			Camera->SetRelativeTransform(InitialCameraRelativeTransform);
		}
	}

	if (UCharacterMovementComponent* MoveComp = GetCharacterMovement()) {
		MoveComp->SetDefaultMovementMode();
		MoveComp->Velocity = FVector::ZeroVector;
	}

	SetActorTransform(CurrentRespawnTransform, false, nullptr, ETeleportType::TeleportPhysics);

	bIsDead = false;
	SetHealth(MaxHealth);

	if (APlayerController* PC = Cast<APlayerController>(GetController())) {
		EnableInput(PC);
	}

	OnRespawned();
}

void ACharacterBase::SetHealth(float NewHealth) {
	CurrentHealth = FMath::Clamp(NewHealth, 0.0f, MaxHealth);
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
}

void ACharacterBase::SetMaxHealth(float NewMaxHealth) {
	MaxHealth = FMath::Max(NewMaxHealth, 1.0f);
	CurrentHealth = FMath::Clamp(CurrentHealth, 0.0f, MaxHealth);
	OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
}

void ACharacterBase::AddHealth(float Amount) {
	SetHealth(CurrentHealth + Amount);
}

void ACharacterBase::SetMaxStamina(float NewMaxStamina) {
	MaxStamina = FMath::Max(NewMaxStamina, 1.0f);
	CurrentStamina = FMath::Clamp(CurrentStamina, 0.0f, MaxStamina);
}

void ACharacterBase::SetStamina(float NewStamina) {
	CurrentStamina = FMath::Clamp(NewStamina, 0.0f, MaxStamina);
}

void ACharacterBase::AddStamina(float Amount) {
	SetStamina(CurrentStamina + Amount);
}