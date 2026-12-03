#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PickupBase.generated.h"

class ASnowballPawn;
class UNiagaraSystem;
class USoundBase;
class USphereComponent;
class UStaticMeshComponent;

//clase padre de los coleccionables
//se encarga de flotar, girar, detectar a la bola, dar feedback y destruirse
//los hijos solo implementan applyeffect con lo que hace cada uno
UCLASS(Abstract)
class ROLLINGBALL27_API APickupBase : public AActor
{
	GENERATED_BODY()

public:
	APickupBase();

	virtual void Tick(float DeltaTime) override;
	virtual void OnConstruction(const FTransform& Transform) override;

protected:
	virtual void BeginPlay() override;

	//efecto concreto de cada coleccionable
	virtual void ApplyEffect(ASnowballPawn* Player) {}

	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<USphereComponent> Trigger;

	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<UStaticMeshComponent> Mesh;

	//modelo que se ve, si esta vacio se queda el cubo greybox
	UPROPERTY(EditAnywhere, Category="Pickup")
	TObjectPtr<UStaticMesh> DisplayMesh;

	UPROPERTY(EditAnywhere, Category="Pickup")
	FVector MeshScale = FVector(0.4f);

	UPROPERTY(EditAnywhere, Category="Pickup")
	float BobHeight = 18.f;

	UPROPERTY(EditAnywhere, Category="Pickup")
	float BobSpeed = 2.5f;

	UPROPERTY(EditAnywhere, Category="Pickup")
	float SpinSpeed = 90.f;

	UPROPERTY(EditAnywhere, Category="Pickup|Feedback")
	TObjectPtr<USoundBase> PickupSound;

	UPROPERTY(EditAnywhere, Category="Pickup|Feedback")
	TObjectPtr<UNiagaraSystem> PickupEffect;

	UPROPERTY(EditAnywhere, Category="Greybox")
	bool bUseGreyboxColor = true;

	UPROPERTY(EditAnywhere, Category="Greybox")
	FLinearColor GreyboxColor = FLinearColor(0.7f, 0.9f, 1.f);

private:
	UFUNCTION()
	void HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	float BaseMeshZ = 0.f;
	float RunningTime = 0.f;
	bool bCollected = false;
};
