#pragma once

#include "CoreMinimal.h"
#include "Actors/TriggerZoneBase.h"
#include "HeatZone.generated.h"

class UAudioComponent;
class UNiagaraComponent;

//hoguera o chimenea, mientras la bola esta dentro se va derritiendo
UCLASS()
class ROLLINGBALL27_API AHeatZone : public ATriggerZoneBase
{
	GENERATED_BODY()

public:
	AHeatZone();

	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;
	virtual void OnPlayerEnter(ASnowballPawn* Player) override;
	virtual void OnPlayerExit(ASnowballPawn* Player) override;

private:
	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<UAudioComponent> SizzleAudio;

	UPROPERTY(VisibleAnywhere, Category="Components")
	TObjectPtr<UNiagaraComponent> FireEffect;

	//nieve que se pierde por segundo dentro del fuego
	//probar con otros valores, con 12 igual es demasiado castigo
	UPROPERTY(EditAnywhere, Category="Heat")
	float MeltPerSecond = 10.f;

	UPROPERTY(EditAnywhere, Category="Heat|Feedback")
	TObjectPtr<USoundBase> SizzleSound;

	UPROPERTY(EditAnywhere, Category="Heat|Feedback")
	TObjectPtr<UNiagaraSystem> FireSystem;

	TWeakObjectPtr<ASnowballPawn> PlayerInside;
	float FlashTimer = 0.f;
};
