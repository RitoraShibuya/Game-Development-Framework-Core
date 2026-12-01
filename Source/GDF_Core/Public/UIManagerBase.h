#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "UIManagerBase.generated.h"

class UUserWidget;

UCLASS()
class GDF_CORE_API AUIManagerBase : public AHUD
{
	GENERATED_BODY()

public:
	AUIManagerBase( );

	UFUNCTION( BlueprintCallable, Category = "GDF|UI" )
	void RequestUI( TSubclassOf<UUserWidget> WidgetClass );

	UFUNCTION( BlueprintCallable, Category = "GDF|UI" )
	void RemoveUI( TSubclassOf<UUserWidget> WidgetClass );

protected:
	virtual void EndPlay( const EEndPlayReason::Type EndPlayReason ) override;
private:
	UPROPERTY( )
	TMap<UClass*, UUserWidget*> ManagedWidgets;

	void ClearAllWidgets( );
};
