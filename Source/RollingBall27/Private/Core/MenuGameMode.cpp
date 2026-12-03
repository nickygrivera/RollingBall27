#include "Core/MenuGameMode.h"

#include "Core/MenuPlayerController.h"

AMenuGameMode::AMenuGameMode()
{
	DefaultPawnClass = nullptr;
	PlayerControllerClass = AMenuPlayerController::StaticClass();
}
