#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SnowWidgetBase.generated.h"

class UBorder;
class UButton;
class UCanvasPanel;
class UCanvasPanelSlot;
class UTextBlock;
class UVerticalBox;

//clase base de todos los widgets del juego
//si el widget blueprint hijo no tiene diseño propio, cada widget monta uno por defecto desde c++
//asi el juego funciona desde el principio y luego se puede rediseñar en el editor usando los mismos nombres
UCLASS(Abstract)
class ROLLINGBALL27_API USnowWidgetBase : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeOnInitialized() override;

	//cada hijo dice si ya tiene sus widgets enlazados desde el diseñador
	virtual bool HasDesignedLayout() const { return false; }

	//cada hijo monta aqui su diseño por defecto
	virtual void BuildDefaultLayout() {}

	//cada hijo enlaza aqui los botones, se llama despues de montar el diseño
	virtual void BindEvents() {}

	UCanvasPanel* MakeRootCanvas();
	UTextBlock* MakeText(const FText& Text, int32 Size, const FLinearColor& Color = FLinearColor::White, bool bCenter = true);
	UButton* MakeButton(const FText& Label);
	UBorder* MakePanel(UWidget* Content, const FLinearColor& Color, const FMargin& InPadding);
	UVerticalBox* MakeColumn();
	void AddToColumn(UVerticalBox* Column, UWidget* Child, float Spacing, bool bCenter = true);
	UCanvasPanelSlot* AddToCanvas(UCanvasPanel* Canvas, UWidget* Child, const FVector2D& Anchor, const FVector2D& Alignment, const FVector2D& Position);
	void FillCanvas(UCanvasPanel* Canvas, UWidget* Child);

	static FText FormatTime(float Seconds);
	static FLinearColor PanelColor() { return FLinearColor(0.02f, 0.05f, 0.12f, 0.72f); }
	static FLinearColor IceColor() { return FLinearColor(0.75f, 0.9f, 1.f); }
};
