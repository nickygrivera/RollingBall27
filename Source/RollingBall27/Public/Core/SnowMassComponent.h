#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SnowMassComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSnowChanged, float, NewSnow, float, Delta);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSnowMelted);

//componente que guarda la nieve de la bola, la nieve funciona como vida y como tamaño a la vez
//cuando cambia avisa con un delegate y el hud se entera sin tener que preguntar cada frame
UCLASS(ClassGroup=(Snow), meta=(BlueprintSpawnableComponent))
class ROLLINGBALL27_API USnowMassComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USnowMassComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category="Snow")
	void AddSnow(float Amount);

	UFUNCTION(BlueprintCallable, Category="Snow")
	void RemoveSnow(float Amount);

	UFUNCTION(BlueprintPure, Category="Snow")
	float GetSnow() const { return Snow; }

	UFUNCTION(BlueprintPure, Category="Snow")
	float GetMaxSnow() const { return MaxSnow; }

	UFUNCTION(BlueprintPure, Category="Snow")
	float GetSnowPercent() const;

	UFUNCTION(BlueprintPure, Category="Snow")
	float GetCurrentScale() const { return CurrentScale; }

	UPROPERTY(BlueprintAssignable, Category="Snow")
	FOnSnowChanged OnSnowChanged;

	UPROPERTY(BlueprintAssignable, Category="Snow")
	FOnSnowMelted OnMelted;

protected:
	virtual void OnRegister() override;
	virtual void BeginPlay() override;

private:
	void SetSnow(float NewSnow);
	float GetTargetScale() const;
	void ApplyScale() const;
	void ApplyMass() const;

	UPROPERTY(EditAnywhere, Category="Snow")
	float StartSnow = 10.f;

	UPROPERTY(EditAnywhere, Category="Snow")
	float MaxSnow = 100.f;

	//escala de la bola con 0 de nieve y con la nieve maxima
	UPROPERTY(EditAnywhere, Category="Snow|Scale")
	float MinScale = 0.6f;

	UPROPERTY(EditAnywhere, Category="Snow|Scale")
	float MaxScale = 2.2f;

	UPROPERTY(EditAnywhere, Category="Snow|Scale")
	float ScaleInterpSpeed = 5.f;

	//rebote extra de escala al recoger nieve para que se note el pop
	UPROPERTY(EditAnywhere, Category="Snow|Scale")
	float PopAmount = 0.08f;

	UPROPERTY(EditAnywhere, Category="Snow|Scale")
	float PopRecoverSpeed = 8.f;

	UPROPERTY(EditAnywhere, Category="Snow|Mass")
	float MassAtMinSnow = 60.f;

	UPROPERTY(EditAnywhere, Category="Snow|Mass")
	float MassAtMaxSnow = 400.f;

	float Snow = 0.f;
	float CurrentScale = 1.f;
	float PopValue = 0.f;
	bool bMelted = false;
};
