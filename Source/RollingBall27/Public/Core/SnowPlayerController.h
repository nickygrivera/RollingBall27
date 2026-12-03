#pragma once

#include "CoreMinimal.h"
#include "Core/SnowTypes.h"
#include "GameFramework/PlayerController.h"
#include "SnowPlayerController.generated.h"

class UAudioComponent;
class UGameHUDWidget;
class UInputMappingContext;
class UPauseMenuWidget;
class USoundBase;

//controller de la partida, igual que el del año pasado añade el mapping context
//ademas crea el hud, el menu de pausa y la pantalla final, y cambia entre input de juego y de interfaz
UCLASS()
class ROLLINGBALL27_API ASnowPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ASnowPlayerController();

	void PlayScreenFlash(const FLinearColor& Color, float Intensity) const;

	UFUNCTION(BlueprintCallable, Category="Snow|UI")
	void TogglePause();

	UFUNCTION(BlueprintCallable, Category="Snow|UI")
	void RestartGame();

	UFUNCTION(BlueprintCallable, Category="Snow|UI")
	void GoToMainMenu();

protected:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;
	virtual void SetupInputComponent() override;

private:
	UFUNCTION()
	void HandleStateChanged(ESnowGameState NewState);

	void OpenEndLevel();
	void SetUIMode(bool bUIMode, UUserWidget* WidgetToFocus);

	//asignar imc_controls en bp_snowplayercontroller
	UPROPERTY(EditDefaultsOnly, Category="Input")
	TObjectPtr<UInputMappingContext> MappingContext;

	UPROPERTY(EditDefaultsOnly, Category="UI")
	TSubclassOf<UGameHUDWidget> HUDWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category="UI")
	TSubclassOf<UPauseMenuWidget> PauseMenuWidgetClass;

	//al terminar la partida el juego va a camara lenta un momento antes de ir a la escena final
	UPROPERTY(EditDefaultsOnly, Category="Feedback")
	float EndSlowMotion = 0.3f;

	UPROPERTY(EditDefaultsOnly, Category="Feedback")
	float EndScreenRealDelay = 1.2f;

	UPROPERTY(EditDefaultsOnly, Category="Feedback")
	TObjectPtr<USoundBase> GameplayMusic;

	UPROPERTY(EditDefaultsOnly, Category="Feedback")
	TObjectPtr<USoundBase> WinSound;

	UPROPERTY(EditDefaultsOnly, Category="Feedback")
	TObjectPtr<USoundBase> LoseSound;

	UPROPERTY(Transient)
	TObjectPtr<UGameHUDWidget> HUDWidget;

	UPROPERTY(Transient)
	TObjectPtr<UPauseMenuWidget> PauseWidget;

	UPROPERTY(Transient)
	TObjectPtr<UAudioComponent> MusicComponent;

	FTimerHandle EndScreenHandle;
};
