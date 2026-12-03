#include "Actors/HeatZone.h"

#include "Components/AudioComponent.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Core/SnowballPawn.h"
#include "Core/SnowGameMode.h"
#include "Core/SnowMassComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "NiagaraComponent.h"
#include "UObject/ConstructorHelpers.h"

#define LOCTEXT_NAMESPACE "HeatZone"

AHeatZone::AHeatZone()
{
	PrimaryActorTick.bCanEverTick = true;

	SizzleAudio = CreateDefaultSubobject<UAudioComponent>(TEXT("SizzleAudio"));
	SizzleAudio->SetupAttachment(Zone);
	SizzleAudio->bAutoActivate = false;

	FireEffect = CreateDefaultSubobject<UNiagaraComponent>(TEXT("FireEffect"));
	FireEffect->SetupAttachment(Zone);
	//el fuego sale desde el suelo de la zona y mas grande, el efecto del pack esta pensado para una fogata pequeña
	//probar con otros valores de escala si se cambia el efecto
	FireEffect->SetRelativeLocation(FVector(0.f, 0.f, -140.f));
	FireEffect->SetRelativeScale3D(FVector(3.f));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (CylinderMesh.Succeeded())
	{
		Visual->SetStaticMesh(CylinderMesh.Object);
	}

	ZoneExtent = FVector(180.f, 180.f, 150.f);
	VisualSize = FVector(160.f, 160.f, 40.f);
	VisualOffset = FVector(0.f, 0.f, -130.f);
	GreyboxColor = FLinearColor(1.f, 0.3f, 0.05f);
}

void AHeatZone::BeginPlay()
{
	Super::BeginPlay();

	if (SizzleSound != nullptr)
	{
		SizzleAudio->SetSound(SizzleSound);
	}

	if (FireSystem != nullptr)
	{
		FireEffect->SetAsset(FireSystem);
		FireEffect->Activate();
	}
}

void AHeatZone::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	ASnowballPawn* Player = PlayerInside.Get();
	const ASnowGameMode* GameMode = GetWorld()->GetAuthGameMode<ASnowGameMode>();
	if (Player == nullptr || GameMode == nullptr || !GameMode->IsPlaying())
	{
		return;
	}

	//se derrite poco a poco mientras siga dentro
	Player->GetSnowMass()->RemoveSnow(MeltPerSecond * DeltaTime);

	//flash naranja y un poco de shake cada medio segundo para que se note el daño continuo
	FlashTimer -= DeltaTime;
	if (FlashTimer <= 0.f)
	{
		FlashTimer = 0.5f;
		Player->PlayScreenFlash(FLinearColor(1.f, 0.45f, 0.1f), 0.25f);
		Player->AddCameraTrauma(0.12f);
	}
}

void AHeatZone::OnPlayerEnter(ASnowballPawn* Player)
{
	PlayerInside = Player;
	FlashTimer = 0.f;

	if (SizzleAudio->Sound != nullptr)
	{
		SizzleAudio->Play();
	}

	if (ASnowGameMode* GameMode = GetWorld()->GetAuthGameMode<ASnowGameMode>())
	{
		GameMode->ShowMessage(LOCTEXT("Hot", "¡Quema! Te estás derritiendo"), FLinearColor(1.f, 0.55f, 0.2f));
	}
}

void AHeatZone::OnPlayerExit(ASnowballPawn* Player)
{
	PlayerInside.Reset();
	SizzleAudio->FadeOut(0.3f, 0.f);
}

#undef LOCTEXT_NAMESPACE
