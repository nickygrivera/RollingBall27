#include "Actors/KillZone.h"

#include "Core/SnowballPawn.h"
#include "Core/SnowGameMode.h"
#include "Engine/World.h"

AKillZone::AKillZone()
{
	ZoneExtent = FVector(500.f, 500.f, 100.f);
	GreyboxColor = FLinearColor(0.1f, 0.35f, 0.8f);
}

void AKillZone::OnConstruction(const FTransform& Transform)
{
	if (bFitVisualToZone)
	{
		VisualSize = FVector(ZoneExtent.X * 2.f, ZoneExtent.Y * 2.f, 10.f);
		VisualOffset = FVector(0.f, 0.f, ZoneExtent.Z - 5.f);
	}

	Super::OnConstruction(Transform);
}

void AKillZone::OnPlayerEnter(ASnowballPawn* Player)
{
	if (ASnowGameMode* GameMode = GetWorld()->GetAuthGameMode<ASnowGameMode>())
	{
		GameMode->RespawnPlayer();
	}
}
