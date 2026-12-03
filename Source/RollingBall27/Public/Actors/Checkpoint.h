#pragma once

#include "CoreMinimal.h"
#include "Actors/TriggerZoneBase.h"
#include "Checkpoint.generated.h"

//punto de control, al pasar guarda donde reaparece la bola si cae al agua o al vacio
UCLASS()
class ROLLINGBALL27_API ACheckpoint : public ATriggerZoneBase
{
	GENERATED_BODY()

public:
	ACheckpoint();

	virtual void OnConstruction(const FTransform& Transform) override;

protected:
	virtual void OnPlayerEnter(ASnowballPawn* Player) override;

private:
	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<USceneComponent> SpawnPoint;

	//bandera que cambia de color al activarse
	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<UStaticMeshComponent> Flag;

	UPROPERTY(EditAnywhere, Category="Greybox")
	FLinearColor ActiveColor = FLinearColor(0.3f, 1.f, 0.45f);

	bool bActivated = false;
};
