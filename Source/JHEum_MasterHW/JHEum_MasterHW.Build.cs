// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class JHEum_MasterHW : ModuleRules
{
	public JHEum_MasterHW(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "DeveloperSettings" });
	}
}
