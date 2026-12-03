#include "Actors/PickupBase.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Core/SnowballPawn.h"
#include "Core/SnowFeedback.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

APickupBase::APickupBase()
{
	PrimaryActorTick.bCanEverTick = true;

	Trigger = CreateDefaultSubobject<USphereComponent>(TEXT("Trigger"));
	Trigger->SetSphereRadius(70.f);
	Trigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	RootComponent = Trigger;

	//el mesh es solo visual, la bola lo atraviesa y lo recoge con el trigger
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Trigger);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Mesh->SetGenerateOverlapEvents(false);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		Mesh->SetStaticMesh(CubeMesh.Object);
	}
}

void APickupBase::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	//meshscale es el tamaño comparado con un cubo de 100 cm, asi el copo importado ocupa lo mismo que el cubo greybox
	if (DisplayMesh != nullptr)
	{
		Mesh->SetStaticMesh(DisplayMesh);
	}
	float BiggestSide = 100.f;
	if (const UStaticMesh* StaticMesh = Mesh->GetStaticMesh())
	{
		BiggestSide = FMath::Max(StaticMesh->GetBoundingBox().GetSize().GetMax(), 1.f);
	}
	Mesh->SetRelativeScale3D(MeshScale * (100.f / BiggestSide));
	if (bUseGreyboxColor)
	{
		SnowFeedback::ApplyGreyboxColor(Mesh, GreyboxColor, true);
	}
	else
	{
		//sin color greybox se usa el material propio del modelo importado
		Mesh->EmptyOverrideMaterials();
	}
}

void APickupBase::BeginPlay()
{
	Super::BeginPlay();

	if (bUseGreyboxColor)
	{
		SnowFeedback::ApplyGreyboxColor(Mesh, GreyboxColor, false);
	}

	BaseMeshZ = Mesh->GetRelativeLocation().Z;
	//tiempo inicial aleatorio para que no floten todos a la vez
	RunningTime = FMath::FRandRange(0.f, 10.f);
	Trigger->OnComponentBeginOverlap.AddDynamic(this, &APickupBase::HandleOverlap);
}

void APickupBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//flota y gira para llamar la atencion del jugador
	RunningTime += DeltaTime;
	FVector Location = Mesh->GetRelativeLocation();
	Location.Z = BaseMeshZ + FMath::Sin(RunningTime * BobSpeed) * BobHeight;
	Mesh->SetRelativeLocation(Location);
	Mesh->AddWorldRotation(FRotator(0.f, SpinSpeed * DeltaTime, 0.f));
}

void APickupBase::HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	ASnowballPawn* Player = Cast<ASnowballPawn>(OtherActor);
	if (Player == nullptr || bCollected)
	{
		return;
	}

	//patron template method, el padre hace lo comun y el hijo su efecto
	bCollected = true;
	ApplyEffect(Player);
	SnowFeedback::PlayAt(this, PickupSound, PickupEffect, GetActorLocation());
	Destroy();
}
