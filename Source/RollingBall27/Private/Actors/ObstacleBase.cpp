#include "Actors/ObstacleBase.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Core/SnowballPawn.h"
#include "Core/SnowFeedback.h"
#include "Engine/CollisionProfile.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

AObstacleBase::AObstacleBase()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	Root->SetMobility(EComponentMobility::Movable);
	RootComponent = Root;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Root);
	Mesh->SetMobility(EComponentMobility::Movable);
	Mesh->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName);
	//la camara no choca con los obstaculos para que no de saltos al pasar por debajo de una prensa
	Mesh->SetCollisionResponseToChannel(ECC_Camera, ECR_Ignore);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		Mesh->SetStaticMesh(CubeMesh.Object);
	}

	//la caja usa escala absoluta para que su tamaño este en cm reales y no dependa de la escala del mesh
	DamageBox = CreateDefaultSubobject<UBoxComponent>(TEXT("DamageBox"));
	DamageBox->SetupAttachment(Mesh);
	DamageBox->SetUsingAbsoluteScale(true);
	DamageBox->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
}

void AObstacleBase::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	//se escala el mesh segun lo que mide de verdad, asi vale el cubo de 100 cm o un modelo importado como el aspa
	if (DisplayMesh != nullptr)
	{
		Mesh->SetStaticMesh(DisplayMesh);
	}
	FVector BoundsSize(100.f);
	FVector BoundsCenter = FVector::ZeroVector;
	if (const UStaticMesh* StaticMesh = Mesh->GetStaticMesh())
	{
		const FBox Bounds = StaticMesh->GetBoundingBox();
		BoundsSize = Bounds.GetSize().ComponentMax(FVector(0.01f));
		BoundsCenter = Bounds.GetCenter();
	}
	const FVector Scale = MeshSize / BoundsSize;
	Mesh->SetRelativeScale3D(Scale);
	//si el modelo no tiene el pivote en el centro se mueve para que quede centrado igual que el cubo
	Mesh->SetRelativeLocation(MeshOffset - BoundsCenter * Scale);
	DamageBox->SetRelativeLocation(BoundsCenter);
	DamageBox->SetBoxExtent(MeshSize * 0.5f + FVector(DamageMargin));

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

void AObstacleBase::BeginPlay()
{
	Super::BeginPlay();

	if (bUseGreyboxColor)
	{
		SnowFeedback::ApplyGreyboxColor(Mesh, GreyboxColor, false);
	}

	DamageBox->OnComponentBeginOverlap.AddDynamic(this, &AObstacleBase::HandleDamageOverlap);
}

void AObstacleBase::HandleDamageOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (ASnowballPawn* Player = Cast<ASnowballPawn>(OtherActor))
	{
		OnPlayerHit(Player);
	}
}

void AObstacleBase::OnPlayerHit(ASnowballPawn* Player)
{
	Player->ApplyHit(GetActorLocation(), KnockbackStrength, SnowDamage);
	SnowFeedback::PlayAt(this, HitSound, HitEffect, Player->GetActorLocation());
}
