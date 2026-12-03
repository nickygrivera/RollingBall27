#pragma once

#include "CoreMinimal.h"
#include "UI/SnowWidgetBase.h"
#include "PauseMenuWidget.generated.h"

class UButton;

//menu de pausa, se abre con esc o p y deja continuar, reiniciar o salir al menu
UCLASS()
class ROLLINGBALL27_API UPauseMenuWidget : public USnowWidgetBase
{
	GENERATED_BODY()

protected:
	virtual bool HasDesignedLayout() const override { return ContinueButton != nullptr; }
	virtual void BuildDefaultLayout() override;
	virtual void BindEvents() override;

private:
	UFUNCTION()
	void HandleContinue();

	UFUNCTION()
	void HandleRestart();

	UFUNCTION()
	void HandleMenu();

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UButton> ContinueButton;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UButton> RestartButton;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UButton> MenuButton;
};
