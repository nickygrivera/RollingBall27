#include "UI/GameHUDWidget.h"

#include "Actors/GoalZone.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/Image.h"
#include "Components/ProgressBar.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Core/SnowballPawn.h"
#include "Core/SnowGameMode.h"
#include "Core/SnowMassComponent.h"
#include "EngineUtils.h"

#define LOCTEXT_NAMESPACE "GameHUD"

void UGameHUDWidget::BuildDefaultLayout()
{
	UCanvasPanel* Canvas = MakeRootCanvas();

	//imagen que ocupa toda la pantalla y se usa para los flashes de golpe, fuego o victoria
	FlashImage = WidgetTree->ConstructWidget<UImage>(UImage::StaticClass(), TEXT("FlashImage"));
	FlashImage->SetColorAndOpacity(FLinearColor::Transparent);
	FillCanvas(Canvas, FlashImage);

	//arriba a la izquierda la nieve, que es a la vez la vida y el tamaño, solo la barra y los puntos
	UVerticalBox* SnowColumn = MakeColumn();
	AddToColumn(SnowColumn, MakeText(LOCTEXT("SnowLabel", "NIEVE"), 18, FLinearColor::White, false), 2.f, false);

	USizeBox* BarSize = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
	BarSize->SetWidthOverride(300.f);
	BarSize->SetHeightOverride(18.f);
	SnowBar = WidgetTree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass(), TEXT("SnowBar"));
	SnowBar->SetFillColorAndOpacity(IceColor());
	BarSize->AddChild(SnowBar);
	AddToColumn(SnowColumn, BarSize, 4.f, false);

	SnowText = MakeText(FText::GetEmpty(), 18, FLinearColor::White, false);
	AddToColumn(SnowColumn, SnowText, 2.f, false);
	AddToCanvas(Canvas, SnowColumn, FVector2D(0.f, 0.f), FVector2D(0.f, 0.f), FVector2D(30.f, 24.f));

	//arriba en el centro solo el tiempo
	TimeText = MakeText(FText::GetEmpty(), 44);
	AddToCanvas(Canvas, TimeText, FVector2D(0.5f, 0.f), FVector2D(0.5f, 0.f), FVector2D(0.f, 18.f));

	CountdownText = MakeText(FText::GetEmpty(), 110);
	AddToCanvas(Canvas, CountdownText, FVector2D(0.5f, 0.4f), FVector2D(0.5f, 0.5f), FVector2D::ZeroVector);

	MessageText = MakeText(FText::GetEmpty(), 34);
	AddToCanvas(Canvas, MessageText, FVector2D(0.5f, 0.64f), FVector2D(0.5f, 0.5f), FVector2D::ZeroVector);

}

void UGameHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();

	//el hud no bloquea el raton ni los clicks
	SetVisibility(ESlateVisibility::HitTestInvisible);

	if (ASnowGameMode* GameMode = GetWorld()->GetAuthGameMode<ASnowGameMode>())
	{
		GameMode->OnTimeChanged.AddDynamic(this, &UGameHUDWidget::HandleTimeChanged);
		GameMode->OnCountdownTick.AddDynamic(this, &UGameHUDWidget::HandleCountdown);
		GameMode->OnMessage.AddDynamic(this, &UGameHUDWidget::HandleMessage);
		GameMode->OnStateChanged.AddDynamic(this, &UGameHUDWidget::HandleStateChanged);
		HandleTimeChanged(GameMode->GetRemainingTime());
	}

	//la nieve que pide la meta se lee del propio actor de la meta para no tener el numero repetido
	for (TActorIterator<AGoalZone> It(GetWorld()); It; ++It)
	{
		GoalSnow = It->GetRequiredSnow();
		break;
	}

	if (GoalText != nullptr && GoalSnow > 0.f)
	{
		GoalText->SetText(FText::Format(LOCTEXT("Goal", "La plaza pide {0} de nieve"), FText::AsNumber(FMath::RoundToInt(GoalSnow))));
	}
}

void UGameHUDWidget::NativeDestruct()
{
	if (ASnowGameMode* GameMode = GetWorld() != nullptr ? GetWorld()->GetAuthGameMode<ASnowGameMode>() : nullptr)
	{
		GameMode->OnTimeChanged.RemoveAll(this);
		GameMode->OnCountdownTick.RemoveAll(this);
		GameMode->OnMessage.RemoveAll(this);
		GameMode->OnStateChanged.RemoveAll(this);
	}
	BindToPawn(nullptr);

	Super::NativeDestruct();
}

void UGameHUDWidget::BindToPawn(ASnowballPawn* Pawn)
{
	if (BoundSnowMass != nullptr)
	{
		BoundSnowMass->OnSnowChanged.RemoveAll(this);
		BoundSnowMass = nullptr;
	}

	if (Pawn == nullptr)
	{
		return;
	}

	BoundSnowMass = Pawn->GetSnowMass();
	BoundSnowMass->OnSnowChanged.AddDynamic(this, &UGameHUDWidget::HandleSnowChanged);
	//al enlazar todavia no ha empezado la partida, se usa la nieve inicial de la bola
	RefreshSnow(BoundSnowMass->GetSnow(), BoundSnowMass->GetMaxSnow());
}

void UGameHUDWidget::PlayFlash(const FLinearColor& Color, float Intensity)
{
	FlashColor = Color;
	FlashAlpha = FMath::Max(FlashAlpha, Intensity);
}

void UGameHUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	//todos los efectos del hud se desvanecen poco a poco
	if (FlashImage != nullptr)
	{
		FlashAlpha = FMath::FInterpTo(FlashAlpha, 0.f, InDeltaTime, 4.f);
		FLinearColor Color = FlashColor;
		Color.A = FlashAlpha;
		FlashImage->SetColorAndOpacity(Color);
	}

	if (MessageText != nullptr)
	{
		MessageTimer = FMath::Max(0.f, MessageTimer - InDeltaTime);
		MessageText->SetRenderOpacity(FMath::Clamp(MessageTimer / 0.5f, 0.f, 1.f));
	}

	if (CountdownText != nullptr && CountdownTimer > 0.f)
	{
		CountdownTimer = FMath::Max(0.f, CountdownTimer - InDeltaTime);
		CountdownText->SetRenderOpacity(FMath::Clamp(CountdownTimer / 0.4f, 0.f, 1.f));
	}

	//al ganar nieve la barra crece un poco y vuelve
	if (SnowBar != nullptr)
	{
		SnowPulse = FMath::FInterpTo(SnowPulse, 0.f, InDeltaTime, 6.f);
		SnowBar->SetRenderScale(FVector2D(1.f + SnowPulse * 0.08f, 1.f + SnowPulse * 0.3f));
	}
}

void UGameHUDWidget::HandleSnowChanged(float NewSnow, float Delta)
{
	if (Delta > 0.f)
	{
		SnowPulse = 1.f;
	}

	if (BoundSnowMass != nullptr)
	{
		RefreshSnow(NewSnow, BoundSnowMass->GetMaxSnow());
	}
}

void UGameHUDWidget::RefreshSnow(float Snow, float MaxSnow)
{
	const bool bEnoughForGoal = GoalSnow > 0.f && Snow >= GoalSnow;

	if (SnowBar != nullptr)
	{
		SnowBar->SetPercent(MaxSnow > 0.f ? Snow / MaxSnow : 0.f);
		//la barra se pone verde cuando ya hay nieve suficiente para ganar
		SnowBar->SetFillColorAndOpacity(bEnoughForGoal ? FLinearColor(0.4f, 1.f, 0.55f) : IceColor());
	}

	if (SnowText != nullptr)
	{
		SnowText->SetText(FText::Format(LOCTEXT("Snow", "{0} / {1}"), FText::AsNumber(FMath::RoundToInt(Snow)), FText::AsNumber(FMath::RoundToInt(MaxSnow))));
	}
}

void UGameHUDWidget::HandleTimeChanged(float RemainingTime)
{
	if (TimeText != nullptr)
	{
		TimeText->SetText(FormatTime(RemainingTime));
		//en los ultimos 30 segundos el tiempo se pone naranja para avisar
		TimeText->SetColorAndOpacity(FSlateColor(RemainingTime <= 30.f ? FLinearColor(1.f, 0.55f, 0.2f) : FLinearColor::White));
	}
}

void UGameHUDWidget::HandleCountdown(int32 SecondsLeft)
{
	if (CountdownText == nullptr)
	{
		return;
	}

	CountdownText->SetText(SecondsLeft > 0 ? FText::AsNumber(SecondsLeft) : LOCTEXT("Go", "¡Rueda!"));
	CountdownText->SetRenderOpacity(1.f);
	CountdownTimer = SecondsLeft > 0 ? 1.f : 0.9f;
}

void UGameHUDWidget::HandleMessage(const FText& Message, FLinearColor Color)
{
	if (MessageText != nullptr)
	{
		MessageText->SetText(Message);
		MessageText->SetColorAndOpacity(FSlateColor(Color));
		MessageTimer = 2.f;
	}
}

void UGameHUDWidget::HandleStateChanged(ESnowGameState NewState)
{
	//al terminar se ocultan los mensajes para dejar sitio a la pantalla final
	if (NewState == ESnowGameState::Won || NewState == ESnowGameState::Lost)
	{
		MessageTimer = 0.f;
		CountdownTimer = 0.f;
	}
}

#undef LOCTEXT_NAMESPACE
