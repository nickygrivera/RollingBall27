#include "Actors/BouncePad.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Core/SnowballPawn.h"
#include "Core/SnowFeedback.h"
#include "Engine/CollisionProfile.h"
#include "Engine/StaticMesh.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	constexpr float SquashDuration = 0.35f;
}

ABouncePad::ABouncePad()
{
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Root);
	Mesh->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (CylinderMesh.Succeeded())
	{
		Mesh->SetStaticMesh(CylinderMesh.Object);
	}

	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	Trigger->SetupAttachment(Root);
	Trigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
}

void ABouncePad::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	Mesh->SetRelativeScale3D(PadSize / 100.f);
	Mesh->SetRelativeLocation(FVector(0.f, 0.f, PadSize.Z * 0.5f));
	Trigger->SetBoxExtent(FVector(PadSize.X * 0.5f, PadSize.Y * 0.5f, 40.f));
	Trigger->SetRelativeLocation(FVector(0.f, 0.f, PadSize.Z + 30.f));

	if (PadPhysicalMaterial != nullptr)
	{
		Mesh->SetPhysMaterialOverride(PadPhysicalMaterial);
	}

	if (bUseGreyboxColor)
	{
		SnowFeedback::ApplyGreyboxColor(Mesh, GreyboxColor, true);
	}
}

void ABouncePad::BeginPlay()
{
	Super::BeginPlay();

	if (bUseGreyboxColor)
	{
		SnowFeedback::ApplyGreyboxColor(Mesh, GreyboxColor, false);
	}
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &ABouncePad::HandleOverlap);
}

void ABouncePad::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (SquashTime <= 0.f)
	{
		return;
	}

	//el trampolin se aplasta y recupera su forma para que el salto se note
	SquashTime = FMath::Max(0.f, SquashTime - DeltaTime);
	const float Alpha = FMath::Sin((1.f - SquashTime / SquashDuration) * PI);
	const FVector BaseScale = PadSize / 100.f;
	Mesh->SetRelativeScale3D(FVector(BaseScale.X * (1.f + 0.15f * Alpha), BaseScale.Y * (1.f + 0.15f * Alpha), BaseScale.Z * (1.f - 0.5f * Alpha)));
}

void ABouncePad::HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (ASnowballPawn* Player = Cast<ASnowballPawn>(OtherActor))
	{
		Player->Launch(LaunchVelocity);
		SquashTime = SquashDuration;
		SnowFeedback::PlayAt(this, BounceSound, BounceEffect, GetActorLocation());
	}
}
