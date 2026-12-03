#pragma once

#include "CoreMinimal.h"
#include "Core/SnowTypes.h"
#include "Engine/GameInstance.h"
#include "SnowGameInstance.generated.h"

//el gameinstance sobrevive al cambiar de nivel
//se usa para llevar el resultado de la partida a la escena de victoria o derrota y saber que nivel reintentar
UCLASS()
class ROLLINGBALL27_API USnowGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	void SaveResult(FName GameLevel, const FSnowRunStats& Stats);

	UFUNCTION(BlueprintPure, Category="Snow")
	FName GetLastGameLevel() const { return LastGameLevel; }

	const FSnowRunStats& GetLastStats() const { return LastStats; }

private:
	//si se abre la escena final directamente sin jugar antes, reintentar lleva a este nivel
	UPROPERTY()
	FName LastGameLevel = TEXT("L_Mountain_Cabin");

	UPROPERTY()
	FSnowRunStats LastStats;
};
