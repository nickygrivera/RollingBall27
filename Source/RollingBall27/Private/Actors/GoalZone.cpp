#include "Actors/GoalZone.h"

#include "Components/StaticMeshComponent.h"
#include "Core/SnowballPawn.h"
#include "Core/SnowGameMode.h"
#include "Core/SnowMassComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"

#define LOCTEXT_NAMESPACE "GoalZone"

AGoalZone::AGoalZone()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (CylinderMesh.Succeeded())
	{
		Visual->SetStaticMesh(CylinderMesh.Object);
	}

	ZoneExtent = FVector(350.f, 350.f, 150.f);
	VisualSize = FVector(700.f, 700.f, 10.f);
	VisualOffset = FVector(0.f, 0.f, -145.f);
	GreyboxColor = FLinearColor(0.3f, 0.9f, 0.45f);
}

void AGoalZone::OnPlayerEnter(ASnowballPawn* Player)
{
	ASnowGameMode* GameMode = GetWorld()->GetAuthGameMode<ASnowGameMode>();
	if (GameMode == nullptr)
	{
		return;
	}

	const float Snow = Player->GetSnowMass()->GetSnow();
	if (Snow >= RequiredSnow)
	{
		GameMode->EndGame(true, LOCTEXT("Won", "Ya eres el muñeco de nieve del pueblo"));
		return;
	}

	//si no llega a la nieve minima no pierde, puede volver a por mas copos si le queda tiempo
	GameMode->ShowMessage(
		FText::Format(LOCTEXT("NotEnough", "Te faltan {0} de nieve"), FText::AsNumber(FMath::CeilToInt(RequiredSnow - Snow))),
		FLinearColor(1.f, 0.8f, 0.3f));
	GameMode->HelpPlayerReach(GetActorLocation(), RequiredSnow - Snow);
}

#undef LOCTEXT_NAMESPACE
