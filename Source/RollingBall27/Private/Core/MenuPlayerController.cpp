#include "Core/MenuPlayerController.h"

#include "Camera/CameraActor.h"
#include "EngineUtils.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "UI/MainMenuWidget.h"

AMenuPlayerController::AMenuPlayerController()
{
	MenuWidgetClass = UMainMenuWidget::StaticClass();
}

void AMenuPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (!IsLocalController())
	{
		return;
	}

	for (TActorIterator<ACameraActor> It(GetWorld()); It; ++It)
	{
		if (It->ActorHasTag(MenuCameraTag))
		{
			SetViewTarget(*It);
			break;
		}
	}

	if (MenuWidgetClass != nullptr)
	{
		MenuWidget = CreateWidget<UUserWidget>(this, MenuWidgetClass);
		MenuWidget->AddToViewport();

		FInputModeUIOnly InputMode;
		InputMode.SetWidgetToFocus(MenuWidget->TakeWidget());
		SetInputMode(InputMode);
	}
	bShowMouseCursor = true;

	if (MenuMusic != nullptr)
	{
		UGameplayStatics::SpawnSound2D(this, MenuMusic);
	}
}
