using UnrealBuildTool;

public class FreeFireClone : ModuleRules
{
    public FreeFireClone(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
        PublicDependencyModuleNames.AddRange(new string[]
        {
            "Core", "CoreUObject", "Engine", "InputCore", "AIModule",
            "NavigationSystem", "GameplayTasks", "UMG"
        });
    }
}