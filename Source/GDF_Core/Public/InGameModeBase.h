#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "InGameModeBase.generated.h"

UCLASS( )
class GDF_CORE_API AInGameModeBase : public AGameModeBase {
	GENERATED_BODY( )

public:
	AInGameModeBase( );

	UFUNCTION( BlueprintCallable, Category = "GDF|Score" )
	void AddScore( int32 ScoreToAdd );

	UFUNCTION( BlueprintCallable, Category = "GDF|Score" )
	void SetScore( int32 NewScore ) { CurrentScore = NewScore; }

	UFUNCTION( BlueprintCallable, Category = "GDF|Score" )
	void SetTargetScore( int32 NewScore ) { TargetScore = NewScore; }

	UFUNCTION( BlueprintPure, Category = "GDF|Score" )
	int32 GetScore( ) const { return CurrentScore; };

	UFUNCTION( BlueprintPure, Category = "GDF|Score" )
	int32 GetTargetScore( ) const { return TargetScore; };

	UFUNCTION( BlueprintCallable, Category = "GDF|Timer" )
	void PauseGameTimer( );

	UFUNCTION( BlueprintCallable, Category = "GDF|Timer" )
	void ResumeGameTimer( );

	UFUNCTION( BlueprintCallable, Category = "GDF|Timer" )
	void AddTime( float TimeToAdd );

	UFUNCTION( BlueprintCallable, Category = "GDF|Timer" )
	void SetTime( float NewTime ) { CurrentTime = NewTime; }

	UFUNCTION( BlueprintCallable, Category = "GDF|Timer" )
	void SetTargetTime( float NewTime ) { TargetTime = NewTime; }

	UFUNCTION( BlueprintPure, Category = "GDF|Timer" )
	float GetTime( ) const { return CurrentTime; }

	UFUNCTION( BlueprintPure, Category = "GDF|Timer" )
	float GetTargetTime( ) const { return TargetTime; }

	UFUNCTION( BlueprintImplementableEvent, Category = "GDF|GameFlow" )
	void OnGameClear( );

	UFUNCTION( BlueprintImplementableEvent, Category = "GDF|GameFlow" )
	void OnGameOver( );

	UFUNCTION( BlueprintImplementableEvent, Category = "GDF|Score" )
	void OnTargetScoreReached( );

	UFUNCTION( BlueprintImplementableEvent, Category = "GDF|Timer" )
	void OnTimerUpdated( );

	UFUNCTION( BlueprintImplementableEvent, Category = "GDF|Timer" )
	void OnTimerFinished( );

protected:
	virtual void BeginPlay( ) override;

	void UpdateTimer( );

	bool bHasGameEnded = false;
	bool bIsCountUp = false;
	bool bIsUnlimitedTimer = false;

	UPROPERTY( EditDefaultsOnly, BlueprintReadWrite, Category = "GDF|Score" )
	int32 TargetScore = 100;

	UPROPERTY( VisibleAnywhere, BlueprintReadOnly, Category = "GDF|Score" )
	int32 CurrentScore = 0;

	UPROPERTY( EditDefaultsOnly, BlueprintReadWrite, Category = "GDF|Timer" )
	bool bUseTimer = false;

	UPROPERTY( EditDefaultsOnly, BlueprintReadWrite, Category = "GDF|Timer", meta = ( EditCondition = "bUseTimer" ) )
	float CurrentTime = 0.0f;

	UPROPERTY( EditDefaultsOnly, BlueprintReadWrite, Category = "GDF|Timer", meta = ( EditCondition = "bUseTimer" ) )
	float TargetTime = 0.0f;

	FTimerHandle GameTimerHandle;
};