#pragma once

#include "CoreMinimal.h"
#include "SnowTypes.generated.h"

//estados de la partida, solo en playing se puede mover la bola y corre el tiempo
UENUM(BlueprintType)
enum class ESnowGameState : uint8
{
	Countdown,
	Playing,
	Won,
	Lost
};

//datos que se van guardando durante la partida para enseñarlos en la pantalla final
USTRUCT(BlueprintType)
struct FSnowRunStats
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="Stats")
	bool bWon = false;

	UPROPERTY(BlueprintReadOnly, Category="Stats")
	FText EndReason;

	UPROPERTY(BlueprintReadOnly, Category="Stats")
	float TimeUsed = 0.f;

	UPROPERTY(BlueprintReadOnly, Category="Stats")
	int32 FlakesCollected = 0;

	UPROPERTY(BlueprintReadOnly, Category="Stats")
	int32 Falls = 0;

	UPROPERTY(BlueprintReadOnly, Category="Stats")
	float FinalSnow = 0.f;
};
