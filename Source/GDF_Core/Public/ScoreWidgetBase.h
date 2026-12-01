#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ScoreWidgetBase.generated.h"

class UTextBlock;

UCLASS( )
class GDF_CORE_API UScoreWidgetBase : public UUserWidget {
    GENERATED_BODY( )

protected:
    virtual void NativePreConstruct( ) override;
    virtual void NativeConstruct( ) override;
    virtual void NativeDestruct( ) override;

    UFUNCTION( )
    void OnScoreUpdated( int32 NewScore );

    UPROPERTY( meta = ( BindWidget ) )
    UTextBlock* LabelTextBlock;

    UPROPERTY( meta = ( BindWidget ) )
    UTextBlock* ValueTextBlock;

    UPROPERTY( EditAnywhere, BlueprintReadWrite, Category = "GDF|UI" )
    FText LabelText = FText::FromString( TEXT( "SCORE:" ) );

    UPROPERTY( EditAnywhere, BlueprintReadWrite, Category = "GDF|UI" )
    int32 MinDigits = 5;

    UPROPERTY( EditAnywhere, BlueprintReadWrite, Category = "GDF|UI" )
    FSlateFontInfo WidgetFont;

    UPROPERTY( EditAnywhere, BlueprintReadWrite, Category = "GDF|UI" )
    FLinearColor WidgetColor = FLinearColor::White;

private:
    void RefreshAppearance( );
    void UpdateScoreDisplay( int32 NewScore );

    int32 CurrentScore = -1;
};