#include "WeaponBase.h"
#include "ProjectileBase.h"
#include "Components/SkeletalMeshComponent.h"
#include "TimerManager.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"

AWeaponBase::AWeaponBase() {
	PrimaryActorTick.bCanEverTick = false;

	WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
	RootComponent = WeaponMesh;
}

void AWeaponBase::BeginPlay() {
	Super::BeginPlay();

	CurrentAmmo = MaxAmmo;
}

void AWeaponBase::StartFire() {
	if (bIsReloading) return;

	if (!CanFire() && bAutoReload) {
		Reload();
		return;
	}

	Fire();
	GetWorldTimerManager().SetTimer(FireTimerHandle, this, &AWeaponBase::Fire, FireRate, true);
}

void AWeaponBase::StopFire() {
	GetWorldTimerManager().ClearTimer(FireTimerHandle);
}

void AWeaponBase::Reload() {
	if (bIsReloading || CurrentAmmo >= MaxAmmo) return;

	StopFire();
	bIsReloading = true;
	OnReloadStarted.Broadcast();

	GetWorldTimerManager().SetTimer(ReloadTimerHandle, this, &AWeaponBase::FinishReload, ReloadTime, false);
}

bool AWeaponBase::CanFire() const {
	return CurrentAmmo > 0 && !bIsReloading;
}

void AWeaponBase::Fire() {
	if (!CanFire()) {
		StopFire();
		if (bAutoReload) {
			Reload();
		}
		return;
	}

	SetCurrentAmmo(CurrentAmmo - 1);

	if (ProjectileClass) {
		FTransform SpawnTransform = WeaponMesh->GetSocketTransform(TEXT("MuzzleFlash"));

		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = Cast<APawn>(GetOwner());

		GetWorld()->SpawnActor<AProjectileBase>(ProjectileClass, SpawnTransform, SpawnParams);
	}
}

void AWeaponBase::FinishReload() {
	bIsReloading = false;
	SetCurrentAmmo(MaxAmmo);
	OnReloadFinished.Broadcast();
}

void AWeaponBase::SetCurrentAmmo(int32 NewAmmo) {
	CurrentAmmo = FMath::Clamp(NewAmmo, 0, MaxAmmo);
	OnAmmoChanged.Broadcast(CurrentAmmo, MaxAmmo);
}

void AWeaponBase::SetMaxAmmo(int32 NewMaxAmmo) {
	MaxAmmo = FMath::Max(NewMaxAmmo, 1);
	CurrentAmmo = FMath::Clamp(CurrentAmmo, 0, MaxAmmo);
	OnAmmoChanged.Broadcast(CurrentAmmo, MaxAmmo);
}