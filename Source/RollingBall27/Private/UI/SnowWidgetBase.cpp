#include "UI/SnowWidgetBase.h"

#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/ButtonSlot.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"

void USnowWidgetBase::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	//si el blueprint ya trae los widgets con los nombres correctos se usan esos, si no se monta el diseño de c++
	if (WidgetTree != nullptr && !HasDesignedLayout())
	{
		BuildDefaultLayout();
	}

	BindEvents();
}

UCanvasPanel* USnowWidgetBase::MakeRootCanvas()
{
	UCanvasPanel* Canvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("RootCanvas"));
	WidgetTree->RootWidget = Canvas;
	return Canvas;
}

UTextBlock* USnowWidgetBase::MakeText(const FText& Text, int32 Size, const FLinearColor& Color, bool bCenter)
{
	UTextBlock* Block = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
	Block->SetText(Text);

	FSlateFontInfo Font = Block->GetFont();
	Font.Size = Size;
	Block->SetFont(Font);

	Block->SetColorAndOpacity(FSlateColor(Color));
	Block->SetShadowOffset(FVector2D(2.f, 2.f));
	Block->SetShadowColorAndOpacity(FLinearColor(0.f, 0.f, 0.f, 0.55f));
	if (bCenter)
	{
		Block->SetJustification(ETextJustify::Center);
	}
	return Block;
}

UButton* USnowWidgetBase::MakeButton(const FText& Label)
{
	UButton* Button = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass());
	Button->SetBackgroundColor(IceColor());

	UTextBlock* LabelText = MakeText(Label, 22, FLinearColor(0.04f, 0.1f, 0.2f));
	LabelText->SetShadowOffset(FVector2D::ZeroVector);

	if (UButtonSlot* ButtonSlot = Cast<UButtonSlot>(Button->AddChild(LabelText)))
	{
		ButtonSlot->SetPadding(FMargin(32.f, 10.f));
		ButtonSlot->SetHorizontalAlignment(HAlign_Center);
	}
	return Button;
}

UBorder* USnowWidgetBase::MakePanel(UWidget* Content, const FLinearColor& Color, const FMargin& InPadding)
{
	UBorder* Panel = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass());
	Panel->SetBrushColor(Color);
	Panel->SetPadding(InPadding);
	Panel->SetContent(Content);
	return Panel;
}

UVerticalBox* USnowWidgetBase::MakeColumn()
{
	return WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
}

void USnowWidgetBase::AddToColumn(UVerticalBox* Column, UWidget* Child, float Spacing, bool bCenter)
{
	if (UVerticalBoxSlot* ColumnSlot = Column->AddChildToVerticalBox(Child))
	{
		ColumnSlot->SetPadding(FMargin(0.f, Spacing));
		ColumnSlot->SetHorizontalAlignment(bCenter ? HAlign_Center : HAlign_Fill);
	}
}

UCanvasPanelSlot* USnowWidgetBase::AddToCanvas(UCanvasPanel* Canvas, UWidget* Child, const FVector2D& Anchor, const FVector2D& Alignment, const FVector2D& Position)
{
	UCanvasPanelSlot* CanvasSlot = Canvas->AddChildToCanvas(Child);
	CanvasSlot->SetAnchors(FAnchors(Anchor.X, Anchor.Y));
	CanvasSlot->SetAlignment(Alignment);
	CanvasSlot->SetPosition(Position);
	CanvasSlot->SetAutoSize(true);
	return CanvasSlot;
}

void USnowWidgetBase::FillCanvas(UCanvasPanel* Canvas, UWidget* Child)
{
	UCanvasPanelSlot* CanvasSlot = Canvas->AddChildToCanvas(Child);
	CanvasSlot->SetAnchors(FAnchors(0.f, 0.f, 1.f, 1.f));
	CanvasSlot->SetOffsets(FMargin(0.f));
}

FText USnowWidgetBase::FormatTime(float Seconds)
{
	const int32 Total = FMath::Max(0, FMath::CeilToInt(Seconds));
	return FText::FromString(FString::Printf(TEXT("%02d:%02d"), Total / 60, Total % 60));
}
