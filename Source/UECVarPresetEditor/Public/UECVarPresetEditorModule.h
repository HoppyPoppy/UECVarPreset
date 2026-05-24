// Copyright UECVarPreset Contributors. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleInterface.h"

/**
 * Editor module entry point. Registers the nomad tab spawner for the CVar preset manager panel.
 */
class FUECVarPresetEditorModule : public IModuleInterface
{
public:
	/** Tab identifier passed to FGlobalTabmanager::RegisterNomadTabSpawner. */
	static const FName TabId;

	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

private:
	/** Creates the SDockTab hosting SUECVarPresetPanel. */
	TSharedRef<class SDockTab> SpawnTab(const class FSpawnTabArgs& Args);
};
