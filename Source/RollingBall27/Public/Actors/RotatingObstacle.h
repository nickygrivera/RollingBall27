#pragma once

#include "CoreMinimal.h"
#include "Actors/ObstacleBase.h"
#include "RotatingObstacle.generated.h"

class URotatingMovementComponent;

//aspas de la quitanieves, es el blades del año pasado heredando de obstaclebase
//gira con un rotatingmovementcomponent y golpea a la bola al pasar
UCLASS()
class ROLLINGBALL27_API ARotatingObstacle : public AObstacleBase
{
	GENERATED_BODY()

public:
	ARotatingObstacle();

	virtual void OnConstruction(const FTransform& Transform) override;

private:
	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<URotatingMovementComponent> RotatingMovement;

	//grados por segundo, negativo para girar al otro lado
	UPROPERTY(EditAnywhere, Category="Obstacle")
	float RotationSpeed = 70.f;
};
