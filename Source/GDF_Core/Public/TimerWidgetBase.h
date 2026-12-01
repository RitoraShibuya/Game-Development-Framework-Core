#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TimerWidgetBase.generated.h"

class UTextBlock;

UCLASS( )
class GDF_CORE_API UTimerWidgetBase : public UUserWidget {
    GENERATED_BODY( )

protected:
    virtual void NativePreConstruct( ) override;
    virtual void NativeTick( const FGeometry& MyGeometry, float InDeltaTime ) override;

    UPROPERTY( meta = ( BindWidget ) )
    UTextBlock* TimeText;

    UPROPERTY( EditAnywhere, BlueprintReadWrite, Category = "GDF|Appearance" )
    FLinearColor TextColor = FLinearColor::White;

    UPROPERTY( EditAnywhere, BlueprintReadWrite, Category = "GDF|Appearance" )
    int32 FontSize = 24;
};