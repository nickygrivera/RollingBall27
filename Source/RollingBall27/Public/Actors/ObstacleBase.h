#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ObstacleBase.generated.h"

class ASnowballPawn;
class UBoxComponent;
class UNiagaraSystem;
class USoundBase;
class UStaticMeshComponent;

//clase padre de los obstaculos que se mueven y golpean a la bola
//el padre detecta el golpe y da el feedback, los hijos solo deciden como se mueven
//el root es un scenecomponent sin colision para que el movimiento no se pare al chocar con la bola
UCLASS(Abstract)
class ROLLINGBALL27_API AObstacleBase : public AActor
{
	GENERATED_BODY()

public:
	AObstacleBase();

	virtual void OnConstruction(const FTransform& Transform) override;

protected:
	virtual void BeginPlay() override;

	//los hijos pueden cambiar que pasa al golpear, por defecto empuja y quita nieve
	virtual void OnPlayerHit(ASnowballPawn* Player);

	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<UStaticMeshComponent> Mesh;

	//caja un poco mas grande que el mesh que detecta el golpe
	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<UBoxComponent> DamageBox;

	//tamaño del mesh en cm, se usa esto en vez de escalar el actor para que la caja de daño encaje sola
	//modelo que se ve, si esta vacio se queda el cubo greybox
	UPROPERTY(EditAnywhere, Category="Obstacle")
	TObjectPtr<UStaticMesh> DisplayMesh;

	UPROPERTY(EditAnywhere, Category="Obstacle")
	FVector MeshSize = FVector(100.f);

	UPROPERTY(EditAnywhere, Category="Obstacle")
	FVector MeshOffset = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, Category="Obstacle")
	float DamageMargin = 12.f;

	UPROPERTY(EditAnywhere, Category="Obstacle")
	float SnowDamage = 8.f;

	UPROPERTY(EditAnywhere, Category="Obstacle")
	float KnockbackStrength = 900.f;

	UPROPERTY(EditAnywhere, Category="Obstacle|Feedback")
	TObjectPtr<USoundBase> HitSound;

	UPROPERTY(EditAnywhere, Category="Obstacle|Feedback")
	TObjectPtr<UNiagaraSystem> HitEffect;

	//desactivar cuando se ponga el mesh definitivo con sus materiales
	UPROPERTY(EditAnywhere, Category="Greybox")
	bool bUseGreyboxColor = true;

	UPROPERTY(EditAnywhere, Category="Greybox")
	FLinearColor GreyboxColor = FLinearColor(1.f, 0.45f, 0.15f);

private:
	UFUNCTION()
	void HandleDamageOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
