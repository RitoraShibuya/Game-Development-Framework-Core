#include "InGameModeBase.h"
#include "TimerManager.h" 
#include "UIManagerBase.h"
#include "Engine/World.h"
#include "MyGameInstanceSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/GameInstance.h"

AInGameModeBase::AInGameModeBase( ) {
	PrimaryActorTick.bCanEverTick = false;
	DefaultPawnClass = nullptr;
	HUDClass = AUIManagerBase::StaticClass( );
}

void AInGameModeBase::BeginPlay( ) {
	Super::BeginPlay( );

	if ( APlayerController* PC = GetWorld( )->GetFirstPlayerController( ) ) {
		PC->bShowMouseCursor = false;
		PC->SetInputMode( FInputModeGameOnly( ) );
	}

	CurrentScore = 0;

	if ( bUseTimer ) {
		if ( CurrentTime == 0.0f && TargetTime == 0.0f ) {
			bIsCountUp = true;
			bIsUnlimitedTimer = true;
		} else if ( CurrentTime < TargetTime ) {
			bIsCountUp = true;
			bIsUnlimitedTimer = false;
		} else {
			bIsCountUp = false;
			bIsUnlimitedTimer = false;
		}

		GetWorldTimerManager( ).SetTimer( GameTimerHandle, this, &AInGameModeBase::UpdateTimer, 1.0f, true );
		OnTimerUpdated( );
	}
}

void AInGameModeBase::AddScore( int32 ScoreToAdd ) {
	if ( bHasGameEnded ) {
		return;
	}

	CurrentScore += ScoreToAdd;

	if ( TargetScore > 0 ) {
		CurrentScore = FMath::Min( CurrentScore, TargetScore );
	}

	if ( UGameInstance* GameInstance = GetGameInstance(  ) ) {
		if ( UMyGameInstanceSubsystem* Subsystem = GameInstance->GetSubsystem<UMyGameInstanceSubsystem>( ) ) {
			Subsystem->SetScore( CurrentScore );
		}
	}

	if ( TargetScore > 0 && CurrentScore >= TargetScore ) {
		bHasGameEnded = true;
		GetWorldTimerManager( ).ClearTimer( GameTimerHandle );
		OnGameClear( );
		OnTargetScoreReached( );
	}
}

void AInGameModeBase::UpdateTimer( ) {
	if ( bHasGameEnded ) {
		GetWorldTimerManager( ).ClearTimer( GameTimerHandle );
		return;
	}

	if ( bIsCountUp ) {
		CurrentTime += 1.0f;
		OnTimerUpdated( );

		if ( !bIsUnlimitedTimer && CurrentTime >= TargetTime ) {
			GetWorldTimerManager( ).ClearTimer( GameTimerHandle );
			bHasGameEnded = true;
			OnGameClear( );
			OnTimerFinished( );
		}
	} else {
		CurrentTime -= 1.0f;
		OnTimerUpdated( );

		if ( CurrentTime <= TargetTime ) {
			GetWorldTimerManager( ).ClearTimer( GameTimerHandle );
			bHasGameEnded = true;
			OnGameOver( );
			OnTimerFinished( );
		}
	}
}

void AInGameModeBase::PauseGameTimer( ) {
	if ( !bUseTimer || bHasGameEnded ) return;
	GetWorldTimerManager( ).PauseTimer( GameTimerHandle );
}

void AInGameModeBase::ResumeGameTimer( ) {
	if ( !bUseTimer || bHasGameEnded ) return;
	GetWorldTimerManager( ).UnPauseTimer( GameTimerHandle );
}

void AInGameModeBase::AddTime( float TimeToAdd ) {
	if ( !bUseTimer || bHasGameEnded ) return;
	CurrentTime += TimeToAdd;
}