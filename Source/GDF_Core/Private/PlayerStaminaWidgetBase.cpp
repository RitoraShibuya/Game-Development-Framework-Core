#include "PlayerStaminaWidgetBase.h"
#include "Components/ProgressBar.h"
#include "CharacterBase.h"

void UPlayerStaminaWidgetBase::NativeConstruct( ) {
	Super::NativeConstruct( );

	APawn* PlayerPawn = GetOwningPlayerPawn( );
	if ( PlayerPawn ) {
		CachedPlayerCharacter = Cast<ACharacterBase>( PlayerPawn );
	}
}

void UPlayerStaminaWidgetBase::NativePreConstruct( ) {
	Super::NativePreConstruct( );

	if ( StaminaProgressBar ) {
		StaminaProgressBar->SetFillColorAndOpacity( BarColor );
	}
}

void UPlayerStaminaWidgetBase::NativeTick( const FGeometry& MyGeometry, float InDeltaTime ) {
	Super::NativeTick( MyGeometry, InDeltaTime );

	if ( CachedPlayerCharacter && StaminaProgressBar ) {
		float MaxStam = CachedPlayerCharacter->GetMaxStamina( );
		if ( MaxStam > 0.0f ) {
			float Percent = CachedPlayerCharacter->GetStamina( ) / MaxStam;
			StaminaProgressBar->SetPercent( Percent );
		}
	}
}
