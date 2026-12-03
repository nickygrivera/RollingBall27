#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "IceWall.generated.h"

class ASnowballPawn;
class UBoxComponent;
class UNiagaraSystem;
class USoundBase;
class UStaticMeshComponent;
class UTextRenderComponent;

//muro de hielo que solo se rompe si la bola tiene la nieve minima que pide
//si no la tiene rebota, asi el tamaño sirve como llave para avanzar
UCLASS()
class ROLLINGBALL27_API AIceWall : public AActor
{
	GENERATED_BODY()

public:
	AIceWall();

	virtual void OnConstruction(const FTransform& Transform) override;

protected:
	virtual void BeginPlay() override;

private:
	UFUNCTION()
	void HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	void Break(ASnowballPawn* Player);

	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<UBoxComponent> DetectBox;

	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<UTextRenderComponent> FrontText;

	UPROPERTY(EditAnywhere, Category="Wall")
	float RequiredSnow = 20.f;

	//tamaño del muro en cm, el root queda en el suelo
	UPROPERTY(EditAnywhere, Category="Wall")
	FVector WallSize = FVector(60.f, 1200.f, 300.f);

	UPROPERTY(EditAnywhere, Category="Wall")
	float BounceStrength = 700.f;

	UPROPERTY(EditAnywhere, Category="Wall|Feedback")
	TObjectPtr<USoundBase> BreakSound;

	UPROPERTY(EditAnywhere, Category="Wall|Feedback")
	TObjectPtr<USoundBase> BlockedSound;

	UPROPERTY(EditAnywhere, Category="Wall|Feedback")
	TObjectPtr<UNiagaraSystem> BreakEffect;

	UPROPERTY(EditAnywhere, Category="Greybox")
	bool bUseGreyboxColor = true;

	UPROPERTY(EditAnywhere, Category="Greybox")
	FLinearColor GreyboxColor = FLinearColor(0.55f, 0.85f, 1.f);

	bool bBroken = false;
};
