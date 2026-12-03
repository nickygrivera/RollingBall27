#pragma once

#include "CoreMinimal.h"
#include "Actors/TriggerZoneBase.h"
#include "GoalZone.generated.h"

//plaza del pueblo, condicion de victoria
//solo se gana si la bola llega con la nieve minima, si no se avisa de cuanta falta
UCLASS()
class ROLLINGBALL27_API AGoalZone : public ATriggerZoneBase
{
	GENERATED_BODY()

public:
	AGoalZone();

	float GetRequiredSnow() const { return RequiredSnow; }

protected:
	virtual void OnPlayerEnter(ASnowballPawn* Player) override;

private:
	//probar con otros valores, con 55 hay margen para unos 3 golpes
	UPROPERTY(EditAnywhere, Category="Goal")
	float RequiredSnow = 55.f;
};
