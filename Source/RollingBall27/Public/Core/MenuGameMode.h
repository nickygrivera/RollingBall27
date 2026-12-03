#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MenuGameMode.generated.h"

//gamemode del menu principal, no crea bola, solo un controller que enseña el menu
UCLASS()
class ROLLINGBALL27_API AMenuGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AMenuGameMode();
};
