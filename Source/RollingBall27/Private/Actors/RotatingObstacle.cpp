#include "Actors/RotatingObstacle.h"

#include "GameFramework/RotatingMovementComponent.h"

ARotatingObstacle::ARotatingObstacle()
{
	//crea un componente rotating movement en este actor como el blades del año pasado
	RotatingMovement = CreateDefaultSubobject<URotatingMovementComponent>(TEXT("RotatingMovement"));

	//aspa larga y baja a ras de suelo
	MeshSize = FVector(900.f, 40.f, 60.f);
	MeshOffset = FVector(0.f, 0.f, 40.f);
}

void ARotatingObstacle::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	RotatingMovement->RotationRate = FRotator(0.f, RotationSpeed, 0.f);
}
