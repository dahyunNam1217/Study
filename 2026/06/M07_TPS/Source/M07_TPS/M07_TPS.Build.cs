// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class M07_TPS : ModuleRules
{
	public M07_TPS(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput" });
	}
}
