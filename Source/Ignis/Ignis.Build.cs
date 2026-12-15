// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;

public class Ignis : ModuleRules
{
	public Ignis(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore" });

		PrivateDependencyModuleNames.AddRange(new string[] { "EnhancedInput", "Niagara" });

		PublicIncludePaths.Add("Ignis");
		
		OptimizeCode = CodeOptimization.Never;//temp as benabledebugdraw is not available due to compiler optimizations
		
		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
