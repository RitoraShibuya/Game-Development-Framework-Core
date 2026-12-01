#include "PlayerBase.h"
#include "CharacterBase.h" 
#include "Engine/World.h"
#include "Engine/OverlapResult.h"
#include "InteractInterface.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/PlayerController.h"

APlayerBase::APlayerBase() {
	PrimaryActorTick.bCanEverTick = true;
}

void APlayerBase::BeginPlay() {
	Super::BeginPlay();

	if (APlayerController* PC = Cast<APlayerController>(GetController())) {
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer())) {
			if (UInputMappingContext* IMC = GetMappingContext()) {
				Subsystem->AddMappingContext(IMC, 0);
			}
		}
	}
}

void APlayerBase::Tick(float DeltaTime) {
	Super::Tick(DeltaTime);
}

void APlayerBase::Respawn() {
	Super::Respawn();

	if (bIsSprinting) {
		StopSprint();
	}
}

UInputMappingContext* APlayerBase::GetMappingContext() const {
	return DefaultMappingContext;
}

void APlayerBase::Interact() {
	FVector SphereCenter = GetActorLocation() + (GetActorForwardVector() * InteractDistance);
	FCollisionShape SphereShape = FCollisionShape::MakeSphere(InteractRadius);
	TArray<FOverlapResult> OverlapResults;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	bool bHit = GetWorld()->OverlapMultiByChannel(
		OverlapResults,
		SphereCenter,
		FQuat::Identity,
		InteractChannel,
		SphereShape,
		QueryParams
	);

	if (bHit) {
		for (const FOverlapResult& Result : OverlapResults) {
			AActor* HitActor = Result.GetActor();
			if (HitActor->Implements<UInteractInterface>()) {
				IInteractInterface::Execute_Interact(HitActor, this);
				OnInteractSuccess(HitActor);
				break;
			}
		}
	}
}