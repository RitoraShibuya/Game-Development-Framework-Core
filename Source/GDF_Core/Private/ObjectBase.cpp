#include "ObjectBase.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Math/UnrealMathUtility.h"

AObjectBase::AObjectBase( ) {
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>( TEXT( "SceneRoot" ) );
	SetRootComponent( SceneRoot );
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>( TEXT( "MeshComp" ) );
	MeshComp->SetupAttachment( SceneRoot );

	CurrentPointIndex = 0;
	bIsMoving = false;
	bIsPaused = false;
	bIsMovingToLastPoint = false;
	TotalMoveTime = 1.0f;
	CurrentTime = 0.0f;
}

void AObjectBase::BeginPlay( ) {
	Super::BeginPlay( );

}

void AObjectBase::Tick( float DeltaTime ) {
	Super::Tick( DeltaTime );

	if ( bIsMoving ) {
		CurrentTime += DeltaTime;
		float Alpha = FMath::Clamp( CurrentTime / TotalMoveTime, 0.0f, 1.0f );
		SetActorLocation( FMath::Lerp( StartLocation, TargetLocation, Alpha ) );

		if ( Alpha >= 1.0f ) {
			bIsMoving = false;

			if ( bIsMovingToLastPoint ) {
				OnPatrolFinished( );
			} else {
				OnMoveSuccess( );
			}

			bIsMovingToLastPoint = false; 
		}
	}
}

void AObjectBase::MoveToNextPoint( float MoveTime ) {
	if ( PatrolPoints.Num( ) == 0 || MoveTime < 0.0f ) return;

	MoveToPointByIndex( CurrentPointIndex, MoveTime );

	CurrentPointIndex++;
	if ( CurrentPointIndex >= PatrolPoints.Num( ) ) {
		CurrentPointIndex = 0;
	}
}

void AObjectBase::MoveToPointByIndex( int32 Index, float MoveTime ) {
	if ( !PatrolPoints.IsValidIndex( Index ) || MoveTime < 0.0f ) return;

	CurrentPointIndex = Index;
	AActor* TargetActor = PatrolPoints[ CurrentPointIndex ];

	if ( !TargetActor ) return;

	bIsPaused = false;

	bIsMovingToLastPoint = ( CurrentPointIndex == PatrolPoints.Num( ) - 1 );

	if ( MoveTime == 0.0f ) {
		SetActorLocation( TargetActor->GetActorLocation( ) );

		if ( bIsMovingToLastPoint ) {
			OnPatrolFinished( );
		} else {
			OnMoveSuccess( );
		}
		bIsMovingToLastPoint = false;
	} else {
		StartLocation = GetActorLocation( );
		TargetLocation = TargetActor->GetActorLocation( );
		TotalMoveTime = MoveTime;
		CurrentTime = 0.0f;
		bIsMoving = true;
	}
}

void AObjectBase::MoveToRandomPoint( float MoveTime ) {
	if ( PatrolPoints.Num( ) <= 1 || MoveTime < 0.0f ) return;

	int32 NewIndex = FMath::RandHelper( PatrolPoints.Num( ) - 1 );
	if ( NewIndex >= CurrentPointIndex ) {
		NewIndex++;
	}

	MoveToPointByIndex( NewIndex, MoveTime );
}

void AObjectBase::PauseMovement( ) {
	if ( bIsMoving ) {
		bIsMoving = false;
		bIsPaused = true;
	}
}

void AObjectBase::ResumeMovement( ) {
	if ( bIsPaused ) {
		bIsMoving = true;
		bIsPaused = false;
	}
}