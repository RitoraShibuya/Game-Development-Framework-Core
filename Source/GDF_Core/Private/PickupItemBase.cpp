#include "PickupItemBase.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "ObjectBase.h"
#include "PlayerBase.h"

APickupItemBase::APickupItemBase( ) {
	OverlapBox = CreateDefaultSubobject<UBoxComponent>( TEXT( "OverlapBox" ) );
	OverlapBox->SetupAttachment( SceneRoot );
	OverlapBox->InitBoxExtent( FVector( 50.0f, 50.0f, 50.0f ) );
	OverlapBox->SetCollisionEnabled( ECollisionEnabled::QueryOnly );
	OverlapBox->SetCollisionResponseToAllChannels( ECR_Ignore );
	OverlapBox->SetCollisionResponseToChannel( ECC_Pawn, ECR_Overlap );
	OverlapBox->SetCanEverAffectNavigation( false );
	MeshComp->SetCanEverAffectNavigation( false );

	OverlapBox->OnComponentBeginOverlap.AddDynamic( this, &APickupItemBase::OnOverlapBegin );
}

void APickupItemBase::BeginPlay( ) {
	Super::BeginPlay( );

}

void APickupItemBase::Tick( float DeltaTime ) {
	Super::Tick( DeltaTime );

}

void APickupItemBase::OnOverlapBegin( UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult ) {
	if ( OtherActor && OtherActor != this ) {
		APlayerBase* PlayerCharacter = Cast<APlayerBase>( OtherActor );

		if ( PlayerCharacter && PlayerCharacter->IsPlayerControlled( ) ) {
			PlayerCharacter->OnItemPickedUp( this );
			OnPlayerOverlap( PlayerCharacter );

			if ( GetAutoDestroyOnPickup( ) ) {
				Destroy( );
			}
		}
	}
}
