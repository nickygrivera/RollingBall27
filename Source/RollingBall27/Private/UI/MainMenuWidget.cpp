#include "UI/MainMenuWidget.h"

#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Misc/PackageName.h"

#define LOCTEXT_NAMESPACE "MainMenu"

UMainMenuWidget::UMainMenuWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	GameLevels.Add(TEXT("L_Mountain_Cabin"));
	GameLevels.Add(TEXT("L_Mountain_Cozy"));
	GameLevels.Add(TEXT("L_Mountain"));
}

void UMainMenuWidget::BuildDefaultLayout()
{
	UCanvasPanel* Canvas = MakeRootCanvas();

	UVerticalBox* Column = MakeColumn();
	AddToColumn(Column, MakeText(LOCTEXT("Title", "ROLLING BALL"), 84), 10.f);
	PlayButton = MakeButton(LOCTEXT("Play", "Jugar"));
	AddToColumn(Column, PlayButton, 8.f);
	QuitButton = MakeButton(LOCTEXT("Quit", "Salir"));
	AddToColumn(Column, QuitButton, 8.f);

	AddToCanvas(Canvas, Column, FVector2D(0.5f, 0.5f), FVector2D(0.5f, 0.5f), FVector2D::ZeroVector);
}

void UMainMenuWidget::BindEvents()
{
	if (PlayButton != nullptr)
	{
		PlayButton->OnClicked.AddDynamic(this, &UMainMenuWidget::HandlePlay);
	}
	if (QuitButton != nullptr)
	{
		QuitButton->OnClicked.AddDynamic(this, &UMainMenuWidget::HandleQuit);
	}
}

void UMainMenuWidget::HandlePlay()
{
	for (const FName& Level : GameLevels)
	{
		if (DoesLevelExist(Level))
		{
			UGameplayStatics::OpenLevel(this, Level);
			return;
		}
	}
}

void UMainMenuWidget::HandleQuit()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}

bool UMainMenuWidget::DoesLevelExist(FName Level)
{
	return FPackageName::DoesPackageExist(TEXT("/Game/Maps/") + Level.ToString());
}

#undef LOCTEXT_NAMESPACE
