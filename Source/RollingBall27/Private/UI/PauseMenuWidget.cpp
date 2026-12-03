#include "UI/PauseMenuWidget.h"

#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Core/SnowPlayerController.h"

#define LOCTEXT_NAMESPACE "PauseMenu"

void UPauseMenuWidget::BuildDefaultLayout()
{
	UCanvasPanel* Canvas = MakeRootCanvas();

	UBorder* Dim = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass());
	Dim->SetBrushColor(FLinearColor(0.f, 0.02f, 0.06f, 0.5f));
	FillCanvas(Canvas, Dim);

	UVerticalBox* Column = MakeColumn();
	AddToColumn(Column, MakeText(LOCTEXT("Title", "Pausa"), 52), 10.f);
	ContinueButton = MakeButton(LOCTEXT("Continue", "Continuar"));
	AddToColumn(Column, ContinueButton, 8.f);
	RestartButton = MakeButton(LOCTEXT("Restart", "Reiniciar"));
	AddToColumn(Column, RestartButton, 8.f);
	MenuButton = MakeButton(LOCTEXT("Menu", "Menú principal"));
	AddToColumn(Column, MenuButton, 8.f);

	AddToCanvas(Canvas, MakePanel(Column, PanelColor(), FMargin(60.f, 30.f)), FVector2D(0.5f, 0.5f), FVector2D(0.5f, 0.5f), FVector2D::ZeroVector);
}

void UPauseMenuWidget::BindEvents()
{
	if (ContinueButton != nullptr)
	{
		ContinueButton->OnClicked.AddDynamic(this, &UPauseMenuWidget::HandleContinue);
	}
	if (RestartButton != nullptr)
	{
		RestartButton->OnClicked.AddDynamic(this, &UPauseMenuWidget::HandleRestart);
	}
	if (MenuButton != nullptr)
	{
		MenuButton->OnClicked.AddDynamic(this, &UPauseMenuWidget::HandleMenu);
	}
}

void UPauseMenuWidget::HandleContinue()
{
	if (ASnowPlayerController* SnowController = GetOwningPlayer<ASnowPlayerController>())
	{
		SnowController->TogglePause();
	}
}

void UPauseMenuWidget::HandleRestart()
{
	if (ASnowPlayerController* SnowController = GetOwningPlayer<ASnowPlayerController>())
	{
		SnowController->RestartGame();
	}
}

void UPauseMenuWidget::HandleMenu()
{
	if (ASnowPlayerController* SnowController = GetOwningPlayer<ASnowPlayerController>())
	{
		SnowController->GoToMainMenu();
	}
}

#undef LOCTEXT_NAMESPACE
