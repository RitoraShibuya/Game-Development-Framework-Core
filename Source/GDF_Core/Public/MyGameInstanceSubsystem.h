#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "MyGameInstanceSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam( FOnScoreChangedSignature, int32, NewScore );

UCLASS( )
class GDF_CORE_API UMyGameInstanceSubsystem : public UGameInstanceSubsystem {
	GENERATED_BODY( )

public:
	virtual void Initialize( FSubsystemCollectionBase& Collection ) override;

	UFUNCTION( BlueprintCallable, Category = "GDF|Transition" )
	void RequestLevelTransition( TSoftObjectPtr<UWorld> LevelToOpen );

	UFUNCTION( BlueprintCallable, Category = "GDF|Score" )
	void SetScore( int32 NewScore );

	UFUNCTION( BlueprintCallable, Category = "GDF|Score" )
	void ResetScore( );

	UFUNCTION( BlueprintPure, Category = "GDF|Score" )
	int32 GetScore( ) const { return CurrentScore; }

	UPROPERTY( BlueprintAssignable, Category = "GDF|Score" )
	FOnScoreChangedSignature OnScoreChanged;

private:
	UPROPERTY( )
	int32 CurrentScore = 0;
};