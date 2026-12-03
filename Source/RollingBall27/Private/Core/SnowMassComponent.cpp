#include "Core/SnowMassComponent.h"

#include "Components/PrimitiveComponent.h"
#include "GameFramework/Actor.h"

USnowMassComponent::USnowMassComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void USnowMassComponent::OnRegister()
{
	Super::OnRegister();

	//el valor inicial se pone ya al registrar el componente porque el hud se enlaza al poseer, antes del beginplay
	Snow = FMath::Clamp(StartSnow, 0.f, MaxSnow);
	CurrentScale = GetTargetScale();
}

void USnowMassComponent::BeginPlay()
{
	Super::BeginPlay();

	//al empezar se pone la nieve inicial y la escala sin animacion
	Snow = FMath::Clamp(StartSnow, 0.f, MaxSnow);
	CurrentScale = GetTargetScale();
	ApplyScale();
	ApplyMass();

	//se avisa con delta cero para que cualquiera que ya este escuchando pinte el valor inicial
	OnSnowChanged.Broadcast(Snow, 0.f);
}

void USnowMassComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	//solo se toca la escala mientras esta cambiando para no recalcular la fisica cada frame
	const float TargetScale = GetTargetScale();
	const bool bScaleChanging = !FMath::IsNearlyEqual(CurrentScale, TargetScale, 0.001f) || PopValue > 0.001f;
	if (!bScaleChanging)
	{
		return;
	}

	CurrentScale = FMath::FInterpTo(CurrentScale, TargetScale, DeltaTime, ScaleInterpSpeed);
	PopValue = FMath::FInterpTo(PopValue, 0.f, DeltaTime, PopRecoverSpeed);
	ApplyScale();
}

void USnowMassComponent::AddSnow(float Amount)
{
	if (Amount <= 0.f || bMelted)
	{
		return;
	}

	PopValue = PopAmount;
	SetSnow(Snow + Amount);
}

void USnowMassComponent::RemoveSnow(float Amount)
{
	if (Amount <= 0.f || bMelted)
	{
		return;
	}

	SetSnow(Snow - Amount);
}

float USnowMassComponent::GetSnowPercent() const
{
	return MaxSnow > 0.f ? Snow / MaxSnow : 0.f;
}

void USnowMassComponent::SetSnow(float NewSnow)
{
	const float OldSnow = Snow;
	Snow = FMath::Clamp(NewSnow, 0.f, MaxSnow);

	const float Delta = Snow - OldSnow;
	if (FMath::IsNearlyZero(Delta))
	{
		return;
	}

	ApplyMass();
	OnSnowChanged.Broadcast(Snow, Delta);

	//si se queda sin nieve se avisa una sola vez, el pawn se encarga de terminar la partida
	if (Snow <= 0.f && !bMelted)
	{
		bMelted = true;
		OnMelted.Broadcast();
	}
}

float USnowMassComponent::GetTargetScale() const
{
	return FMath::Lerp(MinScale, MaxScale, GetSnowPercent());
}

void USnowMassComponent::ApplyScale() const
{
	const AActor* Owner = GetOwner();
	USceneComponent* Root = Owner != nullptr ? Owner->GetRootComponent() : nullptr;
	if (Root == nullptr)
	{
		return;
	}

	//al cambiar la escala de un cuerpo con fisica se puede perder la velocidad, se guarda y se vuelve a poner
	UPrimitiveComponent* Body = Cast<UPrimitiveComponent>(Root);
	const bool bSimulating = Body != nullptr && Body->IsSimulatingPhysics();
	const FVector LinearVelocity = bSimulating ? Body->GetPhysicsLinearVelocity() : FVector::ZeroVector;
	const FVector AngularVelocity = bSimulating ? Body->GetPhysicsAngularVelocityInDegrees() : FVector::ZeroVector;

	const float OldScale = Root->GetComponentScale().X;
	const float NewScale = CurrentScale * (1.f + PopValue);
	Root->SetWorldScale3D(FVector(NewScale));

	if (bSimulating)
	{
		//si crece se sube lo que ha crecido el radio, asi no se mete en el suelo y la fisica no la frena de golpe
		const float BaseRadius = Body->CalcBounds(FTransform::Identity).BoxExtent.Z;
		const float Lift = BaseRadius * (NewScale - OldScale);
		if (Lift > 0.f)
		{
			Root->AddWorldOffset(FVector(0.f, 0.f, Lift), false, nullptr, ETeleportType::TeleportPhysics);
		}
		Body->SetPhysicsLinearVelocity(LinearVelocity);
		Body->SetPhysicsAngularVelocityInDegrees(AngularVelocity);
	}
}

void USnowMassComponent::ApplyMass() const
{
	const AActor* Owner = GetOwner();
	UPrimitiveComponent* Body = Owner != nullptr ? Cast<UPrimitiveComponent>(Owner->GetRootComponent()) : nullptr;

	//cuanto mas grande mas pesa, asi empuja mas y los golpes la mueven menos
	//revisar despues si con mucha masa cuesta demasiado subir las rampas
	if (Body != nullptr && Body->IsSimulatingPhysics())
	{
		const FVector LinearVelocity = Body->GetPhysicsLinearVelocity();
		const FVector AngularVelocity = Body->GetPhysicsAngularVelocityInDegrees();
		Body->SetMassOverrideInKg(NAME_None, FMath::Lerp(MassAtMinSnow, MassAtMaxSnow, GetSnowPercent()), true);
		//cambiar la masa no debe cambiar como va la bola, se mantiene la velocidad que llevaba
		Body->SetPhysicsLinearVelocity(LinearVelocity);
		Body->SetPhysicsAngularVelocityInDegrees(AngularVelocity);
	}
}
