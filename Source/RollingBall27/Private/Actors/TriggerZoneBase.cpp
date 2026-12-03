#include "Actors/TriggerZoneBase.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Core/SnowballPawn.h"
#include "Core/SnowFeedback.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

ATriggerZoneBase::ATriggerZoneBase()
{
	PrimaryActorTick.bCanEverTick = false;

	Zone = CreateDefaultSubobject<UBoxComponent>(TEXT("Zone"));
	Zone->SetCollisionProfileName(TEXT("Trigger"));
	Zone->ShapeColor = FColor::Cyan;
	RootComponent = Zone;

	Visual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Visual"));
	Visual->SetupAttachment(Zone);
	Visual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Visual->SetGenerateOverlapEvents(false);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		Visual->SetStaticMesh(CubeMesh.Object);
	}
}

void ATriggerZoneBase::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	Zone->SetBoxExtent(ZoneExtent);
	Visual->SetRelativeScale3D(VisualSize / 100.f);
	Visual->SetRelativeLocation(VisualOffset);
	ApplyVisualColor(GreyboxColor, true);
}

void ATriggerZoneBase::BeginPlay()
{
	Super::BeginPlay();

	ApplyVisualColor(GreyboxColor, false);
	Zone->OnComponentBeginOverlap.AddDynamic(this, &ATriggerZoneBase::HandleBeginOverlap);
	Zone->OnComponentEndOverlap.AddDynamic(this, &ATriggerZoneBase::HandleEndOverlap);
}

void ATriggerZoneBase::ApplyVisualColor(const FLinearColor& Color, bool bTransient)
{
	if (bUseGreyboxColor)
	{
		SnowFeedback::ApplyGreyboxColor(Visual, Color, bTransient);
	}
}

void ATriggerZoneBase::HandleBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (ASnowballPawn* Player = Cast<ASnowballPawn>(OtherActor))
	{
		SnowFeedback::PlayAt(this, EnterSound, EnterEffect, Player->GetActorLocation());
		OnPlayerEnter(Player);
	}
}

void ATriggerZoneBase::HandleEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (ASnowballPawn* Player = Cast<ASnowballPawn>(OtherActor))
	{
		OnPlayerExit(Player);
	}
}
