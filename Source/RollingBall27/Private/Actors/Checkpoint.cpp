#include "Actors/Checkpoint.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Core/SnowballPawn.h"
#include "Core/SnowFeedback.h"
#include "Core/SnowGameMode.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"

ACheckpoint::ACheckpoint()
{
	SpawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("SpawnPoint"));
	SpawnPoint->SetupAttachment(Zone);
	SpawnPoint->SetRelativeLocation(FVector(0.f, 0.f, 0.f));

	Flag = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Flag"));
	Flag->SetupAttachment(Zone);
	Flag->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CylinderMesh.Succeeded())
	{
		Visual->SetStaticMesh(CylinderMesh.Object);
	}
	if (CubeMesh.Succeeded())
	{
		Flag->SetStaticMesh(CubeMesh.Object);
	}

	//la zona ocupa todo el ancho del camino para que no se pueda saltar
	ZoneExtent = FVector(120.f, 600.f, 300.f);
	GreyboxColor = FLinearColor(0.55f, 0.55f, 0.6f);
}

void ACheckpoint::OnConstruction(const FTransform& Transform)
{
	//el poste se coloca en un lateral de la zona y la bandera arriba del poste
	VisualSize = FVector(20.f, 20.f, 320.f);
	VisualOffset = FVector(0.f, ZoneExtent.Y - 60.f, -ZoneExtent.Z + 160.f);

	Super::OnConstruction(Transform);

	Flag->SetRelativeScale3D(FVector(0.05f, 1.2f, 0.7f));
	Flag->SetRelativeLocation(VisualOffset + FVector(0.f, -60.f, 125.f));
	if (bUseGreyboxColor)
	{
		SnowFeedback::ApplyGreyboxColor(Flag, GreyboxColor, true);
	}

	//la bola reaparece un poco por encima del suelo
	SpawnPoint->SetRelativeLocation(FVector(0.f, 0.f, -ZoneExtent.Z + 120.f));
}

void ACheckpoint::OnPlayerEnter(ASnowballPawn* Player)
{
	if (bActivated)
	{
		return;
	}
	bActivated = true;

	if (ASnowGameMode* GameMode = GetWorld()->GetAuthGameMode<ASnowGameMode>())
	{
		GameMode->SetCheckpoint(SpawnPoint->GetComponentTransform());
	}

	if (bUseGreyboxColor)
	{
		SnowFeedback::ApplyGreyboxColor(Flag, ActiveColor, false);
	}
	Player->PlayScreenFlash(ActiveColor, 0.2f);
}
