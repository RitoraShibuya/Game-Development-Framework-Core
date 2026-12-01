#include "CombatComponent.h"
#include "GameFramework/Actor.h"
#include "Engine/DamageEvents.h"

UCombatComponent::UCombatComponent() {
	PrimaryComponentTick.bCanEverTick = false;

	InitCapsuleSize(30.0f, 60.0f);

	SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SetCollisionObjectType(ECC_WorldDynamic);
	SetCollisionResponseToAllChannels(ECR_Ignore);
	SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
}

void UCombatComponent::BeginPlay() {
	Super::BeginPlay();

	OnComponentBeginOverlap.AddDynamic(this, &UCombatComponent::OnHitboxOverlap);
}

void UCombatComponent::StartAttack() {
	bIsAttacking = true;
	HitActors.Empty();
	SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void UCombatComponent::StopAttack() {
	bIsAttacking = false;
	SetCollisionEnabled(ECollisionEnabled::NoCollision);
	HitActors.Empty();
}

void UCombatComponent::OnHitboxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) {
	if (!bIsAttacking || !OtherActor || OtherActor == GetOwner() || HitActors.Contains(OtherActor)) {
		return;
	}

	HitActors.Add(OtherActor);

	FDamageEvent DamageEvent;
	float ActualDamage = OtherActor->TakeDamage(BaseDamage, DamageEvent, GetOwner()->GetInstigatorController(), GetOwner());

	OnDamageDealt.Broadcast(OtherActor, ActualDamage);
}