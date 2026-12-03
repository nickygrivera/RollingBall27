#pragma once

#include "CoreMinimal.h"
#include "Actors/ObstacleBase.h"
#include "MovingObstacle.generated.h"

class UInterpToMovementComponent;

//prensa de hielo que sube y baja, es el trap del año pasado heredando de obstaclebase
//usa un interptomovement en ping pong entre su posicion y una distancia hacia abajo
UCLASS()
class ROLLINGBALL27_API AMovingObstacle : public AObstacleBase
{
	GENERATED_BODY()

public:
	AMovingObstacle();

	virtual void OnConstruction(const FTransform& Transform) override;

protected:
	virtual void BeginPlay() override;

private:
	void UpdateControlPoints();

	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<UInterpToMovementComponent> InterpToMovement;

	//distancia que baja la prensa desde donde se coloca
	UPROPERTY(EditAnywhere, Category="Obstacle")
	float TravelDistance = 260.f;

	//segundos que tarda en hacer un recorrido, cambiarlo en cada prensa para que no vayan sincronizadas
	UPROPERTY(EditAnywhere, Category="Obstacle")
	float Duration = 1.4f;
};
