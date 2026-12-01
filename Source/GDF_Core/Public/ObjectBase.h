#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ObjectBase.generated.h"

class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class GDF_CORE_API AObjectBase : public AActor
{
	GENERATED_BODY()
	
public:	
	AObjectBase();

	virtual void Tick(float DeltaTime) override;
protected:
	virtual void BeginPlay() override;

	UFUNCTION( BlueprintImplementableEvent, Category = "GDF|Movement" )
	void OnMoveSuccess( );

	UFUNCTION( BlueprintImplementableEvent, Category = "GDF|Movement" )
	void OnPatrolFinished( );

	UFUNCTION( BlueprintCallable, Category = "GDF|Movement" )
	void MoveToNextPoint( float MoveTime );

	UFUNCTION( BlueprintCallable, Category = "GDF|Movement" )
	void MoveToPointByIndex( int32 Index, float MoveTime );

	UFUNCTION( BlueprintCallable, Category = "GDF|Movement" )
	void MoveToRandomPoint( float MoveTime );

	UFUNCTION( BlueprintCallable, Category = "GDF|Movement" )
	void PauseMovement( );

	UFUNCTION( BlueprintCallable, Category = "GDF|Movement" )
	void ResumeMovement( );

	UPROPERTY( VisibleAnywhere, BlueprintReadOnly, Category = "GDF|Components" )
	USceneComponent* SceneRoot;

	UPROPERTY( VisibleAnywhere, BlueprintReadOnly, Category = "GDF|Components" )
	UStaticMeshComponent* MeshComp;

	UPROPERTY( EditAnywhere, BlueprintReadWrite, Category = "GDF|Movement" )
	TArray<AActor*> PatrolPoints;

private:
	int32 CurrentPointIndex; 
	bool bIsMoving;
	bool bIsPaused;
	bool bIsMovingToLastPoint;
	float TotalMoveTime;     
	float CurrentTime;       
	FVector StartLocation;   
	FVector TargetLocation;  
};
