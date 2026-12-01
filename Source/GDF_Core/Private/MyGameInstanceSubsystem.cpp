#include "MyGameInstanceSubsystem.h"
#include "Kismet/GameplayStatics.h"


void UMyGameInstanceSubsystem::Initialize( FSubsystemCollectionBase& Collection ) {
	Super::Initialize( Collection );
	CurrentScore = 0; 
}

void UMyGameInstanceSubsystem::RequestLevelTransition( TSoftObjectPtr<UWorld> LevelToOpen ) {
	if ( LevelToOpen.IsNull( ) ) {
		return;
	}
	FString Options = TEXT( "" );
	if ( UWorld* World = GetWorld( ) ) {
		UGameplayStatics::OpenLevelBySoftObjectPtr( this, LevelToOpen, true, Options );
	}
}

void UMyGameInstanceSubsystem::SetScore( int32 NewScore ) {
	if ( CurrentScore != NewScore ) {
		CurrentScore = NewScore;
		OnScoreChanged.Broadcast( CurrentScore );
	}
}

void UMyGameInstanceSubsystem::ResetScore( ) {
	SetScore( 0 );
}
