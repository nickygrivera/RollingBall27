#include "Core/SnowPlayerController.h"

#include "Components/AudioComponent.h"
#include "Core/SnowballPawn.h"
#include "Core/SnowGameMode.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "UI/GameHUDWidget.h"
#include "UI/PauseMenuWidget.h"

ASnowPlayerController::ASnowPlayerController()
{
	//si no se asignan widgets en el blueprint se usan los de c++ que montan su propio diseño
	HUDWidgetClass = UGameHUDWidget::StaticClass();
	PauseMenuWidgetClass = UPauseMenuWidget::StaticClass();
}

void ASnowPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (!IsLocalController())
	{
		return;
	}

	//el subsistema de enhanced input pertenece al jugador local
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		if (MappingContext != nullptr)
		{
			Subsystem->AddMappingContext(MappingContext, 0);
		}
	}

	if (HUDWidgetClass != nullptr)
	{
		HUDWidget = CreateWidget<UGameHUDWidget>(this, HUDWidgetClass);
		HUDWidget->AddToViewport(0);
		HUDWidget->BindToPawn(Cast<ASnowballPawn>(GetPawn()));
	}

	if (ASnowGameMode* GameMode = GetWorld()->GetAuthGameMode<ASnowGameMode>())
	{
		GameMode->OnStateChanged.AddDynamic(this, &ASnowPlayerController::HandleStateChanged);
	}

	if (GameplayMusic != nullptr)
	{
		MusicComponent = UGameplayStatics::SpawnSound2D(this, GameplayMusic);
	}

	SetUIMode(false, nullptr);
}

void ASnowPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	//por si el pawn se posee despues de crear el hud
	if (HUDWidget != nullptr)
	{
		HUDWidget->BindToPawn(Cast<ASnowballPawn>(InPawn));
	}
}

void ASnowPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	//la pausa se hace con una tecla directa porque tiene que funcionar tambien con el juego pausado
	if (InputComponent != nullptr)
	{
		InputComponent->BindKey(EKeys::Escape, IE_Pressed, this, &ASnowPlayerController::TogglePause).bExecuteWhenPaused = true;
		InputComponent->BindKey(EKeys::P, IE_Pressed, this, &ASnowPlayerController::TogglePause).bExecuteWhenPaused = true;
	}
}

void ASnowPlayerController::PlayScreenFlash(const FLinearColor& Color, float Intensity) const
{
	if (HUDWidget != nullptr)
	{
		HUDWidget->PlayFlash(Color, Intensity);
	}
}

void ASnowPlayerController::TogglePause()
{
	const ASnowGameMode* GameMode = GetWorld()->GetAuthGameMode<ASnowGameMode>();
	//no se puede pausar cuando la partida ya ha terminado
	if (GameMode == nullptr || GameMode->GetSnowState() == ESnowGameState::Won || GameMode->GetSnowState() == ESnowGameState::Lost)
	{
		return;
	}

	if (IsPaused())
	{
		if (PauseWidget != nullptr)
		{
			PauseWidget->RemoveFromParent();
		}
		SetPause(false);
		SetUIMode(false, nullptr);
		return;
	}

	if (PauseWidget == nullptr && PauseMenuWidgetClass != nullptr)
	{
		PauseWidget = CreateWidget<UPauseMenuWidget>(this, PauseMenuWidgetClass);
	}

	if (PauseWidget != nullptr)
	{
		PauseWidget->AddToViewport(10);
		SetPause(true);
		SetUIMode(true, PauseWidget);
	}
}

void ASnowPlayerController::RestartGame()
{
	if (ASnowGameMode* GameMode = GetWorld()->GetAuthGameMode<ASnowGameMode>())
	{
		GameMode->RestartLevel();
	}
}

void ASnowPlayerController::GoToMainMenu()
{
	if (ASnowGameMode* GameMode = GetWorld()->GetAuthGameMode<ASnowGameMode>())
	{
		GameMode->GoToMainMenu();
	}
}

void ASnowPlayerController::HandleStateChanged(ESnowGameState NewState)
{
	if (NewState != ESnowGameState::Won && NewState != ESnowGameState::Lost)
	{
		return;
	}

	//consecuencia del game loop: camara lenta, sonido y despues la escena de victoria o derrota
	UGameplayStatics::SetGlobalTimeDilation(this, EndSlowMotion);
	UGameplayStatics::PlaySound2D(this, NewState == ESnowGameState::Won ? WinSound : LoseSound);
	PlayScreenFlash(NewState == ESnowGameState::Won ? FLinearColor::White : FLinearColor(1.f, 0.4f, 0.2f), 0.6f);

	//el timer va con el tiempo del juego, por eso se multiplica por la camara lenta para que dure lo mismo en tiempo real
	GetWorldTimerManager().SetTimer(EndScreenHandle, this, &ASnowPlayerController::OpenEndLevel, EndScreenRealDelay * EndSlowMotion, false);
}

void ASnowPlayerController::OpenEndLevel()
{
	UGameplayStatics::SetGlobalTimeDilation(this, 1.f);

	if (ASnowGameMode* GameMode = GetWorld()->GetAuthGameMode<ASnowGameMode>())
	{
		GameMode->OpenEndLevel();
	}
}

void ASnowPlayerController::SetUIMode(bool bUIMode, UUserWidget* WidgetToFocus)
{
	if (bUIMode)
	{
		FInputModeGameAndUI InputMode;
		if (WidgetToFocus != nullptr)
		{
			InputMode.SetWidgetToFocus(WidgetToFocus->TakeWidget());
		}
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		InputMode.SetHideCursorDuringCapture(false);
		SetInputMode(InputMode);
		bShowMouseCursor = true;
	}
	else
	{
		SetInputMode(FInputModeGameOnly());
		bShowMouseCursor = false;
	}
}
