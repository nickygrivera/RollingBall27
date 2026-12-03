#pragma once

#include "CoreMinimal.h"
#include "UI/SnowWidgetBase.h"
#include "MainMenuWidget.generated.h"

class UButton;

//menu principal, es el inicio del game loop
//solo el titulo y los botones de jugar y salir
UCLASS()
class ROLLINGBALL27_API UMainMenuWidget : public USnowWidgetBase
{
	GENERATED_BODY()

public:
	UMainMenuWidget(const FObjectInitializer& ObjectInitializer);

protected:
	virtual bool HasDesignedLayout() const override { return PlayButton != nullptr; }
	virtual void BuildDefaultLayout() override;
	virtual void BindEvents() override;

private:
	UFUNCTION()
	void HandlePlay();

	UFUNCTION()
	void HandleQuit();

	static bool DoesLevelExist(FName Level);

	//niveles jugables en orden de preferencia, jugar abre el primero que exista en el proyecto
	//asi se puede cambiar la escena desde el blueprint sin tocar codigo
	UPROPERTY(EditDefaultsOnly, Category="Levels")
	TArray<FName> GameLevels;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UButton> PlayButton;

	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<UButton> QuitButton;
};
