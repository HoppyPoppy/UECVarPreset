// Copyright UECVarPreset Contributors. All Rights Reserved.

using UnrealBuildTool;

/** Editor-only module: Slate UI + JSON preset I/O under Project/Config/UECVarPreset/. */
public class UECVarPresetEditor : ModuleRules
{
	public UECVarPresetEditor(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject",
				"Engine",
				"InputCore",
				"Slate",
				"SlateCore",
				"UnrealEd",
				"EditorFramework",
				"WorkspaceMenuStructure",
			});

		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"ApplicationCore",
				"DesktopPlatform",
				"Json",
				"JsonUtilities",
				"Projects",
			});
	}
}
