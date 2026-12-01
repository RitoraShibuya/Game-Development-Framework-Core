#include "PlayerHPWidgetBase.h"
#include "Components/ProgressBar.h"
#include "CharacterBase.h"

void UPlayerHPWidgetBase::NativeConstruct( ) {
	Super::NativeConstruct( );

	APawn* PlayerPawn = GetOwningPlayerPawn( );
	if ( PlayerPawn ) {
		CachedPlayerCharacter = Cast<ACharacterBase>( PlayerPawn );

		if ( CachedPlayerCharacter ) {
			CachedPlayerCharacter->OnHealthChanged.AddDynamic( this, &UPlayerHPWidgetBase::OnHealthChangedCallback );

			OnHealthChangedCallback( CachedPlayerCharacter->GetHealth( ), CachedPlayerCharacter->GetMaxHealth( ) );
		}
	}
}

void UPlayerHPWidgetBase::NativePreConstruct( ) {
	Super::NativePreConstruct( );
	if ( HpProgressBar ) {
		HpProgressBar->SetFillColorAndOpacity( BarColor );
	}
}

void UPlayerHPWidgetBase::OnHealthChangedCallback( float NewHealth, float MaxHealth ) {
	if ( HpProgressBar && MaxHealth > 0.0f ) {
		float Percent = NewHealth / MaxHealth;
		HpProgressBar->SetPercent( Percent );
	}
}
