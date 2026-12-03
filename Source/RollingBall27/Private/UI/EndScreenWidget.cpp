#include "UI/EndScreenWidget.h"

#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Core/SnowGameInstance.h"
#include "Kismet/GameplayStatics.h"

#define LOCTEXT_NAMESPACE "EndScreen"

void UEndScreenWidget::BuildDefaultLayout()
{
	UCanvasPanel* Canvas = MakeRootCanvas();

	//solo titulo, motivo y dos botones, sin paneles
	UVerticalBox* Column = MakeColumn();
	TitleText = MakeText(FText::GetEmpty(), 64);
	AddToColumn(Column, TitleText, 4.f);
	ReasonText = MakeText(FText::GetEmpty(), 28);
	AddToColumn(Column, ReasonText, 4.f);

	RetryButton = MakeButton(LOCTEXT("Retry", "Reintentar"));
	AddToColumn(Column, RetryButton, 10.f);
	MenuButton = MakeButton(LOCTEXT("Menu", "Menú"));
	AddToColumn(Column, MenuButton, 6.f);

	AddToCanvas(Canvas, Column, FVector2D(0.5f, 0.5f), FVector2D(0.5f, 0.5f), FVector2D::ZeroVector);
}

void UEndScreenWidget::BindEvents()
{
	if (RetryButton != nullptr)
	{
		RetryButton->OnClicked.AddDynamic(this, &UEndScreenWidget::HandleRetry);
	}
	if (MenuButton != nullptr)
	{
		MenuButton->OnClicked.AddDynamic(this, &UEndScreenWidget::HandleMenu);
	}
}

void UEndScreenWidget::NativeConstruct()
{
	Super::NativeConstruct();

	const bool bWon = FName(UGameplayStatics::GetCurrentLevelName(this)) == VictoryLevel;
	if (TitleText != nullptr)
	{
		TitleText->SetText(bWon ? LOCTEXT("Won", "¡Has ganado!") : LOCTEXT("Lost", "Has perdido"));
	}

	//el motivo lo guarda el gameinstance al acabar la partida, si se abre la escena suelta se pone uno por defecto
	FText Reason = bWon ? LOCTEXT("WonReason", "Ya eres el muñeco de nieve del pueblo") : LOCTEXT("LostReason", "Te has derretido");
	if (const USnowGameInstance* GameInstance = GetGameInstance<USnowGameInstance>())
	{
		if (!GameInstance->GetLastStats().EndReason.IsEmpty())
		{
			Reason = GameInstance->GetLastStats().EndReason;
		}
	}
	if (ReasonText != nullptr)
	{
		ReasonText->SetText(Reason);
	}
}

void UEndScreenWidget::HandleRetry()
{
	//se vuelve a abrir el nivel en el que se estaba jugando
	if (const USnowGameInstance* GameInstance = GetGameInstance<USnowGameInstance>())
	{
		UGameplayStatics::OpenLevel(this, GameInstance->GetLastGameLevel());
	}
}

void UEndScreenWidget::HandleMenu()
{
	UGameplayStatics::OpenLevel(this, MainMenuLevel);
}

#undef LOCTEXT_NAMESPACE
