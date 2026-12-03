#include "Core/SnowballPawn.h"

#include "Camera/CameraComponent.h"
#include "Components/AudioComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Core/SnowFeedback.h"
#include "Core/SnowGameMode.h"
#include "Core/SnowMassComponent.h"
#include "Core/SnowPlayerController.h"
#include "EnhancedInputComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "Engine/World.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputAction.h"
#include "NiagaraComponent.h"
#include "UObject/ConstructorHelpers.h"

#define LOCTEXT_NAMESPACE "SnowballPawn"

ASnowballPawn::ASnowballPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	//la bola es el root y es lo que simula fisicas, igual que en la practica del año pasado
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (SphereMesh.Succeeded())
	{
		Mesh->SetStaticMesh(SphereMesh.Object);
	}

	//material blanco de nieve por defecto, se puede cambiar en el blueprint
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> SnowMaterial(TEXT("/Game/Greybox/MI_Nieve.MI_Nieve"));
	if (SnowMaterial.Succeeded())
	{
		Mesh->SetMaterial(0, SnowMaterial.Object);
	}

	Mesh->SetCollisionProfileName(UCollisionProfile::PhysicsActor_ProfileName);
	Mesh->SetSimulatePhysics(true);
	Mesh->SetEnableGravity(true);
	Mesh->SetGenerateOverlapEvents(true);
	Mesh->SetLinearDamping(0.15f);
	Mesh->SetAngularDamping(0.3f);
	//ccd hace que la fisica compruebe el recorrido entre frames y asi la bola no atraviesa paredes finas a mucha velocidad
	Mesh->SetUseCCD(true);

	//el springarm usa rotacion y escala absolutas para que la camara no gire con la bola ni crezca con ella
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(Mesh);
	SpringArm->SetUsingAbsoluteRotation(true);
	SpringArm->SetUsingAbsoluteScale(true);
	SpringArm->SetRelativeRotation(FRotator(-24.f, 0.f, 0.f));
	SpringArm->TargetArmLength = BaseArmLength;
	SpringArm->bEnableCameraLag = true;
	SpringArm->CameraLagSpeed = 8.f;
	SpringArm->bDoCollisionTest = true;
	SpringArm->ProbeSize = 15.f;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
	Camera->SetFieldOfView(BaseFieldOfView);

	SnowMass = CreateDefaultSubobject<USnowMassComponent>(TEXT("SnowMass"));

	RollingAudio = CreateDefaultSubobject<UAudioComponent>(TEXT("RollingAudio"));
	RollingAudio->SetupAttachment(Mesh);
	RollingAudio->bAutoActivate = false;

	TrailEffect = CreateDefaultSubobject<UNiagaraComponent>(TEXT("TrailEffect"));
	TrailEffect->SetupAttachment(Mesh);
	TrailEffect->SetUsingAbsoluteRotation(true);
	TrailEffect->bAutoActivate = false;
}

void ASnowballPawn::BeginPlay()
{
	Super::BeginPlay();

	SnowMass->OnMelted.AddDynamic(this, &ASnowballPawn::HandleMelted);

	if (RollingSound != nullptr)
	{
		RollingAudio->SetSound(RollingSound);
		RollingAudio->SetVolumeMultiplier(0.f);
		RollingAudio->Play();
	}

	if (TrailSystem != nullptr)
	{
		TrailEffect->SetAsset(TrailSystem);
	}
}

void ASnowballPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	bGrounded = CheckGrounded();
	const FVector Velocity = Mesh->GetPhysicsLinearVelocity();

	//se detecta el aterrizaje comparando el frame anterior con el actual
	if (bGrounded && !bWasGrounded && LastVerticalSpeed < -LandImpactSpeed)
	{
		OnLanded(-LastVerticalSpeed);
	}
	bWasGrounded = bGrounded;
	LastVerticalSpeed = Velocity.Z;

	ClampSpeed(Velocity);
	ApplyBrake(Velocity, DeltaTime);
	UpdateRollingFeedback(Velocity, DeltaTime);
	UpdateCamera(Velocity, DeltaTime);
}

void ASnowballPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	//con enhanced input el inputcomponent es un uenhancedinputcomponent
	if (UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		//triggered se llama cada frame mientras se mantiene la tecla
		Input->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ASnowballPawn::Move);
		//started solo el frame en el que se pulsa
		Input->BindAction(JumpAction, ETriggerEvent::Started, this, &ASnowballPawn::Jump);
	}
}

//ia_move es de tipo axis2d como en la practica del año pasado
void ASnowballPawn::Move(const FInputActionValue& InputActionValue)
{
	if (!CanReceiveInput())
	{
		return;
	}

	LastMoveInputTime = GetWorld()->GetTimeSeconds();
	const FVector2D Input = InputActionValue.Get<FVector2D>();
	//y es adelante y atras (w/s) y x es derecha e izquierda (d/a)
	const FVector Direction = FVector(Input.Y, Input.X, 0.f).GetClampedToMaxSize(1.f);
	const float Acceleration = bGrounded ? MoveAcceleration : MoveAcceleration * AirControl;

	//el ultimo parametro a true hace que sea aceleracion, asi la masa no influye en el control
	Mesh->AddForce(Direction * Acceleration, NAME_None, true);
}

//la bola solo salta si esta tocando el suelo
void ASnowballPawn::Jump()
{
	if (!CanReceiveInput() || !bGrounded)
	{
		return;
	}

	//se cambia directamente la velocidad vertical para que el salto sea igual aunque la bola pese mas
	FVector Velocity = Mesh->GetPhysicsLinearVelocity();
	Velocity.Z = JumpVelocity;
	Mesh->SetPhysicsLinearVelocity(Velocity);
	bGrounded = false;

	SnowFeedback::PlayAt(this, JumpSound, nullptr, GetActorLocation());
}

void ASnowballPawn::Launch(float UpVelocity)
{
	FVector Velocity = Mesh->GetPhysicsLinearVelocity();
	Velocity.Z = UpVelocity;
	Mesh->SetPhysicsLinearVelocity(Velocity);
	bGrounded = false;
	AddCameraTrauma(0.25f);
}

void ASnowballPawn::ApplyHit(const FVector& FromLocation, float KnockbackStrength, float SnowDamage)
{
	const float Now = GetWorld()->GetTimeSeconds();
	if (Now - LastHitTime < HitCooldown)
	{
		return;
	}
	LastHitTime = Now;

	//el empuje va desde el obstaculo hacia la bola y un poco hacia arriba
	FVector Direction = GetActorLocation() - FromLocation;
	Direction.Z = 0.f;
	if (!Direction.Normalize())
	{
		Direction = -Mesh->GetPhysicsLinearVelocity().GetSafeNormal2D();
		if (Direction.IsNearlyZero())
		{
			Direction = FVector::BackwardVector;
		}
	}
	Direction.Z = 0.35f;
	Direction.Normalize();
	Mesh->AddImpulse(Direction * KnockbackStrength, NAME_None, true);

	if (SnowDamage > 0.f)
	{
		SnowMass->RemoveSnow(SnowDamage);
		AddCameraTrauma(0.6f);
		PlayScreenFlash(FLinearColor(1.f, 0.25f, 0.2f), 0.45f);
		SnowFeedback::PlayAt(this, HitSound, HitEffect, GetActorLocation());
	}
	else
	{
		AddCameraTrauma(0.3f);
	}
}

void ASnowballPawn::RespawnAt(const FTransform& SpawnTransform)
{
	Mesh->SetPhysicsLinearVelocity(FVector::ZeroVector);
	Mesh->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
	SetActorLocation(SpawnTransform.GetLocation(), false, nullptr, ETeleportType::TeleportPhysics);
	bGrounded = false;
	bWasGrounded = false;
	LastVerticalSpeed = 0.f;
	AddCameraTrauma(0.4f);
}

//si la bola cae por debajo del killz del mundo no se destruye, vuelve al checkpoint
void ASnowballPawn::FellOutOfWorld(const UDamageType& DamageType)
{
	if (ASnowGameMode* GameMode = GetSnowGameMode())
	{
		GameMode->RespawnPlayer();
		return;
	}

	Super::FellOutOfWorld(DamageType);
}

void ASnowballPawn::AddCameraTrauma(float Amount)
{
	CameraTrauma = FMath::Clamp(CameraTrauma + Amount, 0.f, 1.f);
}

void ASnowballPawn::PlayScreenFlash(const FLinearColor& Color, float Intensity) const
{
	if (ASnowPlayerController* SnowController = Cast<ASnowPlayerController>(GetController()))
	{
		SnowController->PlayScreenFlash(Color, Intensity);
	}
}

void ASnowballPawn::HandleMelted()
{
	if (ASnowGameMode* GameMode = GetSnowGameMode())
	{
		GameMode->EndGame(false, LOCTEXT("Melted", "Te has derretido"));
	}
}

bool ASnowballPawn::CheckGrounded() const
{
	//se lanza una esfera pequeña hacia abajo desde el centro de la bola, es mas fiable que una linea en los bordes
	const float Radius = Mesh->Bounds.BoxExtent.Z;
	const float ProbeRadius = Radius * 0.5f;
	const FVector Start = GetActorLocation();
	const FVector End = Start - FVector(0.f, 0.f, Radius - ProbeRadius + GroundCheckDistance);

	FCollisionQueryParams Params(SCENE_QUERY_STAT(SnowballGround), false, this);
	return GetWorld()->SweepTestByChannel(Start, End, FQuat::Identity, ECC_Visibility, FCollisionShape::MakeSphere(ProbeRadius), Params);
}

bool ASnowballPawn::CanReceiveInput() const
{
	const ASnowGameMode* GameMode = GetSnowGameMode();
	return GameMode != nullptr && GameMode->IsPlaying();
}

ASnowGameMode* ASnowballPawn::GetSnowGameMode() const
{
	return GetWorld() != nullptr ? GetWorld()->GetAuthGameMode<ASnowGameMode>() : nullptr;
}

void ASnowballPawn::OnLanded(float ImpactSpeed)
{
	AddCameraTrauma(FMath::Clamp(ImpactSpeed / 2500.f, 0.1f, 0.45f));
	const FVector Bottom = GetActorLocation() - FVector(0.f, 0.f, Mesh->Bounds.BoxExtent.Z);
	SnowFeedback::PlayAt(this, LandSound, LandEffect, Bottom);
}

void ASnowballPawn::ClampSpeed(FVector Velocity)
{
	bool bChanged = false;

	const float HorizontalSpeed = Velocity.Size2D();
	if (HorizontalSpeed > MaxSpeed)
	{
		const float Ratio = MaxSpeed / HorizontalSpeed;
		Velocity.X *= Ratio;
		Velocity.Y *= Ratio;
		bChanged = true;
	}

	if (Velocity.Z < -MaxFallSpeed)
	{
		Velocity.Z = -MaxFallSpeed;
		bChanged = true;
	}

	if (bChanged)
	{
		Mesh->SetPhysicsLinearVelocity(Velocity);
	}
}

void ASnowballPawn::ApplyBrake(const FVector& Velocity, float DeltaTime)
{
	//solo frena en el suelo y cuando hace un momento que no se pulsa ninguna tecla de movimiento
	const bool bHasInput = GetWorld()->GetTimeSeconds() - LastMoveInputTime < 0.1f;
	const float Speed = Velocity.Size2D();
	if (!bGrounded || bHasInput || Speed < 1.f || DeltaTime <= 0.f)
	{
		return;
	}

	//la frenada nunca es mayor que la velocidad que queda, asi no se pasa y va hacia atras
	const float Deceleration = FMath::Min(BrakeDeceleration, Speed / DeltaTime);
	Mesh->AddForce(-Velocity.GetSafeNormal2D() * Deceleration, NAME_None, true);

	//el giro baja en la misma proporcion para que la bola no siga rodando sobre el sitio
	const float Factor = FMath::Max(0.f, 1.f - Deceleration * DeltaTime / Speed);
	Mesh->SetPhysicsAngularVelocityInDegrees(Mesh->GetPhysicsAngularVelocityInDegrees() * Factor);
}

void ASnowballPawn::UpdateRollingFeedback(const FVector& Velocity, float DeltaTime)
{
	const float SpeedRatio = FMath::Clamp(Velocity.Size2D() / MaxSpeed, 0.f, 1.f);

	//el sonido de rodar solo suena en el suelo y sube con la velocidad
	if (RollingAudio->IsPlaying())
	{
		const float TargetVolume = bGrounded ? SpeedRatio : 0.f;
		RollingAudio->SetVolumeMultiplier(FMath::FInterpTo(RollingAudio->VolumeMultiplier, TargetVolume, DeltaTime, 8.f));
		RollingAudio->SetPitchMultiplier(0.8f + 0.5f * SpeedRatio);
	}

	//la estela de nieve solo aparece al rodar rapido por el suelo
	const bool bShouldTrail = TrailSystem != nullptr && bGrounded && Velocity.Size2D() > TrailMinSpeed;
	if (bShouldTrail != TrailEffect->IsActive())
	{
		bShouldTrail ? TrailEffect->Activate() : TrailEffect->Deactivate();
	}
}

void ASnowballPawn::UpdateCamera(const FVector& Velocity, float DeltaTime)
{
	const float SpeedRatio = FMath::Clamp(Velocity.Size2D() / MaxSpeed, 0.f, 1.f);

	//con velocidad el angulo de vision se abre, da sensacion de bajar rapido por la montaña
	const float TargetFov = BaseFieldOfView + SpeedFieldOfViewBoost * SpeedRatio;
	Camera->SetFieldOfView(FMath::FInterpTo(Camera->FieldOfView, TargetFov, DeltaTime, 4.f));

	//la camara mira un poco por delante de la bola para ver lo que viene, el offset va en espacio de mundo
	const FVector LookAhead = FVector(Velocity.X, Velocity.Y, 0.f).GetClampedToMaxSize(MaxSpeed) / MaxSpeed * LookAheadDistance;
	SpringArm->TargetOffset = FMath::VInterpTo(SpringArm->TargetOffset, LookAhead, DeltaTime, 2.f);

	//la camara se aleja cuando la bola crece para que siempre se vea el camino
	const float Scale = SnowMass->GetCurrentScale();
	const float TargetArm = BaseArmLength * (1.f + (Scale - 1.f) * ArmScaleInfluence);
	SpringArm->TargetArmLength = FMath::FInterpTo(SpringArm->TargetArmLength, TargetArm, DeltaTime, 3.f);

	//shake por trauma, el valor baja con el tiempo y se eleva al cuadrado para que los golpes fuertes se noten mas
	CameraTrauma = FMath::Max(0.f, CameraTrauma - TraumaDecay * DeltaTime);
	const float Shake = CameraTrauma * CameraTrauma;
	ShakeTime += DeltaTime * ShakeFrequency;

	const FVector Offset(
		0.f,
		FMath::PerlinNoise1D(ShakeTime) * ShakeMaxOffset * Shake,
		FMath::PerlinNoise1D(ShakeTime + 37.f) * ShakeMaxOffset * Shake);
	const float Roll = FMath::PerlinNoise1D(ShakeTime + 71.f) * ShakeMaxRoll * Shake;

	Camera->SetRelativeLocation(Offset);
	Camera->SetRelativeRotation(FRotator(0.f, 0.f, Roll));
}

#undef LOCTEXT_NAMESPACE
