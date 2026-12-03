#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MenuPlayerController.generated.h"

class UUserWidget;
class USoundBase;

//controller de las escenas sin bola: el menu principal y las escenas de victoria y derrota
//enseña su widget, activa el raton y pone la camara del decorado
UCLASS()
class ROLLINGBALL27_API AMenuPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AMenuPlayerController();

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(EditDefaultsOnly, Category="UI")
	TSubclassOf<UUserWidget> MenuWidgetClass;

	//la camara del menu se busca por esta etiqueta en el nivel
	UPROPERTY(EditDefaultsOnly, Category="UI")
	FName MenuCameraTag = TEXT("MenuCamera");

	UPROPERTY(EditDefaultsOnly, Category="Feedback")
	TObjectPtr<USoundBase> MenuMusic;

	UPROPERTY(Transient)
	TObjectPtr<UUserWidget> MenuWidget;
};
