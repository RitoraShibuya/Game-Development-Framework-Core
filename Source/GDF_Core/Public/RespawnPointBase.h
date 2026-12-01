#pragma once

#include "CoreMinimal.h"
#include "ObjectBase.h"
#include "RespawnPointBase.generated.h"

class UBoxComponent;
class PlayerBase;

UCLASS()
class GDF_CORE_API ARespawnPointBase : public AObjectBase
{
	GENERATED_BODY()
public:
	ARespawnPointBase( );

	virtual void Tick( float DeltaTime ) override;
protected:
	virtual void BeginPlay( ) override;

	UPROPERTY( VisibleAnywhere, BlueprintReadOnly, Category = "GDF|Components" )
	UBoxComponent* OverlapBox;

	UFUNCTION( )
	void OnOverlapBegin( UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult );

	UFUNCTION( BlueprintImplementableEvent, Category = "GDF|Interaction" )
	void OnPlayerOverlap( ACharacter* PlayerCharacter );
};
