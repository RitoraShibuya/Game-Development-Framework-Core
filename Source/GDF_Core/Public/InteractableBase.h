#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ObjectBase.h"
#include "InteractInterface.h"
#include "InteractableBase.generated.h"

class UBoxComponent;

UCLASS( )
class GDF_CORE_API AInteractableBase : public AObjectBase, public IInteractInterface {
	GENERATED_BODY( )

public:
	AInteractableBase( );
	virtual void Tick( float DeltaTime ) override;

protected:
	virtual void BeginPlay( ) override;

	virtual void Interact_Implementation( AActor* Interactor ) override;

	UFUNCTION( BlueprintImplementableEvent, Category = "GDF|Interaction" )
	void OnInteract( AActor* Interactor );

	UPROPERTY( VisibleAnywhere, BlueprintReadOnly, Category = "GDF|Components" )
	UBoxComponent* InteractBox;

};