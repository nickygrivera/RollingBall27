#include "Actors/SnowPickup.h"

#include "Components/StaticMeshComponent.h"
#include "Core/SnowballPawn.h"
#include "Core/SnowGameMode.h"
#include "Core/SnowMassComponent.h"
#include "Engine/World.h"

ASnowPickup::ASnowPickup()
{
	//cubo girado como un rombo mientras no se pone el mesh del copo
	//cambiar luego por uno de los copos de fab
	MeshScale = FVector(0.35f);
	Mesh->SetRelativeRotation(FRotator(45.f, 0.f, 45.f));
	GreyboxColor = FLinearColor(0.7f, 0.9f, 1.f);
}

void ASnowPickup::ApplyEffect(ASnowballPawn* Player)
{
	Player->GetSnowMass()->AddSnow(SnowAmount);

	if (ASnowGameMode* GameMode = GetWorld()->GetAuthGameMode<ASnowGameMode>())
	{
		GameMode->RegisterFlakeCollected();
	}
}
