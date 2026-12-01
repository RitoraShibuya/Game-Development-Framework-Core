#pragma once

#include "CoreMinimal.h"
#include "Components/CapsuleComponent.h"
#include "CombatComponent.generated.h"

class AActor;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnDamageDealtSignature, AActor*, HitActor, float, DamageAmount);

UCLASS(ClassGroup = (GDF), meta = (BlueprintSpawnableComponent))
class GDF_CORE_API UCombatComponent : public UCapsuleComponent {
	GENERATED_BODY()

public:
	UCombatComponent();

	UFUNCTION(BlueprintCallable, Category = "GDF|Combat")
	void StartAttack();

	UFUNCTION(BlueprintCallable, Category = "GDF|Combat")
	void StopAttack();

	UFUNCTION(BlueprintCallable, Category = "GDF|Combat")
	void SetBaseDamage(float NewDamage) { BaseDamage = NewDamage; }

	UFUNCTION(BlueprintPure, Category = "GDF|Combat")
	float GetBaseDamage() const { return BaseDamage; }

	UFUNCTION(BlueprintPure, Category = "GDF|Combat")
	bool GetIsAttacking() const { return bIsAttacking; }

	UPROPERTY(BlueprintAssignable, Category = "GDF|Events")
	FOnDamageDealtSignature OnDamageDealt;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GDF|Combat")
	float BaseDamage = 10.0f;

private:
	UFUNCTION()
	void OnHitboxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UPROPERTY()
	TArray<AActor*> HitActors;

	bool bIsAttacking = false;
};