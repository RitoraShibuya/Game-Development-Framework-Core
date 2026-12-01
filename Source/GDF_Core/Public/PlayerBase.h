#pragma once

#include "CoreMinimal.h"
#include "CharacterBase.h"
#include "PlayerBase.generated.h"

class AActor;
class APickupItemBase;
class UInputMappingContext;

UCLASS()
class GDF_CORE_API APlayerBase : public ACharacterBase {
	GENERATED_BODY()

public:
	APlayerBase();
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintImplementableEvent, Category = "GDF|Interaction")
	void OnInteractSuccess(AActor* InteractedActor);

	UFUNCTION(BlueprintImplementableEvent, Category = "GDF|Pickup")
	void OnItemPickedUp(APickupItemBase* PickedItem);

	UFUNCTION(BlueprintCallable, Category = "GDF|Interaction")
	void Interact();

protected:
	virtual void BeginPlay() override;
	virtual void Respawn() override;

	virtual UInputMappingContext* GetMappingContext() const;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GDF|Input")
	UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GDF|Interaction")
	float InteractDistance = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GDF|Interaction")
	float InteractRadius = 50.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GDF|Interaction")
	TEnumAsByte<ECollisionChannel> InteractChannel = ECC_GameTraceChannel1;
};