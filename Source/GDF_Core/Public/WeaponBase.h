#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponBase.generated.h"

class USkeletalMeshComponent;
class AProjectileBase;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnAmmoChangedSignature, int32, CurrentAmmo, int32, MaxAmmo);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnReloadStartedSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnReloadFinishedSignature);

UCLASS()
class GDF_CORE_API AWeaponBase : public AActor {
	GENERATED_BODY()

public:
	AWeaponBase();

	UFUNCTION(BlueprintCallable, Category = "GDF|Weapon")
	virtual void StartFire();

	UFUNCTION(BlueprintCallable, Category = "GDF|Weapon")
	virtual void StopFire();

	UFUNCTION(BlueprintCallable, Category = "GDF|Weapon")
	virtual void Reload();

	UFUNCTION(BlueprintPure, Category = "GDF|Weapon|Ammo")
	int32 GetCurrentAmmo() const { return CurrentAmmo; }

	UFUNCTION(BlueprintPure, Category = "GDF|Weapon|Ammo")
	int32 GetMaxAmmo() const { return MaxAmmo; }

	UFUNCTION(BlueprintPure, Category = "GDF|Weapon|Ammo")
	bool GetIsReloading() const { return bIsReloading; }

	UFUNCTION(BlueprintCallable, Category = "GDF|Weapon|Ammo")
	void SetCurrentAmmo(int32 NewAmmo);

	UFUNCTION(BlueprintCallable, Category = "GDF|Weapon|Ammo")
	void SetMaxAmmo(int32 NewMaxAmmo);

	UPROPERTY(BlueprintAssignable, Category = "GDF|Events")
	FOnAmmoChangedSignature OnAmmoChanged;

	UPROPERTY(BlueprintAssignable, Category = "GDF|Events")
	FOnReloadStartedSignature OnReloadStarted;

	UPROPERTY(BlueprintAssignable, Category = "GDF|Events")
	FOnReloadFinishedSignature OnReloadFinished;

protected:
	virtual void BeginPlay() override;
	virtual void Fire();
	virtual void FinishReload();
	virtual bool CanFire() const;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GDF|Components")
	USkeletalMeshComponent* WeaponMesh;

	UPROPERTY(EditDefaultsOnly, Category = "GDF|Weapon")
	TSubclassOf<AProjectileBase> ProjectileClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GDF|Weapon|Stats")
	float FireRate = 0.1f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GDF|Weapon|Ammo")
	int32 MaxAmmo = 30;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GDF|Weapon|Ammo")
	bool bAutoReload = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GDF|Weapon|Ammo")
	float ReloadTime = 2.0f;

	FTimerHandle FireTimerHandle;
	FTimerHandle ReloadTimerHandle;

	int32 CurrentAmmo;
	bool bIsReloading = false;
};