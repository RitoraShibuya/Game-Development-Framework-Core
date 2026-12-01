#include "ProjectileBase.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Engine/DamageEvents.h"
#include "GameFramework/Pawn.h"

AProjectileBase::AProjectileBase() {
	PrimaryActorTick.bCanEverTick = false;

	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	RootComponent = BoxCollision;
	BoxCollision->InitBoxExtent(FVector(10.0f, 5.0f, 5.0f));
	BoxCollision->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	BoxCollision->OnComponentHit.AddDynamic(this, &AProjectileBase::OnHit);

	ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ProjectileMesh"));
	ProjectileMesh->SetupAttachment(RootComponent);
	ProjectileMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->UpdatedComponent = BoxCollision;
	ProjectileMovement->ProjectileGravityScale = 0.0f;
}

void AProjectileBase::BeginPlay() {
	Super::BeginPlay();

	ProjectileMovement->InitialSpeed = FlightSpeed;
	ProjectileMovement->MaxSpeed = FlightSpeed;
	ProjectileMovement->Velocity = GetActorForwardVector() * FlightSpeed;
}

void AProjectileBase::OnHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit) {
	if (OtherActor && OtherActor != this && OtherActor != GetInstigator()) {
		FDamageEvent DamageEvent;
		OtherActor->TakeDamage(BaseDamage, DamageEvent, GetInstigatorController(), this);
	}

	Destroy();
}