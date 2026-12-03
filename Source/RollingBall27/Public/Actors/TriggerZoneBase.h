#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TriggerZoneBase.generated.h"

class ASnowballPawn;
class UBoxComponent;
class UNiagaraSystem;
class USoundBase;
class UStaticMeshComponent;

//clase padre de las zonas que reaccionan cuando la bola entra o sale
//los hijos son el fuego, el agua, los checkpoints y la meta
UCLASS(Abstract)
class ROLLINGBALL27_API ATriggerZoneBase : public AActor
{
	GENERATED_BODY()

public:
	ATriggerZoneBase();

	virtual void OnConstruction(const FTransform& Transform) override;

protected:
	virtual void BeginPlay() override;

	virtual void OnPlayerEnter(ASnowballPawn* Player) {}
	virtual void OnPlayerExit(ASnowballPawn* Player) {}

	void ApplyVisualColor(const FLinearColor& Color, bool bTransient);

	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<UBoxComponent> Zone;

	//mesh solo visual para ver la zona en el greybox
	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<UStaticMeshComponent> Visual;

	UPROPERTY(EditAnywhere, Category="Zone")
	FVector ZoneExtent = FVector(200.f, 200.f, 100.f);

	UPROPERTY(EditAnywhere, Category="Zone")
	FVector VisualSize = FVector(200.f, 200.f, 20.f);

	UPROPERTY(EditAnywhere, Category="Zone")
	FVector VisualOffset = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, Category="Zone|Feedback")
	TObjectPtr<USoundBase> EnterSound;

	UPROPERTY(EditAnywhere, Category="Zone|Feedback")
	TObjectPtr<UNiagaraSystem> EnterEffect;

	UPROPERTY(EditAnywhere, Category="Greybox")
	bool bUseGreyboxColor = true;

	UPROPERTY(EditAnywhere, Category="Greybox")
	FLinearColor GreyboxColor = FLinearColor::Gray;

private:
	UFUNCTION()
	void HandleBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void HandleEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
};
