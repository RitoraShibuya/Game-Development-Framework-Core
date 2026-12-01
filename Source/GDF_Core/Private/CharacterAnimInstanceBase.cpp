#include "CharacterAnimInstanceBase.h"
#include "GameFramework/Character.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Animation/AnimSequence.h"
#include "CharacterBase.h"

void UCharacterAnimInstanceBase::NativeInitializeAnimation() {
	Super::NativeInitializeAnimation();

	APawn* Pawn = TryGetPawnOwner();
	if (Pawn) {
		CachedCharacter = Cast<ACharacter>(Pawn);
		CachedCharacterBase = Cast<ACharacterBase>(Pawn);
	}
}

void UCharacterAnimInstanceBase::NativeUpdateAnimation(float DeltaSeconds) {
	Super::NativeUpdateAnimation(DeltaSeconds);

	if (!CachedCharacter) return;

	FVector Velocity = CachedCharacter->GetVelocity();
	FRotator Rotation = CachedCharacter->GetActorRotation();
	FVector RelativeVelocity = Rotation.UnrotateVector(Velocity);

	VelocityX = FMath::FInterpTo(VelocityX, RelativeVelocity.X, DeltaSeconds, InterpSpeed);
	VelocityY = FMath::FInterpTo(VelocityY, RelativeVelocity.Y, DeltaSeconds, InterpSpeed);
	GroundSpeed = Velocity.Length();
	bIsMoving = (GroundSpeed > 3.0f);

	bIsFalling = CachedCharacter->GetCharacterMovement()->IsFalling();

	bHasJumpAnim = IsValid(JumpAnim);
	bHasFallAnim = IsValid(FallAnim);

	if (CachedCharacterBase) {
		bIsSprinting = CachedCharacterBase->GetIsSprinting();
	}
	else {
		bIsSprinting = false;
	}
}