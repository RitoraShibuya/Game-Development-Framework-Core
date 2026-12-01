#pragma once

#include "CoreMinimal.h"
#include "ObjectBase.h"
#include "PickupItemBase.generated.h"

class UBoxComponent;
class ACharacter;
class APlayerBase;

UCLASS()
class GDF_CORE_API APickupItemBase : public AObjectBase
{
	GENERATED_BODY()
public:
	APickupItemBase( );
	virtual void Tick( float DeltaTime ) override;

	UFUNCTION( BlueprintPure, Category = "GDF|Pickup" )
	bool GetAutoDestroyOnPickup( ) const { return bAutoDestroyOnPickup; }

	UFUNCTION( BlueprintCallable, Category = "GDF|Pickup" )
	void SetAutoDestroyOnPickup( bool bInAutoDestroy ) { bAutoDestroyOnPickup = bInAutoDestroy; }
protected:
	virtual void BeginPlay( ) override;
	
	UPROPERTY( VisibleAnywhere, BlueprintReadOnly, Category = "GDF|Components" )
	UBoxComponent* OverlapBox;

	UFUNCTION( )
	void OnOverlapBegin( UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult );

	UFUNCTION( BlueprintImplementableEvent, Category = "GDF|Interaction" )
	void OnPlayerOverlap( ACharacter* PlayerCharacter );

	UPROPERTY( EditAnywhere, Category = "GDF|Pickup" )
	bool bAutoDestroyOnPickup = true;
};
