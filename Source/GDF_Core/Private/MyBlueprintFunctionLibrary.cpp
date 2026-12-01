#include "MyBlueprintFunctionLibrary.h"
#include "InGameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/Object.h"
#include "Engine/World.h"
#include "MyGameInstanceSubsystem.h"
#include "UIManagerBase.h"
#include "Blueprint/UserWidget.h"
#include "Engine/GameInstance.h"

void UMyBlueprintFunctionLibrary::AddScoreToGameMode( const UObject* WorldContextObject, int32 ScoreToAdd ) {
	if ( !WorldContextObject ) return;
	UWorld* World = WorldContextObject->GetWorld( );
	if ( !World ) return;

	if ( AInGameModeBase* GameMode = Cast<AInGameModeBase>( World->GetAuthGameMode( ) ) ) {
		GameMode->AddScore( ScoreToAdd );
	}
}

void UMyBlueprintFunctionLibrary::SetGameClearToGameMode( const UObject* WorldContextObject) {
	if ( !WorldContextObject ) return;
	UWorld* World = WorldContextObject->GetWorld( );
	if ( !World ) return;
	if ( AInGameModeBase* GameMode = Cast<AInGameModeBase>( World->GetAuthGameMode( ) ) ) {
		GameMode->OnGameClear( );
	}
}

void UMyBlueprintFunctionLibrary::SetGameOverToGameMode( const UObject* WorldContextObject ) {
	if ( !WorldContextObject ) return;
	UWorld* World = WorldContextObject->GetWorld( );
	if ( !World ) return;
	if ( AInGameModeBase* GameMode = Cast<AInGameModeBase>( World->GetAuthGameMode( ) ) ) {
		GameMode->OnGameOver( );
	}
}

void UMyBlueprintFunctionLibrary::RequestOpenLevel( const UObject* WorldContextObject, TSoftObjectPtr<UWorld> LevelToOpen ) {
	UGameInstance* GameInstance = UGameplayStatics::GetGameInstance( WorldContextObject );

	if ( GameInstance ) {
		UMyGameInstanceSubsystem* TransitionSubsystem = GameInstance->GetSubsystem<UMyGameInstanceSubsystem>( );

		if ( TransitionSubsystem ) {
			TransitionSubsystem->RequestLevelTransition( LevelToOpen );
		}
	}
}

void UMyBlueprintFunctionLibrary::RequestUIToUIManager( const UObject* WorldContextObject, TSubclassOf<UUserWidget> WidgetClass ) {
	if ( !WorldContextObject || !WidgetClass ) return;

	AActor* FoundActor = UGameplayStatics::GetActorOfClass( WorldContextObject, AUIManagerBase::StaticClass( ) );
	AUIManagerBase* UIManager = Cast<AUIManagerBase>( FoundActor );

	if ( UIManager ) {
		UIManager->RequestUI( WidgetClass );
	}
}

void UMyBlueprintFunctionLibrary::RemoveUIToUIManager( const UObject* WorldContextObject, TSubclassOf<UUserWidget> WidgetClass ) {
	if ( !WorldContextObject || !WidgetClass ) return;

	AActor* FoundActor = UGameplayStatics::GetActorOfClass( WorldContextObject, AUIManagerBase::StaticClass( ) );
	AUIManagerBase* UIManager = Cast<AUIManagerBase>( FoundActor );

	if ( UIManager ) {
		UIManager->RemoveUI( WidgetClass );
	}
}