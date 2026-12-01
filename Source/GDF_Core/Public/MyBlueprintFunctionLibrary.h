#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "MyBlueprintFunctionLibrary.generated.h"

class UUserWidget;

UCLASS( )
class GDF_CORE_API UMyBlueprintFunctionLibrary : public UBlueprintFunctionLibrary {
	GENERATED_BODY( )
public:
	UFUNCTION( BlueprintCallable, Category = "GDF|Score", meta = ( WorldContext = "WorldContextObject" ) )
	static void AddScoreToGameMode( const UObject* WorldContextObject, int32 ScoreToAdd );

	UFUNCTION( BlueprintCallable, Category = "GDF|Score", meta = ( WorldContext = "WorldContextObject" ) )
	static void SetGameClearToGameMode( const UObject* WorldContextObject );

	UFUNCTION( BlueprintCallable, Category = "GDF|Score", meta = ( WorldContext = "WorldContextObject" ) )
	static void SetGameOverToGameMode( const UObject* WorldContextObject );

	UFUNCTION( BlueprintCallable, Category = "GDF|Level", meta = ( WorldContext = "WorldContextObject" ) )
	static void RequestOpenLevel( const UObject* WorldContextObject, TSoftObjectPtr<UWorld> LevelToOpen );

	UFUNCTION( BlueprintCallable, Category = "GDF|UI", meta = ( WorldContext = "WorldContextObject" ) )
	static void RequestUIToUIManager( const UObject* WorldContextObject, TSubclassOf<UUserWidget> WidgetClass );

	UFUNCTION( BlueprintCallable, Category = "GDF|UI", meta = ( WorldContext = "WorldContextObject" ) )
	static void RemoveUIToUIManager( const UObject* WorldContextObject, TSubclassOf<UUserWidget> WidgetClass );
};
