#include "SceneTransitionButtonBase.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "MyBlueprintFunctionLibrary.h"
#include "EnhancedInputComponent.h"
#include "InputAction.h"

void USceneTransitionButtonBase::NativePreConstruct() {
	Super::NativePreConstruct();

	if (ButtonTextBlock) {
		ButtonTextBlock->SetText(ButtonText);
		ButtonTextBlock->SetColorAndOpacity(FSlateColor(TextColor));
	}

	if (TransitionButton) {
		TransitionButton->SetBackgroundColor(ButtonColor);
	}
}

void USceneTransitionButtonBase::NativeConstruct() {
	Super::NativeConstruct();

	if (TransitionButton) {
		TransitionButton->OnClicked.AddDynamic(this, &USceneTransitionButtonBase::OnButtonClicked);
	}

	if (TriggerAction) {
		if (APlayerController* PC = GetOwningPlayer()) {
			if (UEnhancedInputComponent* EnhancedInputComp = Cast<UEnhancedInputComponent>(PC->InputComponent)) {
				ActionBindingHandle = EnhancedInputComp->BindAction(
					TriggerAction,
					ETriggerEvent::Triggered,
					this,
					&USceneTransitionButtonBase::OnButtonClicked
				).GetHandle();
			}
		}
	}
}

void USceneTransitionButtonBase::NativeDestruct() {
	if (ActionBindingHandle != 0) {
		if (APlayerController* PC = GetOwningPlayer()) {
			if (UEnhancedInputComponent* EnhancedInputComp = Cast<UEnhancedInputComponent>(PC->InputComponent)) {
				EnhancedInputComp->RemoveBindingByHandle(ActionBindingHandle);
			}
		}
		ActionBindingHandle = 0;
	}

	Super::NativeDestruct();
}

void USceneTransitionButtonBase::OnButtonClicked() {
	if (!LevelToOpen.IsNull()) {
		UMyBlueprintFunctionLibrary::RequestOpenLevel(this, LevelToOpen);
	}
}