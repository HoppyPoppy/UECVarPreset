// Copyright UECVarPreset Contributors. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UECVarPresetTypes.h"
#include "Widgets/SCompoundWidget.h"

class SWrapBox;

/**
 * Main editor UI for UECVarPreset: preset list, variable table, favorites bar, and file actions.
 * Data is edited in memory and written through FUECVarPresetManager on save/import/export.
 */
class SUECVarPresetPanel : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SUECVarPresetPanel) {}
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

private:
	/** Row data for the preset list view (metadata only). */
	struct FPresetListItem
	{
		FUECVarPresetSummary Summary;
	};

	/** Row data for the editable CVar table. */
	struct FVariableListItem
	{
		FString Name;
		FString Value;
	};

	// Slate list callbacks
	TSharedRef<ITableRow> OnGeneratePresetRow(TSharedPtr<FPresetListItem> Item, const TSharedRef<STableViewBase>& OwnerTable);
	TSharedRef<ITableRow> OnGenerateVariableRow(TSharedPtr<FVariableListItem> Item, const TSharedRef<STableViewBase>& OwnerTable);
	void OnPresetSelectionChanged(TSharedPtr<FPresetListItem> Item, ESelectInfo::Type SelectInfo);

	// Data refresh
	void RefreshPresetList();
	void RefreshFavoritesBar();
	void LoadSelectedPresetIntoEditor();
	bool GetCurrentEditorData(FUECVarPresetData& OutData) const;
	void SetEditorFromData(const FUECVarPresetData& Data);

	// Toolbar / button handlers
	FReply OnNewPreset();
	FReply OnDuplicatePreset();
	FReply OnDeletePreset();
	FReply OnRenamePreset();
	FReply OnSavePreset();
	FReply OnApplyPreset();
	FReply OnAddVariable();
	FReply OnRemoveVariable();
	FReply OnRefreshValues();
	FReply OnImportPreset();
	FReply OnExportPreset();
	FReply OnPasteFromClipboard();
	FReply OnExportConsoleVariablesIni();
	FReply OnAddSelectedToFavorites();
	FReply OnFavoriteClicked(FString CVarName);

	/** Applies text and category filters to a preset summary. */
	bool PassesPresetFilter(const FUECVarPresetSummary& Summary) const;

	// Bound widget accessors (preset list filters)
	FText GetPresetFilterText() const;
	void OnPresetFilterTextChanged(const FText& NewText);
	FText GetCategoryFilterText() const;
	void OnCategoryFilterTextChanged(const FText& NewText);

	// Bound widget accessors (preset metadata)
	FText GetPresetNameText() const;
	void OnPresetNameTextCommitted(const FText& NewText, ETextCommit::Type CommitType);
	FText GetDescriptionText() const;
	void OnDescriptionTextChanged(const FText& NewText);
	FText GetCategoryText() const;
	void OnCategoryTextChanged(const FText& NewText);
	FText GetTagsText() const;
	void OnTagsTextChanged(const FText& NewText);

	TSharedPtr<SListView<TSharedPtr<FPresetListItem>>> PresetListView;
	TSharedPtr<SListView<TSharedPtr<FVariableListItem>>> VariableListView;
	TSharedPtr<SWrapBox> FavoritesWrapBox;

	TArray<TSharedPtr<FPresetListItem>> PresetListItems;
	TArray<TSharedPtr<FVariableListItem>> VariableListItems;

	/** Cached favorites loaded from disk; kept in sync when favorites change. */
	FUECVarFavoritesData FavoritesData;

	/** Name of the preset currently selected in the list (matches on-disk file base name). */
	FString SelectedPresetName;
	/** Base name of the JSON file last loaded or saved in the editor (used to remove orphans on rename-via-save). */
	FString LoadedPresetFileName;
	FString EditingDescription;
	FString EditingCategory;
	/** Comma-separated tags shown in the metadata text box. */
	FString EditingTagsString;
	FString PresetFilterString;
	/** Exact match filter against FUECVarPresetSummary::Category; empty disables. */
	FString CategoryFilterString;

	/** True while SetEditorFromData is pushing values into bound widgets (suppresses commit handlers). */
	bool bIsLoadingPreset = false;
};
