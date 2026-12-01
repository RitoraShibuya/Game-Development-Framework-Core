#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SceneTransitionButtonBase.generated.h"

class UButton;
class UTextBlock;
class UInputAction;

UCLASS()
class GDF_CORE_API USceneTransitionButtonBase : public UUserWidget {
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GDF|Transition")
	TSoftObjectPtr<UWorld> LevelToOpen;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GDF|Appearance")
	FText ButtonText = FText::FromString(TEXT("START"));

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GDF|Appearance")
	FLinearColor ButtonColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GDF|Appearance")
	FLinearColor TextColor = FLinearColor::Black;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GDF|Input")
	UInputAction* TriggerAction;

protected:
	UPROPERTY(meta = (BindWidget))
	UButton* TransitionButton;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* ButtonTextBlock;

	virtual void NativePreConstruct() override;
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void OnButtonClicked();

	uint32 ActionBindingHandle = 0;
};