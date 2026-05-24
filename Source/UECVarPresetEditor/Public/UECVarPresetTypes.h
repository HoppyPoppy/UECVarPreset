// Copyright UECVarPreset Contributors. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

/**
 * Single name/value pair stored in a preset and applied through IConsoleManager.
 */
struct FUECVarPresetEntry
{
	/** Console variable name (e.g. r.Nanite). */
	FString Name;

	/** String form passed to IConsoleVariable::Set (same representation as the editor console). */
	FString Value;
};

/**
 * Full preset document loaded from or saved to disk.
 * Serialized as JSON schema version 1; Category and Tags are optional fields.
 */
struct FUECVarPresetData
{
	/** File format version. Only 1 is supported. */
	int32 SchemaVersion = 1;

	/** Unique preset id; also used as the base name of the .json file after sanitization. */
	FString PresetName;

	/** User-facing description shown in the UI and optional ini export header. */
	FString Description;

	/** ISO-8601 UTC timestamp written on create/save. */
	FString CreatedUtc;

	/** Optional grouping label for list display and category filter. */
	FString Category;

	/** Optional search tags. */
	TArray<FString> Tags;

	/** CVar entries applied when the preset is executed. */
	TArray<FUECVarPresetEntry> Variables;
};

/**
 * Subset of preset fields used to populate the preset list without retaining all variable rows.
 */
struct FUECVarPresetSummary
{
	FString PresetName;
	FString Description;
	FString Category;
	TArray<FString> Tags;
};

/**
 * One entry in the project-local favorites list (Config/UECVarPreset/Favorites.json).
 */
struct FUECVarFavoriteEntry
{
	/** CVar name added to the quick-access bar. */
	FString Name;

	/** Optional tooltip text. */
	FString Note;
};

/** On-disk favorites document. */
struct FUECVarFavoritesData
{
	int32 SchemaVersion = 1;
	TArray<FUECVarFavoriteEntry> Favorites;
};
