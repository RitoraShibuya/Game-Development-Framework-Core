#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "CharacterBase.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChangedSignature, float, CurrentHealth, float, MaxHealth);

UCLASS()
class GDF_CORE_API ACharacterBase : public ACharacter {
	GENERATED_BODY()

public:
	ACharacterBase();
	virtual void Tick(float DeltaTime) override;

	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

	UFUNCTION(BlueprintImplementableEvent, Category = "GDF|Damage")
	void OnTookDamage(float DamageAmount, AActor* DamageCauser);

	UFUNCTION(BlueprintCallable, Category = "GDF|Respawn")
	void Die(float WaitTime, bool bEnableRespawn = true, bool bEnableRagdoll = true);

	UFUNCTION(BlueprintImplementableEvent, Category = "GDF|Respawn")
	void OnDied();

	UFUNCTION(BlueprintImplementableEvent, Category = "GDF|Respawn")
	void OnRespawned();

	UFUNCTION(BlueprintCallable, Category = "GDF|Respawn")
	void SetRespawnPoint(const FTransform& NewTransform) { CurrentRespawnTransform = NewTransform; }

	UFUNCTION(BlueprintPure, Category = "GDF|Respawn")
	FTransform GetRespawnPoint() const { return CurrentRespawnTransform; }

	UFUNCTION(BlueprintCallable, Category = "GDF|Stats")
	void SetMaxHealth(float NewMaxHealth);

	UFUNCTION(BlueprintCallable, Category = "GDF|Stats")
	void SetHealth(float NewHealth);

	UFUNCTION(BlueprintCallable, Category = "GDF|Stats")
	void AddHealth(float Amount);

	UFUNCTION(BlueprintCallable, Category = "GDF|Stats")
	void SetIsDead(bool bNewIsDead) { bIsDead = bNewIsDead; }

	UFUNCTION(BlueprintPure, Category = "GDF|Stats")
	float GetMaxHealth() const { return MaxHealth; }

	UFUNCTION(BlueprintPure, Category = "GDF|Stats")
	float GetHealth() const { return CurrentHealth; }

	UFUNCTION(BlueprintPure, Category = "GDF|Stats")
	bool GetIsDead() const { return bIsDead; }

	UFUNCTION(BlueprintCallable, Category = "GDF|Stamina")
	void SetUseStamina(bool bNewUseStamina) { bUseStamina = bNewUseStamina; }

	UFUNCTION(BlueprintCallable, Category = "GDF|Stamina")
	void SetMaxStamina(float NewMaxStamina);

	UFUNCTION(BlueprintCallable, Category = "GDF|Stats")
	void SetStamina(float NewStamina);

	UFUNCTION(BlueprintCallable, Category = "GDF|Stats")
	void AddStamina(float Amount);

	UFUNCTION(BlueprintCallable, Category = "GDF|Stamina")
	void SetStaminaConsumeRate(float NewConsumeRate) { StaminaConsumeRate = NewConsumeRate; }

	UFUNCTION(BlueprintCallable, Category = "GDF|Stamina")
	void SetStaminaRegenRate(float NewRegenRate) { StaminaRegenRate = NewRegenRate; }

	UFUNCTION(BlueprintCallable, Category = "GDF|Stamina")
	void SetJumpStaminaCost(float NewCost) { JumpStaminaCost = NewCost; }

	UFUNCTION(BlueprintPure, Category = "GDF|Stamina")
	float GetMaxStamina() const { return MaxStamina; }

	UFUNCTION(BlueprintPure, Category = "GDF|Stamina")
	float GetStamina() const { return CurrentStamina; }

	UFUNCTION(BlueprintPure, Category = "GDF|Movement")
	bool GetIsSprinting() const { return bIsSprinting; }

	UFUNCTION(BlueprintCallable, Category = "GDF|Movement")
	void StartSprint();

	UFUNCTION(BlueprintCallable, Category = "GDF|Movement")
	void StopSprint();

	UFUNCTION(BlueprintCallable, Category = "GDF|Movement")
	void SetWalkSpeed(float NewWalkSpeed);

	UFUNCTION(BlueprintCallable, Category = "GDF|Movement")
	void SetSprintSpeed(float NewSprintSpeed);

	UFUNCTION(BlueprintPure, Category = "GDF|Movement")
	float GetWalkSpeed() const { return WalkSpeed; }

	UFUNCTION(BlueprintPure, Category = "GDF|Movement")
	float GetSprintSpeed() const { return SprintSpeed; }

	virtual void Respawn();
	virtual void Jump() override;

	UPROPERTY(BlueprintAssignable, Category = "GDF|Events")
	FOnHealthChangedSignature OnHealthChanged;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "GDF|Stats")
	float MaxHealth;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GDF|Movement")
	float WalkSpeed = 600.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GDF|Movement")
	float SprintSpeed = 1200.0f;

	UPROPERTY(EditAnywhere, Category = "GDF|Stamina")
	bool bUseStamina = false;

	UPROPERTY(EditAnywhere, Category = "GDF|Stamina", meta = (EditCondition = "bUseStamina"))
	float MaxStamina = 100.0f;

	UPROPERTY(EditAnywhere, Category = "GDF|Stamina", meta = (EditCondition = "bUseStamina"))
	float StaminaConsumeRate = 20.0f;

	UPROPERTY(EditAnywhere, Category = "GDF|Stamina", meta = (EditCondition = "bUseStamina"))
	float StaminaRegenRate = 15.0f;

	UPROPERTY(EditAnywhere, Category = "GDF|Stamina", meta = (EditCondition = "bUseStamina"))
	float JumpStaminaCost = 15.0f;

	UPROPERTY()
	USceneComponent* InitialCameraParent;

	FTransform InitialCameraRelativeTransform;
	FName InitialCameraSocketName;
	FTransform CurrentRespawnTransform;
	FTimerHandle RespawnTimerHandle;
	float CurrentStamina;
	float CurrentHealth;
	bool bIsDead;
	bool bIsSprinting = false;

private:

};