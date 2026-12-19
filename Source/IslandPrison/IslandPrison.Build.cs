using UnrealBuildTool;

public class IslandPrison : ModuleRules
{
	public IslandPrison(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core", "CoreUObject", "Engine", "InputCore",
			"EnhancedInput", "UMG", "NavigationSystem", "AIModule",
			"Slate", "SlateCore", "Json", "JsonUtilities"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"ProceduralMeshComponent"
		});
	}
}
