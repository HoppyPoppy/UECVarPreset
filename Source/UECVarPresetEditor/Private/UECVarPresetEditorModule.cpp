// Copyright UECVarPreset Contributors. All Rights Reserved.

#include "UECVarPresetEditorModule.h"

#include "SUECVarPresetPanel.h"
#include "UECVarPresetManager.h"
#include "WorkspaceMenuStructure.h"
#include "WorkspaceMenuStructureModule.h"

#include "Framework/Docking/TabManager.h"
#include "Styling/AppStyle.h"
#include "Widgets/Docking/SDockTab.h"

#define LOCTEXT_NAMESPACE "UECVarPreset"

const FName FUECVarPresetEditorModule::TabId(TEXT("UECVarPreset"));

void FUECVarPresetEditorModule::StartupModule()
{
	// Ensure project config folders exist before the user opens the panel.
	FUECVarPresetManager::Get().EnsurePresetsDirectoryExists();

	FGlobalTabmanager::Get()->RegisterNomadTabSpawner(
		TabId,
		FOnSpawnTab::CreateRaw(this, &FUECVarPresetEditorModule::SpawnTab))
		.SetDisplayName(LOCTEXT("TabTitle", "CVar Presets"))
		.SetTooltipText(LOCTEXT("TabTooltip", "Manage console variable presets."))
		.SetGroup(WorkspaceMenu::GetMenuStructure().GetToolsCategory())
		.SetIcon(FSlateIcon(FAppStyle::GetAppStyleSetName(), "LevelEditor.Tabs.Viewports"));
}

void FUECVarPresetEditorModule::ShutdownModule()
{
	FGlobalTabmanager::Get()->UnregisterNomadTabSpawner(TabId);
}

TSharedRef<SDockTab> FUECVarPresetEditorModule::SpawnTab(const FSpawnTabArgs& Args)
{
	return SNew(SDockTab)
		.TabRole(ETabRole::NomadTab)
		[
			SNew(SUECVarPresetPanel)
		];
}

IMPLEMENT_MODULE(FUECVarPresetEditorModule, UECVarPresetEditor)

#undef LOCTEXT_NAMESPACE
