using UnrealBuildTool;

public class RollingBall27 : ModuleRules
{
	public RollingBall27(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		//enhancedinput para los controles, umg y slate para los menus hechos en c++ y niagara para las particulas
		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core", "CoreUObject", "Engine", "InputCore",
			"EnhancedInput", "UMG", "Slate", "SlateCore", "Niagara", "PhysicsCore"
		});
	}
}
