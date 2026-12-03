#pragma once

#include "CoreMinimal.h"
#include "Actors/PickupBase.h"
#include "TimePickup.generated.h"

class UTextRenderComponent;

//reloj, suma segundos al tiempo de la partida, suele estar en sitios con riesgo
UCLASS()
class ROLLINGBALL27_API ATimePickup : public APickupBase
{
	GENERATED_BODY()

public:
	ATimePickup();

	virtual void OnConstruction(const FTransform& Transform) override;

protected:
	virtual void ApplyEffect(ASnowballPawn* Player) override;

private:
	UPROPERTY(EditAnywhere, Category="Pickup")
	float SecondsToAdd = 15.f;

	//texto encima del reloj para que se sepa que da tiempo
	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<UTextRenderComponent> LabelText;
};
