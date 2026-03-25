// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class ThirdPersonInventory : ModuleRules
{
	public ThirdPersonInventory(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate",
			"SlateCore"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"ThirdPersonInventory",
			"ThirdPersonInventory/Variant_Platforming",
			"ThirdPersonInventory/Variant_Platforming/Animation",
			"ThirdPersonInventory/Variant_Combat",
			"ThirdPersonInventory/Variant_Combat/AI",
			"ThirdPersonInventory/Variant_Combat/Animation",
			"ThirdPersonInventory/Variant_Combat/Gameplay",
			"ThirdPersonInventory/Variant_Combat/Interfaces",
			"ThirdPersonInventory/Variant_Combat/UI",
			"ThirdPersonInventory/Variant_SideScrolling",
			"ThirdPersonInventory/Variant_SideScrolling/AI",
			"ThirdPersonInventory/Variant_SideScrolling/Gameplay",
			"ThirdPersonInventory/Variant_SideScrolling/Interfaces",
			"ThirdPersonInventory/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
