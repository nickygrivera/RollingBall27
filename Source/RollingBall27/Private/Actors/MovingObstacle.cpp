#include "Actors/MovingObstacle.h"

#include "Components/InterpToMovementComponent.h"

AMovingObstacle::AMovingObstacle()
{
	InterpToMovement = CreateDefaultSubobject<UInterpToMovementComponent>(TEXT("InterpToMovement"));
	//movimiento tipo ping pong igual que el trap del año pasado
	InterpToMovement->BehaviourType = EInterpToBehaviourType::PingPong;

	MeshSize = FVector(300.f, 300.f, 150.f);
	GreyboxColor = FLinearColor(0.35f, 0.6f, 0.95f);
	SnowDamage = 10.f;

	UpdateControlPoints();
}

void AMovingObstacle::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	UpdateControlPoints();
}

void AMovingObstacle::BeginPlay()
{
	Super::BeginPlay();

	//se recalculan los puntos con los valores de esta instancia antes de empezar a moverse
	//hay que resetearlos primero porque el componente ya los finalizo en su beginplay y si no los porcentajes quedan a cero
	InterpToMovement->ResetControlPoints();
	UpdateControlPoints();
	InterpToMovement->FinaliseControlPoints();
	InterpToMovement->RestartMovement();
}

void AMovingObstacle::UpdateControlPoints()
{
	//la duracion nunca puede ser cero porque el componente divide entre ella
	InterpToMovement->Duration = FMath::Max(Duration, 0.1f);
	InterpToMovement->ControlPoints.Empty();
	InterpToMovement->ControlPoints.Add(FInterpControlPoint(FVector::ZeroVector, true));
	InterpToMovement->ControlPoints.Add(FInterpControlPoint(FVector(0.f, 0.f, -TravelDistance), true));
}
