#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerStaminaWidgetBase.generated.h"

class UProgressBar;
class ACharacterBase;

UCLASS( )
class GDF_CORE_API UPlayerStaminaWidgetBase : public UUserWidget {
	GENERATED_BODY( )

protected:
	virtual void NativeConstruct( ) override;

	virtual void NativePreConstruct( ) override;

	virtual void NativeTick( const FGeometry& MyGeometry, float InDeltaTime ) override;

	UPROPERTY( meta = ( BindWidgetOptional ) )
	UProgressBar* StaminaProgressBar;

	UPROPERTY( BlueprintReadOnly, Category = "GDF|UI" )
	ACharacterBase* CachedPlayerCharacter;

	UPROPERTY( EditAnywhere, BlueprintReadWrite, Category = "GDF|UI" )
	FLinearColor BarColor = FLinearColor::Yellow;
};
