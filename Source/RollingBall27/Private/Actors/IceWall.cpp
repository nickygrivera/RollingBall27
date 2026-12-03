#include "Actors/IceWall.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Core/SnowballPawn.h"
#include "Core/SnowFeedback.h"
#include "Core/SnowGameMode.h"
#include "Core/SnowMassComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"

#define LOCTEXT_NAMESPACE "IceWall"

AIceWall::AIceWall()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Root);
	Mesh->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		Mesh->SetStaticMesh(CubeMesh.Object);
	}

	//la caja de deteccion es un poco mas grande que el muro para enterarse antes del choque
	DetectBox = CreateDefaultSubobject<UBoxComponent>(TEXT("DetectBox"));
	DetectBox->SetupAttachment(Root);
	DetectBox->SetCollisionProfileName(TEXT("OverlapAllDynamic"));

	FrontText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("FrontText"));
	FrontText->SetupAttachment(Root);
	FrontText->SetHorizontalAlignment(EHTA_Center);
	FrontText->SetVerticalAlignment(EVRTA_TextCenter);
	FrontText->SetWorldSize(110.f);
	FrontText->SetTextRenderColor(FColor(20, 60, 120));
}

void AIceWall::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	Mesh->SetRelativeScale3D(WallSize / 100.f);
	Mesh->SetRelativeLocation(FVector(0.f, 0.f, WallSize.Z * 0.5f));
	DetectBox->SetBoxExtent(WallSize * 0.5f + FVector(25.f, 0.f, 0.f));
	DetectBox->SetRelativeLocation(FVector(0.f, 0.f, WallSize.Z * 0.5f));

	//el numero solo se ve por delante, la bola llega desde la x negativa
	FrontText->SetText(FText::Format(LOCTEXT("Required", "NIEVE {0}"), FText::AsNumber(FMath::RoundToInt(RequiredSnow))));
	FrontText->SetRelativeLocationAndRotation(FVector(-WallSize.X * 0.5f - 2.f, 0.f, WallSize.Z * 0.5f), FRotator(0.f, 180.f, 0.f));

	if (bUseGreyboxColor)
	{
		SnowFeedback::ApplyGreyboxColor(Mesh, GreyboxColor, true);
	}
}

void AIceWall::BeginPlay()
{
	Super::BeginPlay();

	if (bUseGreyboxColor)
	{
		SnowFeedback::ApplyGreyboxColor(Mesh, GreyboxColor, false);
	}
	DetectBox->OnComponentBeginOverlap.AddDynamic(this, &AIceWall::HandleOverlap);
}

void AIceWall::HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ASnowballPawn* Player = Cast<ASnowballPawn>(OtherActor);
	if (Player == nullptr || bBroken)
	{
		return;
	}

	if (Player->GetSnowMass()->GetSnow() >= RequiredSnow)
	{
		Break(Player);
		return;
	}

	//no tiene nieve suficiente, rebota sin perder nieve
	Player->ApplyHit(GetActorLocation(), BounceStrength, 0.f);
	SnowFeedback::PlayAt(this, BlockedSound, nullptr, Player->GetActorLocation());

	//no hace falta mensaje, el propio muro ya dice la nieve que pide
	if (ASnowGameMode* GameMode = GetWorld()->GetAuthGameMode<ASnowGameMode>())
	{
		GameMode->HelpPlayerReach(GetActorLocation(), RequiredSnow - Player->GetSnowMass()->GetSnow());
	}
}

void AIceWall::Break(ASnowballPawn* Player)
{
	bBroken = true;

	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Mesh->SetVisibility(false);
	DetectBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	FrontText->SetVisibility(false);

	//sin trozos de hielo, solo particulas y sonido, asi no quedan bloques por el camino
	SnowFeedback::PlayAt(this, BreakSound, BreakEffect, Player->GetActorLocation());
	Player->AddCameraTrauma(0.5f);
	Player->PlayScreenFlash(FLinearColor(0.7f, 0.9f, 1.f), 0.35f);

	if (ASnowGameMode* GameMode = GetWorld()->GetAuthGameMode<ASnowGameMode>())
	{
		GameMode->ShowMessage(LOCTEXT("Broken", "¡Muro roto!"), FLinearColor(0.6f, 0.9f, 1.f));
	}

	//se espera un poco a destruir el actor para que acabe el sonido
	SetLifeSpan(1.5f);
}

#undef LOCTEXT_NAMESPACE
