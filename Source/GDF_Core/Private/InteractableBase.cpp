#include "InteractableBase.h"
#include "ObjectBase.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"

AInteractableBase::AInteractableBase()
{
	PrimaryActorTick.bCanEverTick = true;
	InteractBox = CreateDefaultSubobject<UBoxComponent>( TEXT( "InteractBox" ) );
	InteractBox->SetupAttachment( RootComponent );
	InteractBox->InitBoxExtent( FVector( 50.0f, 50.0f, 50.0f ) );
	InteractBox->SetCollisionResponseToAllChannels( ECR_Ignore );
	InteractBox->SetCollisionResponseToChannel( ECC_GameTraceChannel1, ECR_Block );
}

void AInteractableBase::BeginPlay()
{
	Super::BeginPlay();
	
}

void AInteractableBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AInteractableBase::Interact_Implementation( AActor* Interactor ) {
	OnInteract( Interactor );
}

