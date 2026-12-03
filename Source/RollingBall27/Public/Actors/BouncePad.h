#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BouncePad.generated.h"

class UBoxComponent;
class UNiagaraSystem;
class UPhysicalMaterial;
class USoundBase;
class UStaticMeshComponent;

//trampolin de nieve compacta, lanza la bola hacia arriba para superar muros altos
UCLASS()
class ROLLINGBALL27_API ABouncePad : public AActor
{
	GENERATED_BODY()

public:
	ABouncePad();

	virtual void Tick(float DeltaTime) override;
	virtual void OnConstruction(const FTransform& Transform) override;

protected:
	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<UBoxComponent> Trigger;

	UPROPERTY(EditAnywhere, Category="Bounce")
	FVector PadSize = FVector(220.f, 220.f, 30.f);

	UPROPERTY(EditAnywhere, Category="Bounce")
	float LaunchVelocity = 1400.f;

	//se asigna pm_bouncer del año pasado en el blueprint
	UPROPERTY(EditAnywhere, Category="Bounce")
	TObjectPtr<UPhysicalMaterial> PadPhysicalMaterial;

	UPROPERTY(EditAnywhere, Category="Bounce|Feedback")
	TObjectPtr<USoundBase> BounceSound;

	UPROPERTY(EditAnywhere, Category="Bounce|Feedback")
	TObjectPtr<UNiagaraSystem> BounceEffect;

	UPROPERTY(EditAnywhere, Category="Greybox")
	bool bUseGreyboxColor = true;

	UPROPERTY(EditAnywhere, Category="Greybox")
	FLinearColor GreyboxColor = FLinearColor(0.65f, 0.5f, 1.f);

	float SquashTime = 0.f;
};
