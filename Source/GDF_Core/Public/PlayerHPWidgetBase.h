#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerHPWidgetBase.generated.h"

class UProgressBar;
class ACharacterBase;

UCLASS()
class GDF_CORE_API UPlayerHPWidgetBase : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	virtual void NativeConstruct( ) override;
	virtual void NativePreConstruct( ) override;

	UFUNCTION( )
	void OnHealthChangedCallback( float NewHealth, float MaxHealth );

	UPROPERTY( meta = ( BindWidgetOptional ) )
	UProgressBar* HpProgressBar;

	UPROPERTY( BlueprintReadOnly, Category = "GDF|UI" )
	ACharacterBase* CachedPlayerCharacter;

public:
	UPROPERTY( EditAnywhere, BlueprintReadWrite, Category = "GDF|UI" )
	FLinearColor BarColor = FLinearColor::Green;
};

