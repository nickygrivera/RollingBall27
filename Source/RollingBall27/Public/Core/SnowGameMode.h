#pragma once

#include "CoreMinimal.h"
#include "Core/SnowTypes.h"
#include "GameFramework/GameModeBase.h"
#include "SnowGameMode.generated.h"

class ADirectionalLight;
class ASnowballPawn;
class ASnowPickup;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSnowGameStateChanged, ESnowGameState, NewState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSnowTimeChanged, float, RemainingTime);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSnowCountdownTick, int32, SecondsLeft);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSnowGameMessage, const FText&, Message, FLinearColor, Color);

//gamemode de la partida, es el que controla el game loop completo
//cuenta atras, partida, victoria o derrota, checkpoints y tiempo que coincide con el sol que va subiendo
//no conoce la interfaz, solo avisa con delegates y el hud y el controller se suscriben
UCLASS()
class ROLLINGBALL27_API ASnowGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ASnowGameMode();

	virtual void StartPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION(BlueprintCallable, Category="Snow|Game")
	void EndGame(bool bWon, const FText& Reason);

	UFUNCTION(BlueprintCallable, Category="Snow|Game")
	void RespawnPlayer();

	UFUNCTION(BlueprintCallable, Category="Snow|Game")
	void SetCheckpoint(const FTransform& NewCheckpoint);

	UFUNCTION(BlueprintCallable, Category="Snow|Game")
	void AddTime(float Seconds);

	UFUNCTION(BlueprintCallable, Category="Snow|Game")
	void RegisterFlakeCollected();

	//si la bola llega a un muro o a la meta sin nieve suficiente y en ese tramo ya no quedan copos,
	//aparecen copos nuevos detras de ella para que siempre se pueda pasar
	UFUNCTION(BlueprintCallable, Category="Snow|Game")
	void HelpPlayerReach(const FVector& GateLocation, float MissingSnow);

	UFUNCTION(BlueprintCallable, Category="Snow|Game")
	void ShowMessage(const FText& Message, FLinearColor Color = FLinearColor::White);

	UFUNCTION(BlueprintCallable, Category="Snow|Game")
	void RestartLevel();

	UFUNCTION(BlueprintCallable, Category="Snow|Game")
	void GoToMainMenu();

	//abre la escena de victoria o de derrota segun como haya acabado la partida
	UFUNCTION(BlueprintCallable, Category="Snow|Game")
	void OpenEndLevel();

	UFUNCTION(BlueprintPure, Category="Snow|Game")
	ESnowGameState GetSnowState() const { return State; }

	UFUNCTION(BlueprintPure, Category="Snow|Game")
	bool IsPlaying() const { return State == ESnowGameState::Playing; }

	UFUNCTION(BlueprintPure, Category="Snow|Game")
	float GetRemainingTime() const { return RemainingTime; }

	UFUNCTION(BlueprintPure, Category="Snow|Game")
	const FSnowRunStats& GetStats() const { return Stats; }

	UPROPERTY(BlueprintAssignable, Category="Snow|Game")
	FOnSnowGameStateChanged OnStateChanged;

	UPROPERTY(BlueprintAssignable, Category="Snow|Game")
	FOnSnowTimeChanged OnTimeChanged;

	UPROPERTY(BlueprintAssignable, Category="Snow|Game")
	FOnSnowCountdownTick OnCountdownTick;

	UPROPERTY(BlueprintAssignable, Category="Snow|Game")
	FOnSnowGameMessage OnMessage;

private:
	void SetSnowState(ESnowGameState NewState);
	void StartCountdown();
	void TickCountdown();
	void SaveInitialCheckpoint();
	void FindSun();
	void UpdateSun();
	ASnowballPawn* GetSnowPawn() const;

	//tiempo total de la partida en segundos
	//probar con otros valores cuando el nivel este terminado
	UPROPERTY(EditDefaultsOnly, Category="Snow|Rules")
	float TimeLimit = 180.f;

	UPROPERTY(EditDefaultsOnly, Category="Snow|Rules")
	int32 CountdownSeconds = 3;

	//nieve que se pierde al caer al agua o al vacio
	UPROPERTY(EditDefaultsOnly, Category="Snow|Rules")
	float FallSnowPenalty = 8.f;

	//copo que aparece cuando faltan copos para pasar, en el blueprint se pone bp_copo
	UPROPERTY(EditDefaultsOnly, Category="Snow|Help")
	TSubclassOf<ASnowPickup> HelpPickupClass;

	//distancia hacia atras desde el muro o la meta que cuenta como el mismo tramo
	UPROPERTY(EditDefaultsOnly, Category="Snow|Help")
	float HelpSectorLength = 3000.f;

	//nieve de mas que se da porque la bola se sigue derritiendo mientras va a por los copos
	UPROPERTY(EditDefaultsOnly, Category="Snow|Help")
	float HelpSnowMargin = 10.f;

	UPROPERTY(EditDefaultsOnly, Category="Snow|Levels")
	FName MainMenuLevel = TEXT("L_MainMenu");

	//la victoria y la derrota son escenas propias, no una interfaz encima del juego
	UPROPERTY(EditDefaultsOnly, Category="Snow|Levels")
	FName WinLevel = TEXT("L_Victoria");

	UPROPERTY(EditDefaultsOnly, Category="Snow|Levels")
	FName LoseLevel = TEXT("L_Derrota");

	//el sol se busca por esta etiqueta, si no hay ninguna se usa la primera directional light
	UPROPERTY(EditDefaultsOnly, Category="Snow|Sun")
	FName SunTag = TEXT("Sun");

	//el sol empieza bajo (amanecer) y sube hasta estar alto cuando se acaba el tiempo
	UPROPERTY(EditDefaultsOnly, Category="Snow|Sun")
	float SunStartPitch = -18.f;

	UPROPERTY(EditDefaultsOnly, Category="Snow|Sun")
	float SunEndPitch = -60.f;

	UPROPERTY(EditDefaultsOnly, Category="Snow|Sun")
	float SunYaw = -40.f;

	UPROPERTY(EditDefaultsOnly, Category="Snow|Sun")
	float SunStartIntensity = 4.f;

	UPROPERTY(EditDefaultsOnly, Category="Snow|Sun")
	float SunEndIntensity = 10.f;

	UPROPERTY(Transient)
	TObjectPtr<ADirectionalLight> Sun;

	ESnowGameState State = ESnowGameState::Countdown;
	FSnowRunStats Stats;
	FTransform CheckpointTransform;
	FTimerHandle CountdownHandle;
	float RemainingTime = 0.f;
	int32 CountdownLeft = 0;
};
