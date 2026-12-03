#pragma once

#include "CoreMinimal.h"
#include "UI/SnowWidgetBase.h"
#include "EndScreenWidget.generated.h"

class UButton;
class UTextBlock;

//texto y botones de las escenas de victoria y derrota, el decorado del nivel hace de fondo
//lee el resultado del gameinstance: titulo, motivo y que nivel se reintenta
UCLASS()
class ROLLINGBALL27_API UEndScreenWidget : public USnowWidgetBase
{
	GENERATED_BODY()

protected:
	virtual bool HasDesignedLayout() const override { return TitleText != nullptr; }
	virtual void BuildDefaultLayout() override;
	virtual void BindEvents() override;
	virtual void NativeConstruct() override;

private:
	UFUNCTION()
	void HandleRetry();

	UFUNCTION()
	void HandleMenu();

	UPROPERTY(EditDefaultsOnly, Category="Levels")
	FName MainMenuLevel = TEXT("L_MainMenu");

	//el titulo sale de la escena en la que se esta, asi la de victoria siempre dice que has ganado
	UPROPERTY(EditDefaultsOnly, Category="Levels")
	FName VictoryLevel = TEXT("L_Victoria");

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UTextBlock> TitleText;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UTextBlock> ReasonText;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UButton> RetryButton;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UButton> MenuButton;
};
