#include "Actors/TimePickup.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Core/SnowGameMode.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"

#define LOCTEXT_NAMESPACE "TimePickup"

ATimePickup::ATimePickup()
{
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (CylinderMesh.Succeeded())
	{
		Mesh->SetStaticMesh(CylinderMesh.Object);
	}

	//disco dorado de pie como la esfera de un reloj, al girar se ve de frente y de lado
	MeshScale = FVector(0.8f, 0.8f, 0.12f);
	Mesh->SetRelativeRotation(FRotator(90.f, 0.f, 0.f));
	GreyboxColor = FLinearColor(1.f, 0.75f, 0.1f);

	//el texto va en el trigger y no en el mesh para que no gire con el
	LabelText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("LabelText"));
	LabelText->SetupAttachment(Trigger);
	LabelText->SetRelativeLocationAndRotation(FVector(0.f, 0.f, 110.f), FRotator(0.f, 180.f, 0.f));
	LabelText->SetHorizontalAlignment(EHTA_Center);
	LabelText->SetVerticalAlignment(EVRTA_TextCenter);
	LabelText->SetWorldSize(48.f);
	LabelText->SetTextRenderColor(FColor::Black);
}

void ATimePickup::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	LabelText->SetText(FText::Format(LOCTEXT("Label", "+{0} s"), FText::AsNumber(FMath::RoundToInt(SecondsToAdd))));
}

void ATimePickup::ApplyEffect(ASnowballPawn* Player)
{
	if (ASnowGameMode* GameMode = GetWorld()->GetAuthGameMode<ASnowGameMode>())
	{
		GameMode->AddTime(SecondsToAdd);
		GameMode->ShowMessage(FText::Format(LOCTEXT("Time", "+{0} segundos"), FText::AsNumber(FMath::RoundToInt(SecondsToAdd))), FLinearColor(1.f, 0.85f, 0.3f));
	}
}

#undef LOCTEXT_NAMESPACE
