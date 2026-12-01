#include "EnemyBase.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISense_Sight.h"
#include "NavigationSystem.h"
#include "Navigation/PathFollowingComponent.h"
#include "AIController.h"

AEnemyBase::AEnemyBase() {
	PrimaryActorTick.bCanEverTick = true;
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	AIPerceptionComp = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerceptionComp"));
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));

	if (SightConfig) {
		SightConfig->SightRadius = DefaultSightRadius;
		SightConfig->LoseSightRadius = DefaultLoseSightRadius;
		SightConfig->PeripheralVisionAngleDegrees = DefaultPeripheralVisionAngle;

		SightConfig->DetectionByAffiliation.bDetectEnemies = true;
		SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
		SightConfig->DetectionByAffiliation.bDetectFriendlies = true;

		AIPerceptionComp->ConfigureSense(*SightConfig);
		AIPerceptionComp->SetDominantSense(UAISense_Sight::StaticClass());
	}
}

void AEnemyBase::BeginPlay() {
	Super::BeginPlay();

	if (AIPerceptionComp) {
		AIPerceptionComp->OnTargetPerceptionUpdated.AddDynamic(this, &AEnemyBase::OnTargetPerceptionUpdated);
	}

	RoamingOrigin = GetActorLocation();
}

void AEnemyBase::PossessedBy(AController* NewController) {
	Super::PossessedBy(NewController);

	CachedAICon = Cast<AAIController>(NewController);

	if (CachedAICon && CachedAICon->GetPathFollowingComponent()) {
		CachedAICon->GetPathFollowingComponent()->OnRequestFinished.RemoveAll(this);
		CachedAICon->GetPathFollowingComponent()->OnRequestFinished.AddUObject(this, &AEnemyBase::OnMoveCompleted);
	}
}

void AEnemyBase::Tick(float DeltaTime) {
	Super::Tick(DeltaTime);
}

void AEnemyBase::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus) {
	if (APawn* SensedPawn = Cast<APawn>(Actor)) {
		if (Stimulus.WasSuccessfullySensed()) {
			OnFoundPawn(SensedPawn);
		}
		else {
			OnLostPawn(SensedPawn);
		}
	}
}

void AEnemyBase::OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result) {
	if (Result.Code == EPathFollowingResult::Success) {
		if (bIsChasing) {
			OnChaseSuccess();
		}
		else if (bIsMovingToLastPatrolPoint) {
			OnPatrolFinished();
		}
		else {
			OnMoveSuccess();
		}
	}
	else if (Result.Code == EPathFollowingResult::Blocked) {
		if (bIsChasing) {
			OnChaseFailed();
		}
		else {
			OnMoveFailed();
		}
	}

	bIsMovingToLastPatrolPoint = false;
	bIsChasing = false;
}

bool AEnemyBase::PrepareMove() {
	bIsMovingToLastPatrolPoint = false;
	bIsChasing = false;

	if (!CachedAICon) {
		CachedAICon = Cast<AAIController>(GetController());
		if (CachedAICon && CachedAICon->GetPathFollowingComponent()) {
			CachedAICon->GetPathFollowingComponent()->OnRequestFinished.RemoveAll(this);
			CachedAICon->GetPathFollowingComponent()->OnRequestFinished.AddUObject(this, &AEnemyBase::OnMoveCompleted);
		}
	}

	if (CachedAICon) {
		CachedAICon->StopMovement();
		return true;
	}

	return false;
}

void AEnemyBase::StopAI() {
	if (CachedAICon) {
		CachedAICon->StopMovement();
	}
}

void AEnemyBase::AddPatrolPoint(AActor* NewPoint) {
	if (IsValid(NewPoint)) {
		PatrolPoints.AddUnique(NewPoint);
	}
}

void AEnemyBase::RemovePatrolPoint(AActor* PointToRemove) {
	if (IsValid(PointToRemove)) {
		PatrolPoints.Remove(PointToRemove);

		if (PatrolPoints.Num() > 0) {
			CurrentPatrolIndex = FMath::Clamp(CurrentPatrolIndex, 0, PatrolPoints.Num() - 1);
		}
		else {
			CurrentPatrolIndex = 0;
		}
	}
}

void AEnemyBase::ClearPatrolPoints() {
	PatrolPoints.Empty();
	CurrentPatrolIndex = 0;
}

void AEnemyBase::MoveToNextPatrolPoint(float AcceptanceRadius) {
	if (PatrolPoints.Num() == 0 || !PrepareMove()) return;

	AActor* TargetActor = PatrolPoints[CurrentPatrolIndex];
	if (IsValid(TargetActor)) {
		bIsMovingToLastPatrolPoint = (CurrentPatrolIndex == PatrolPoints.Num() - 1);

		float Radius = DefaultPatrolAcceptanceRadius;
		if (AcceptanceRadius >= 0.0f) {
			Radius = AcceptanceRadius;
		}

		CachedAICon->MoveToActor(TargetActor, Radius);
		CurrentPatrolIndex = (CurrentPatrolIndex + 1) % PatrolPoints.Num();
	}
}

void AEnemyBase::MoveToPatrolPointByIndex(int32 Index, float AcceptanceRadius) {
	if (!PatrolPoints.IsValidIndex(Index) || !PrepareMove()) return;

	CurrentPatrolIndex = Index;
	AActor* TargetActor = PatrolPoints[CurrentPatrolIndex];

	if (IsValid(TargetActor)) {
		bIsMovingToLastPatrolPoint = (CurrentPatrolIndex == PatrolPoints.Num() - 1);

		float Radius = DefaultPatrolAcceptanceRadius;
		if (AcceptanceRadius >= 0.0f) {
			Radius = AcceptanceRadius;
		}

		CachedAICon->MoveToActor(TargetActor, Radius);
	}
}

void AEnemyBase::MoveToRandomPatrolPoint(float AcceptanceRadius) {
	if (PatrolPoints.Num() <= 1 || !PrepareMove()) return;

	int32 NewIndex = FMath::RandHelper(PatrolPoints.Num() - 1);
	if (NewIndex >= CurrentPatrolIndex) {
		NewIndex++;
	}

	CurrentPatrolIndex = NewIndex;
	AActor* TargetActor = PatrolPoints[CurrentPatrolIndex];

	if (IsValid(TargetActor)) {
		bIsMovingToLastPatrolPoint = (CurrentPatrolIndex == PatrolPoints.Num() - 1);

		float Radius = DefaultPatrolAcceptanceRadius;
		if (AcceptanceRadius >= 0.0f) {
			Radius = AcceptanceRadius;
		}

		CachedAICon->MoveToActor(TargetActor, Radius);
	}
}

void AEnemyBase::MoveToRandomLocation(float AcceptanceRadius) {
	if (!PrepareMove()) return;

	UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(GetWorld());
	if (NavSys) {
		FNavLocation RandomLocation;
		if (NavSys->GetRandomReachablePointInRadius(RoamingOrigin, DefaultRoamingRadius, RandomLocation)) {

			float Radius = DefaultPatrolAcceptanceRadius;
			if (AcceptanceRadius >= 0.0f) {
				Radius = AcceptanceRadius;
			}

			CachedAICon->MoveToLocation(RandomLocation.Location, Radius);
		}
	}
}

void AEnemyBase::ChaseTarget(AActor* TargetActor, float AcceptanceRadius) {
	if (!IsValid(TargetActor) || !PrepareMove()) return;

	bIsChasing = true;

	float Radius = DefaultChaseAcceptanceRadius;
	if (AcceptanceRadius >= 0.0f) {
		Radius = AcceptanceRadius;
	}

	CachedAICon->MoveToActor(TargetActor, Radius);
}