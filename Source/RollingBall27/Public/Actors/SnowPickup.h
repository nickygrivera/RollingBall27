#pragma once

#include "CoreMinimal.h"
#include "Actors/PickupBase.h"
#include "SnowPickup.generated.h"

//copo de nieve, al recogerlo la bola gana nieve y crece
UCLASS()
class ROLLINGBALL27_API ASnowPickup : public APickupBase
{
	GENERATED_BODY()

public:
	ASnowPickup();

	float GetSnowAmount() const { return SnowAmount; }

protected:
	virtual void ApplyEffect(ASnowballPawn* Player) override;

private:
	UPROPERTY(EditAnywhere, Category="Pickup")
	float SnowAmount = 4.f;
};
