// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class U13_OpenLV : ModuleRules
{
	public U13_OpenLV(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput" });
	}
}
