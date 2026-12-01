#include "TimerWidgetBase.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "InGameModeBase.h"
#include "Fonts/SlateFontInfo.h"

void UTimerWidgetBase::NativePreConstruct( ) {
    Super::NativePreConstruct( );

    if ( TimeText ) {
        TimeText->SetColorAndOpacity( FSlateColor( TextColor ) );
        FSlateFontInfo FontInfo = TimeText->GetFont( );
        FontInfo.Size = FontSize;
        TimeText->SetFont( FontInfo );
    }
}

void UTimerWidgetBase::NativeTick( const FGeometry& MyGeometry, float InDeltaTime ) {
    Super::NativeTick( MyGeometry, InDeltaTime );

    if ( !TimeText ) return;

    AInGameModeBase* GameMode = Cast<AInGameModeBase>( UGameplayStatics::GetGameMode( this ) );

    if ( GameMode ) {
        float RawTime = GameMode->GetTime( );
        bool bIsNegative = RawTime < 0.0f;
        int32 TotalSeconds = FMath::TruncToInt( FMath::Abs( RawTime ) );
        int32 Minutes = TotalSeconds / 60;
        int32 Seconds = TotalSeconds % 60;

        FString TimeString = FString::Printf( TEXT( "%s%02d:%02d" ),
                                              bIsNegative ? TEXT( "-" ) : TEXT( "" ),
                                              Minutes,
                                              Seconds
        );

        TimeText->SetText( FText::FromString( TimeString ) );
    }
}