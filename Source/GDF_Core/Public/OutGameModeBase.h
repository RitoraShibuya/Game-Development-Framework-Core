#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "OutGameModeBase.generated.h"

class UUserWidget;
class UInputMappingContext; 

UCLASS()
class GDF_CORE_API AOutGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	AOutGameModeBase();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "GDF|UI")
	TSubclassOf<UUserWidget> StartupUIClass;

	UPROPERTY(EditDefaultsOnly, Category = "GDF|Input")
	UInputMappingContext* UIInputMappingContext;
};