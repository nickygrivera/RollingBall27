#pragma once

#include "CoreMinimal.h"
#include "Actors/TriggerZoneBase.h"
#include "KillZone.generated.h"

//agua o vacio, si la bola entra vuelve al ultimo checkpoint perdiendo nieve
UCLASS()
class ROLLINGBALL27_API AKillZone : public ATriggerZoneBase
{
	GENERATED_BODY()

public:
	AKillZone();

	virtual void OnConstruction(const FTransform& Transform) override;

protected:
	virtual void OnPlayerEnter(ASnowballPawn* Player) override;

private:
	//si esta activo el plano de agua se ajusta solo a la parte de arriba de la zona
	UPROPERTY(EditAnywhere, Category="Zone")
	bool bFitVisualToZone = true;
};
