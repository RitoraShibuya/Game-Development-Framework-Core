#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "CharacterAnimInstanceBase.generated.h"

class ACharacter;
class ACharacterBase;
class UAnimSequence;

UCLASS()
class GDF_CORE_API UCharacterAnimInstanceBase : public UAnimInstance {
	GENERATED_BODY()

public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GDF|Settings")
	UAnimSequence* IdleAnim;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GDF|Settings")
	UAnimSequence* MoveAnim;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GDF|Settings")
	UAnimSequence* SprintAnim;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GDF|Settings")
	UAnimSequence* JumpAnim;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GDF|Settings")
	UAnimSequence* FallAnim;

	UPROPERTY(BlueprintReadOnly, Category = "GDF|Movement")
	float GroundSpeed;

	UPROPERTY(BlueprintReadOnly, Category = "GDF|Movement")
	bool bIsMoving;

	UPROPERTY(BlueprintReadOnly, Category = "GDF|Movement")
	bool bIsSprinting;

	UPROPERTY(BlueprintReadOnly, Category = "GDF|Movement")
	bool bIsFalling;

	UPROPERTY(BlueprintReadOnly, Category = "GDF|Movement")
	bool bHasJumpAnim;

	UPROPERTY(BlueprintReadOnly, Category = "GDF|Movement")
	bool bHasFallAnim;

	UPROPERTY(BlueprintReadOnly, Category = "GDF|Movement")
	float VelocityX;

	UPROPERTY(BlueprintReadOnly, Category = "GDF|Movement")
	float VelocityY;

	UPROPERTY(EditAnywhere, Category = "GDF|Settings")
	float InterpSpeed = 10.0f;

private:
	UPROPERTY()
	ACharacter* CachedCharacter;

	UPROPERTY()
	ACharacterBase* CachedCharacterBase;

};