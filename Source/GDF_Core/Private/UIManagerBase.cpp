#include "UIManagerBase.h"
#include "Blueprint/UserWidget.h"

AUIManagerBase::AUIManagerBase( ) {

}

void AUIManagerBase::RequestUI( TSubclassOf<UUserWidget> WidgetClass ) {
    if ( !WidgetClass ) return;

    if ( UUserWidget** FoundWidget = ManagedWidgets.Find( WidgetClass ) ) {
        if ( !( *FoundWidget )->IsInViewport( ) ) {
            ( *FoundWidget )->AddToViewport( );
        }

        return;
    }

    UUserWidget* NewWidget = CreateWidget<UUserWidget>( GetWorld( ), WidgetClass );
    if ( NewWidget ) {
        NewWidget->AddToViewport( );

        ManagedWidgets.Add( WidgetClass, NewWidget );
    }
}

void AUIManagerBase::RemoveUI( TSubclassOf<UUserWidget> WidgetClass ) {
    if ( !WidgetClass ) return;

    if ( UUserWidget** FoundWidget = ManagedWidgets.Find( WidgetClass ) ) {
        if ( *FoundWidget && ( *FoundWidget )->IsInViewport( ) ) {
            ( *FoundWidget )->RemoveFromParent( );
            ManagedWidgets.Remove( WidgetClass );
        }
    }
}

void AUIManagerBase::EndPlay( const EEndPlayReason::Type EndPlayReason ) {
    ClearAllWidgets( );

    Super::EndPlay( EndPlayReason );
}

void AUIManagerBase::ClearAllWidgets( ) {
    for ( auto& It : ManagedWidgets ) {
        UUserWidget* Widget = It.Value;
        if ( Widget ) {
            Widget->RemoveFromParent( );
        }
    }

    ManagedWidgets.Empty( );
}
