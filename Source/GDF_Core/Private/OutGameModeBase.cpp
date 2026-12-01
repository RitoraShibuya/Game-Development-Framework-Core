#include "OutGameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "UIManagerBase.h"
#include "Blueprint/UserWidget.h"
#include "EnhancedInputSubsystems.h" 
#include "InputMappingContext.h"     

AOutGameModeBase::AOutGameModeBase() {
    HUDClass = AUIManagerBase::StaticClass();
    DefaultPawnClass = nullptr;
}

void AOutGameModeBase::BeginPlay() {
    Super::BeginPlay();

    APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
    if (PC) {
        
        if (ULocalPlayer* LocalPlayer = PC->GetLocalPlayer()) {
            if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>()) {
               
                Subsystem->ClearAllMappings();

                
                if (UIInputMappingContext) {
                    Subsystem->AddMappingContext(UIInputMappingContext, 0);
                }
            }
        }

        
        PC->bShowMouseCursor = true;
        FInputModeGameAndUI InputMode;
        InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
        InputMode.SetHideCursorDuringCapture(false);
        PC->SetInputMode(InputMode);

        
        if (StartupUIClass) {
            AUIManagerBase* UIManager = Cast<AUIManagerBase>(PC->GetHUD());
            if (UIManager) {
                UIManager->RequestUI(StartupUIClass);
            }
        }
    }
}