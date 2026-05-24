// Copyright UECVarPreset Contributors. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UECVarPresetTypes.h"

DECLARE_LOG_CATEGORY_EXTERN(LogUECVarPreset, Log, All);

/**
 * Central service for preset persistence, favorites, and console variable application.
 * All project data is stored under {ProjectDir}/Config/UECVarPreset/.
 */
class FUECVarPresetManager
{
public:
	static FUECVarPresetManager& Get();

	FString GetPresetsDirectory() const;
	FString GetConfigRootDirectory() const;
	void EnsurePresetsDirectoryExists() const;

	TArray<FString> ListPresetNames() const;
	bool LoadPresetSummary(const FString& PresetName, FUECVarPresetSummary& OutSummary, FText& OutError) const;
	bool LoadPreset(const FString& PresetName, FUECVarPresetData& OutData, FText& OutError) const;

	/**
	 * Writes a full preset to disk. Fills CreatedUtc when empty.
	 * @param ReplacePreviousFileName If set and different from Data.PresetName after save, deletes the old .json file.
	 */
	bool SavePreset(const FUECVarPresetData& Data, FText& OutError, const FString& ReplacePreviousFileName = FString());

	bool DeletePreset(const FString& PresetName, FText& OutError) const;
	bool DuplicatePreset(const FString& SourceName, const FString& NewName, FText& OutError);
	bool RenamePreset(const FString& OldName, const FString& NewName, FText& OutError);

	bool ExportPresetToFile(const FUECVarPresetData& Data, const FString& FilePath, FText& OutError) const;
	bool ImportPresetFromFile(const FString& FilePath, FUECVarPresetData& OutData, FText& OutError) const;

	bool BuildConsoleVariablesIniContent(const FUECVarPresetData& Data, FString& OutContent, FText& OutError) const;
	bool AppendToConsoleVariablesIniFile(const FUECVarPresetData& Data, const FString& FilePath, FText& OutError) const;

	int32 ApplyPreset(const FUECVarPresetData& Data) const;
	void RefreshValuesFromConsole(FUECVarPresetData& InOutData) const;

	bool LoadFavorites(FUECVarFavoritesData& OutData, FText& OutError) const;
	bool SaveFavorites(const FUECVarFavoritesData& Data, FText& OutError);
	bool AddFavorite(const FString& CVarName, const FString& Note, FText& OutError);
	bool RemoveFavorite(const FString& CVarName, FText& OutError);

	static void ParseConsoleCaptureText(const FString& Text, TArray<FUECVarPresetEntry>& OutEntries);
	static TArray<FString> ParseCommaSeparatedTags(const FString& TagString);
	static FString JoinTagsAsCommaSeparated(const TArray<FString>& Tags);

	FString MakeUniquePresetName(const FString& BaseName) const;
	FString SanitizePresetName(const FString& Name) const;
	TArray<FString> ListUniqueCategories(const TArray<FUECVarPresetSummary>& Summaries) const;

private:
	FString GetPresetFilePath(const FString& PresetName) const;
	FString GetFavoritesFilePath() const;

	bool SerializeToJson(const FUECVarPresetData& Data, FString& OutJson, FText& OutError) const;
	bool DeserializeFromJson(const FString& Json, FUECVarPresetData& OutData, FText& OutError) const;
	bool PopulateSummaryFromData(const FUECVarPresetData& Data, FUECVarPresetSummary& OutSummary) const;
};
