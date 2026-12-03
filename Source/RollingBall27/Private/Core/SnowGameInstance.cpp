#include "Core/SnowGameInstance.h"

void USnowGameInstance::SaveResult(FName GameLevel, const FSnowRunStats& Stats)
{
	LastGameLevel = GameLevel;
	LastStats = Stats;
}
