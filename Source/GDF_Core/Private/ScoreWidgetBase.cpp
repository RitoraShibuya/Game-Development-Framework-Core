#include "ScoreWidgetBase.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "MyGameInstanceSubsystem.h"
#include "Engine/GameInstance.h"

void UScoreWidgetBase::NativePreConstruct( ) {
    Super::NativePreConstruct( );

    RefreshAppearance( );
    UpdateScoreDisplay( 0 );
}

void UScoreWidgetBase::NativeConstruct( ) {
    Super::NativeConstruct( );

    if ( UGameInstance* GameInstance = UGameplayStatics::GetGameInstance( this ) ) {
        if ( UMyGameInstanceSubsystem* Subsystem = GameInstance->GetSubsystem<UMyGameInstanceSubsystem>( ) ) {
            CurrentScore = Subsystem->GetScore( );
            UpdateScoreDisplay( CurrentScore );

            Subsystem->OnScoreChanged.AddDynamic( this, &UScoreWidgetBase::OnScoreUpdated );
        }
    }
}

void UScoreWidgetBase::NativeDestruct( ) {
    if ( UGameInstance* GameInstance = UGameplayStatics::GetGameInstance( this ) ) {
        if ( UMyGameInstanceSubsystem* Subsystem = GameInstance->GetSubsystem<UMyGameInstanceSubsystem>( ) ) {
            Subsystem->OnScoreChanged.RemoveDynamic( this, &UScoreWidgetBase::OnScoreUpdated );
        }
    }

    Super::NativeDestruct( );
}

void UScoreWidgetBase::OnScoreUpdated( int32 NewScore ) {
    CurrentScore = NewScore;
    UpdateScoreDisplay( CurrentScore );
}

void UScoreWidgetBase::RefreshAppearance( ) {
    if ( LabelTextBlock && ValueTextBlock ) {
        if ( WidgetFont.FontObject != nullptr ) {
            LabelTextBlock->SetFont( WidgetFont );
            ValueTextBlock->SetFont( WidgetFont );
        }

        LabelTextBlock->SetColorAndOpacity( FSlateColor( WidgetColor ) );
        LabelTextBlock->SetText( LabelText );

        ValueTextBlock->SetColorAndOpacity( FSlateColor( WidgetColor ) );
    }
}

void UScoreWidgetBase::UpdateScoreDisplay( int32 NewScore ) {
    if ( ValueTextBlock ) {
        FString FormattedValue = FString::Printf( TEXT( "%0*d" ), MinDigits, NewScore );
        ValueTextBlock->SetText( FText::FromString( FormattedValue ) );
    }
}