#pragma once

#include "CoreMinimal.h"
#include "CharacterBase.h"
#include "AITypes.h"
#include "Perception/AIPerceptionTypes.h"
#include "AIController.h"
#include "EnemyBase.generated.h"

class UAIPerceptionComponent;
class UAISenseConfig_Sight;
struct FPathFollowingResult;

UCLASS()
class GDF_CORE_API AEnemyBase : public ACharacterBase {
	GENERATED_BODY()

public:
	AEnemyBase();
	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;
	virtual void PossessedBy(AController* NewController) override;

	UFUNCTION(BlueprintImplementableEvent, Category = "GDF|AI")
	void OnFoundPawn(APawn* Pawn);

	UFUNCTION(BlueprintImplementableEvent, Category = "GDF|AI")
	void OnLostPawn(APawn* Pawn);

	UFUNCTION(BlueprintImplementableEvent, Category = "GDF|AI|Movement")
	void OnMoveSuccess();

	UFUNCTION(BlueprintImplementableEvent, Category = "GDF|AI|Movement")
	void OnMoveFailed();

	UFUNCTION(BlueprintImplementableEvent, Category = "GDF|AI|Movement")
	void OnPatrolFinished();

	UFUNCTION(BlueprintImplementableEvent, Category = "GDF|AI|Chase")
	void OnChaseSuccess();

	UFUNCTION(BlueprintImplementableEvent, Category = "GDF|AI|Chase")
	void OnChaseFailed();

	UFUNCTION(BlueprintCallable, Category = "GDF|AI|Movement")
	void StopAI();

	UFUNCTION(BlueprintCallable, Category = "GDF|AI|Movement")
	void MoveToNextPatrolPoint(float AcceptanceRadius = -1.0f);

	UFUNCTION(BlueprintCallable, Category = "GDF|AI|Movement")
	void MoveToPatrolPointByIndex(int32 Index, float AcceptanceRadius = -1.0f);

	UFUNCTION(BlueprintCallable, Category = "GDF|AI|Movement")
	void MoveToRandomPatrolPoint(float AcceptanceRadius = -1.0f);

	UFUNCTION(BlueprintCallable, Category = "GDF|AI|Movement")
	void MoveToRandomLocation(float AcceptanceRadius = -1.0f);

	UFUNCTION(BlueprintCallable, Category = "GDF|AI|Chase")
	void ChaseTarget(AActor* TargetActor, float AcceptanceRadius = -1.0f);

	UFUNCTION(BlueprintCallable, Category = "GDF|AI|Movement")
	void AddPatrolPoint(AActor* NewPoint);

	UFUNCTION(BlueprintCallable, Category = "GDF|AI|Movement")
	void RemovePatrolPoint(AActor* PointToRemove);

	UFUNCTION(BlueprintCallable, Category = "GDF|AI|Movement")
	void ClearPatrolPoints();

	UPROPERTY(VisibleAnywhere, Category = "GDF|AI")
	UAIPerceptionComponent* AIPerceptionComp;

	UPROPERTY()
	UAISenseConfig_Sight* SightConfig;

	UPROPERTY()
	AAIController* CachedAICon;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GDF|AI|Movement")
	TArray<AActor*> PatrolPoints;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GDF|AI|Roaming")
	float DefaultRoamingRadius = 1000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GDF|AI|Movement")
	float DefaultPatrolAcceptanceRadius = 50.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GDF|AI|Chase")
	float DefaultChaseAcceptanceRadius = 100.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GDF|AI|Perception")
	float DefaultSightRadius = 500.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GDF|AI|Perception")
	float DefaultLoseSightRadius = 600.0f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "GDF|AI|Perception")
	float DefaultPeripheralVisionAngle = 45.0f;

private:
	UFUNCTION()
	void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

	void OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result);

	bool PrepareMove();

	FVector RoamingOrigin = FVector::ZeroVector;
	int32 CurrentPatrolIndex = 0;
	bool bIsMovingToLastPatrolPoint = false;
	bool bIsChasing = false;
};