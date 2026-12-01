#pragma once

#include "CoreMinimal.h"
#include "ObjectBase.h"
#include "Engine/TimerHandle.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Math/UnrealMathUtility.h"
#include "GameFramework/Actor.h"
#include "Components/BoxComponent.h"
#include "Components/SceneComponent.h"
#include "SpawnerBase.generated.h"

USTRUCT( BlueprintType )
struct FSpawnProbabilityInfo {
	GENERATED_BODY( )

	UPROPERTY( EditAnywhere, Category = "GDF|Spawn" )
	TSubclassOf<AActor> SpawnClass;

	UPROPERTY( EditAnywhere, Category = "GDF|Spawn", meta = ( ClampMin = "0.0" ) )
	float SpawnWeight = 1.0f;
};

UCLASS( )
class GDF_CORE_API ASpawnerBase : public AObjectBase {
	GENERATED_BODY( )

public:
	ASpawnerBase( );

protected:
	virtual void BeginPlay( ) override;

	UFUNCTION( BlueprintImplementableEvent, Category = "GDF|Spawn" )
	void OnActorSpawned( AActor* SpawnedObject );

	UFUNCTION( BlueprintCallable, Category = "GDF|Spawn" )
	void StartSpawning( float InSpawnInterval = 0.0f, int32 InSpawnCountAtOnce = 0 );

	UFUNCTION( BlueprintCallable, Category = "GDF|Spawn" )
	void StopSpawning( );

	UPROPERTY( VisibleAnywhere, BlueprintReadOnly, Category = "GDF|Spawn" )
	UBoxComponent* SpawnArea;

	UPROPERTY( EditAnywhere, Category = "GDF|Spawn", meta = ( ClampMin = "0.1" ) )
	float SpawnInterval = 1.0f;

	UPROPERTY( EditAnywhere, Category = "GDF|Spawn", meta = ( ClampMin = "1" ) )
	int32 SpawnCountAtOnce = 1;

	UPROPERTY( EditAnywhere, Category = "GDF|Spawn" )
	TArray<FSpawnProbabilityInfo> SpawnItems;

	UPROPERTY( EditAnywhere, Category = "GDF|Spawn", meta = ( ClampMin = "0" ) )
	int32 MaxTotalSpawns = 0;

	UPROPERTY( EditAnywhere, Category = "GDF|Spawn", meta = ( ClampMin = "0" ) )
	int32 MaxConcurrentSpawns = 0;

	UPROPERTY( EditAnywhere, Category = "GDF|Spawn" )
	bool bAutoStartSpawning = true;

	UPROPERTY( EditAnywhere, Category = "GDF|Spawn|Debug" )
	bool bShowDebugVolume = false;

public:
	UFUNCTION( BlueprintCallable, Category = "GDF|Spawn" )
	void AddSpawnItem( TSubclassOf<AActor> SpawnClass, float SpawnWeight = 1.0f );

	UFUNCTION( BlueprintCallable, Category = "GDF|Spawn" )
	void RemoveSpawnItem( TSubclassOf<AActor> SpawnClass );

	UFUNCTION( BlueprintPure, Category = "GDF|Spawn" )
	float GetSpawnInterval( ) const { return SpawnInterval; }

	UFUNCTION( BlueprintCallable, Category = "GDF|Spawn" )
	void SetSpawnInterval( float NewInterval ) {
		SpawnInterval = FMath::Max( 0.1f, NewInterval );

		if ( GetWorld( ) && GetWorld( )->GetTimerManager( ).IsTimerActive( SpawnTimerHandle ) ) {
			GetWorld( )->GetTimerManager( ).SetTimer( SpawnTimerHandle, this, &ASpawnerBase::OnSpawnTimerTriggered, SpawnInterval, true );
		}
	}

	UFUNCTION( BlueprintPure, Category = "GDF|Spawn" )
	int32 GetSpawnCountAtOnce( ) const { return SpawnCountAtOnce; }

	UFUNCTION( BlueprintCallable, Category = "GDF|Spawn" )
	void SetSpawnCountAtOnce( int32 NewCount ) { SpawnCountAtOnce = FMath::Max( 1, NewCount ); }

	UFUNCTION( BlueprintPure, Category = "GDF|Spawn" )
	int32 GetMaxTotalSpawns( ) const { return MaxTotalSpawns; }

	UFUNCTION( BlueprintCallable, Category = "GDF|Spawn" )
	void SetMaxTotalSpawns( int32 NewMaxTotalSpawns );

	UFUNCTION( BlueprintPure, Category = "GDF|Spawn" )
	int32 GetMaxConcurrentSpawns( ) const { return MaxConcurrentSpawns; }

	UFUNCTION( BlueprintCallable, Category = "GDF|Spawn" )
	void SetMaxConcurrentSpawns( int32 NewMaxConcurrentSpawns );

private:
	FTimerHandle SpawnTimerHandle;

	int32 TotalSpawnedCount = 0;
	bool bIsSpawningEnabled = false;

	UPROPERTY( )
	TArray<AActor*> ActiveActors;

	void OnSpawnTimerTriggered( );
	FVector GetRandomSpawnLocation( ) const;
	TSubclassOf<AActor> GetRandomClassToSpawn( ) const;

	void SpawnRandomObject( );
	void UpdateSpawningState( );

	UFUNCTION( )
	void OnSpawnedActorDestroyed( AActor* DestroyedActor );
};