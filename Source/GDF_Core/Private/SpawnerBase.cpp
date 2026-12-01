#include "SpawnerBase.h"
#include "DrawDebugHelpers.h"

ASpawnerBase::ASpawnerBase( ) {
	PrimaryActorTick.bCanEverTick = false;

	SpawnArea = CreateDefaultSubobject<UBoxComponent>(TEXT("SpawnArea"));
	SpawnArea->SetupAttachment(RootComponent);

	SpawnArea->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SpawnArea->SetCollisionResponseToAllChannels(ECR_Ignore);
	SpawnArea->SetBoxExtent(FVector(500.f, 500.f, 100.f));
	SpawnArea->ShapeColor = FColor::Green;
}

void ASpawnerBase::BeginPlay( ) {
	Super::BeginPlay( );

	if ( bShowDebugVolume ) {
		DrawDebugBox( GetWorld( ), SpawnArea->GetComponentLocation( ), SpawnArea->GetScaledBoxExtent( ), SpawnArea->GetComponentQuat( ), FColor::Green, true, -1.0f, 0, 2.0f );
	}

	if ( bAutoStartSpawning ) {
		StartSpawning( );
	}
}

void ASpawnerBase::StartSpawning( float InSpawnInterval, int32 InSpawnCountAtOnce ) {
	if ( InSpawnInterval > 0.0f ) {
		SpawnInterval = InSpawnInterval;
	}

	if ( InSpawnCountAtOnce > 0 ) {
		SpawnCountAtOnce = InSpawnCountAtOnce;
	}

	bIsSpawningEnabled = true;
	UpdateSpawningState( );
}

void ASpawnerBase::StopSpawning( ) {
	bIsSpawningEnabled = false;
	UpdateSpawningState( );
}

void ASpawnerBase::UpdateSpawningState( ) {
	bool bCanSpawn = true;

	if ( MaxTotalSpawns > 0 && TotalSpawnedCount >= MaxTotalSpawns ) {
		bCanSpawn = false;
	}

	if ( MaxConcurrentSpawns > 0 && ActiveActors.Num( ) >= MaxConcurrentSpawns ) {
		bCanSpawn = false;
	}

	bool bShouldTimerBeActive = bIsSpawningEnabled && bCanSpawn;
	bool bIsTimerActive = GetWorld( ) && GetWorld( )->GetTimerManager( ).IsTimerActive( SpawnTimerHandle );

	if ( bShouldTimerBeActive && !bIsTimerActive ) {
		GetWorld( )->GetTimerManager( ).SetTimer( SpawnTimerHandle, this, &ASpawnerBase::OnSpawnTimerTriggered, SpawnInterval, true );
	} else if ( !bShouldTimerBeActive && bIsTimerActive ) {
		GetWorld( )->GetTimerManager( ).ClearTimer( SpawnTimerHandle );
	}
}

void ASpawnerBase::OnSpawnTimerTriggered( ) {
	for ( int32 i = 0; i < SpawnCountAtOnce; ++i ) {
		if ( MaxTotalSpawns > 0 && TotalSpawnedCount >= MaxTotalSpawns ) break;
		if ( MaxConcurrentSpawns > 0 && ActiveActors.Num( ) >= MaxConcurrentSpawns ) break;

		SpawnRandomObject( );
	}

	UpdateSpawningState( );
}

FVector ASpawnerBase::GetRandomSpawnLocation( ) const {
	FVector Origin = SpawnArea->GetComponentLocation( );
	FVector Extent = SpawnArea->GetScaledBoxExtent( );

	return Origin + FVector(
		FMath::RandRange( -Extent.X, Extent.X ),
		FMath::RandRange( -Extent.Y, Extent.Y ),
		FMath::RandRange( -Extent.Z, Extent.Z )
	);
}

TSubclassOf<AActor> ASpawnerBase::GetRandomClassToSpawn( ) const {
	if ( SpawnItems.IsEmpty( ) ) {
		return nullptr;
	}

	float TotalWeight = 0.f;
	for ( const FSpawnProbabilityInfo& Item : SpawnItems ) {
		TotalWeight += FMath::Max( 0.f, Item.SpawnWeight );
	}

	if ( TotalWeight <= 0.f ) {
		return nullptr;
	}

	float RandomValue = FMath::FRandRange( 0.f, TotalWeight );
	float CurrentWeight = 0.f;

	for ( const FSpawnProbabilityInfo& Item : SpawnItems ) {
		CurrentWeight += FMath::Max( 0.f, Item.SpawnWeight );
		if ( RandomValue <= CurrentWeight ) {
			return Item.SpawnClass;
		}
	}

	return SpawnItems.Last( ).SpawnClass;
}

void ASpawnerBase::SpawnRandomObject( ) {
	TSubclassOf<AActor> ClassToSpawn = GetRandomClassToSpawn( );

	if ( ClassToSpawn != nullptr && GetWorld( ) != nullptr ) {
		FVector SpawnLocation = GetRandomSpawnLocation( );
		FRotator SpawnRotation = FRotator::ZeroRotator;

		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		AActor* SpawnedActor = GetWorld( )->SpawnActor<AActor>( ClassToSpawn, SpawnLocation, SpawnRotation, SpawnParams );

		if ( SpawnedActor != nullptr ) {
			SpawnedActor->OnDestroyed.AddDynamic( this, &ASpawnerBase::OnSpawnedActorDestroyed );
			ActiveActors.Add( SpawnedActor );
			TotalSpawnedCount++;

			OnActorSpawned( SpawnedActor );
		}
	}
}

void ASpawnerBase::OnSpawnedActorDestroyed( AActor* DestroyedActor ) {
	ActiveActors.Remove( DestroyedActor );
	UpdateSpawningState( );
}

void ASpawnerBase::AddSpawnItem( TSubclassOf<AActor> SpawnClass, float SpawnWeight ) {
	if ( SpawnClass != nullptr ) {
		FSpawnProbabilityInfo NewItem;
		NewItem.SpawnClass = SpawnClass;
		NewItem.SpawnWeight = FMath::Max( 0.0f, SpawnWeight );
		SpawnItems.Add( NewItem );
	}
}

void ASpawnerBase::RemoveSpawnItem( TSubclassOf<AActor> SpawnClass ) {
	if ( SpawnClass != nullptr ) {
		SpawnItems.RemoveAll( [ SpawnClass ] ( const FSpawnProbabilityInfo& Item ) {
			return Item.SpawnClass == SpawnClass;
		} );
	}
}

void ASpawnerBase::SetMaxTotalSpawns( int32 NewMaxTotalSpawns ) {
	if ( NewMaxTotalSpawns >= 0 ) {
		MaxTotalSpawns = NewMaxTotalSpawns;
		UpdateSpawningState( );
	}
}

void ASpawnerBase::SetMaxConcurrentSpawns( int32 NewMaxConcurrentSpawns ) {
	if ( NewMaxConcurrentSpawns >= 0 ) {
		MaxConcurrentSpawns = NewMaxConcurrentSpawns;
		UpdateSpawningState( );
	}
}