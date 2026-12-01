#include "RespawnPointBase.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "PlayerBase.h"

ARespawnPointBase::ARespawnPointBase( ) {
	OverlapBox = CreateDefaultSubobject<UBoxComponent>( TEXT( "OverlapBox" ) );
	OverlapBox->SetupAttachment( SceneRoot );
	OverlapBox->InitBoxExtent( FVector( 50.0f, 50.0f, 50.0f ) );
	OverlapBox->SetCollisionEnabled( ECollisionEnabled::QueryOnly );
	OverlapBox->SetCollisionResponseToAllChannels( ECR_Ignore );
	OverlapBox->SetCollisionResponseToChannel( ECC_Pawn, ECR_Overlap );

	OverlapBox->OnComponentBeginOverlap.AddDynamic( this, &ARespawnPointBase::OnOverlapBegin );
}

void ARespawnPointBase::BeginPlay( ) {
	Super::BeginPlay( );

}

void ARespawnPointBase::Tick( float DeltaTime ) {
	Super::Tick( DeltaTime );

}

void ARespawnPointBase::OnOverlapBegin( UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult ) {
	if ( OtherActor && OtherActor != this ) {
		APlayerBase* PlayerCharacter = Cast<APlayerBase>( OtherActor );

		if ( PlayerCharacter && PlayerCharacter->IsPlayerControlled( ) ) {
			PlayerCharacter->SetRespawnPoint( GetActorTransform( ) );
			OnPlayerOverlap( PlayerCharacter );
		}
	}
}