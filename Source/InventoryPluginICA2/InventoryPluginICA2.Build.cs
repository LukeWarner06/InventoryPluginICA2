// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class InventoryPluginICA2 : ModuleRules
{
	public InventoryPluginICA2(ReadOnlyTargetRules Target) : base(Target)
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
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"InventoryPluginICA2",
			"InventoryPluginICA2/Variant_Platforming",
			"InventoryPluginICA2/Variant_Platforming/Animation",
			"InventoryPluginICA2/Variant_Combat",
			"InventoryPluginICA2/Variant_Combat/AI",
			"InventoryPluginICA2/Variant_Combat/Animation",
			"InventoryPluginICA2/Variant_Combat/Gameplay",
			"InventoryPluginICA2/Variant_Combat/Interfaces",
			"InventoryPluginICA2/Variant_Combat/UI",
			"InventoryPluginICA2/Variant_SideScrolling",
			"InventoryPluginICA2/Variant_SideScrolling/AI",
			"InventoryPluginICA2/Variant_SideScrolling/Gameplay",
			"InventoryPluginICA2/Variant_SideScrolling/Interfaces",
			"InventoryPluginICA2/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
