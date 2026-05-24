// Copyright UECVarPreset Contributors. All Rights Reserved.

#include "SUECVarPresetPanel.h"

#include "UECVarPresetManager.h"

#include "DesktopPlatformModule.h"
#include "Framework/Application/SlateApplication.h"
#include "HAL/IConsoleManager.h"
#include "HAL/PlatformApplicationMisc.h"
#include "IDesktopPlatform.h"
#include "Misc/MessageDialog.h"
#include "Styling/AppStyle.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SEditableTextBox.h"
#include "Widgets/Input/SSearchBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SSplitter.h"
#include "Widgets/Layout/SWrapBox.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Views/SHeaderRow.h"
#include "Widgets/Views/SListView.h"
#include "Widgets/Views/STableRow.h"

#define LOCTEXT_NAMESPACE "UECVarPreset"

void SUECVarPresetPanel::Construct(const FArguments& InArgs)
{
	// Left: preset list + filters. Right: metadata, variable table, favorites, actions.
	FUECVarPresetManager::Get().EnsurePresetsDirectoryExists();
	FText FavoritesLoadError;
	FUECVarPresetManager::Get().LoadFavorites(FavoritesData, FavoritesLoadError);

	ChildSlot
	[
		SNew(SVerticalBox)
		+ SVerticalBox::Slot()
		.AutoHeight()
		.Padding(4.0f)
		[
			SNew(STextBlock)
			.Text(LOCTEXT("PanelHint", "Presets: Config/UECVarPreset/Presets/  |  Favorites: Config/UECVarPreset/Favorites.json"))
			.AutoWrapText(true)
		]
		+ SVerticalBox::Slot()
		.FillHeight(1.0f)
		[
			SNew(SSplitter)
			.Orientation(Orient_Horizontal)
			+ SSplitter::Slot()
			.Value(0.32f)
			[
				SNew(SBorder)
				.Padding(4.0f)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(0.0f, 0.0f, 0.0f, 4.0f)
					[
						SNew(SSearchBox)
						.InitialText(this, &SUECVarPresetPanel::GetPresetFilterText)
						.OnTextChanged(this, &SUECVarPresetPanel::OnPresetFilterTextChanged)
						.HintText(LOCTEXT("FilterHint", "Search name, tags, description"))
					]
					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(0.0f, 0.0f, 0.0f, 4.0f)
					[
						SNew(SEditableTextBox)
						.Text(this, &SUECVarPresetPanel::GetCategoryFilterText)
						.OnTextChanged(this, &SUECVarPresetPanel::OnCategoryFilterTextChanged)
						.HintText(LOCTEXT("CategoryFilterHint", "Category filter (exact, empty = all)"))
					]
					+ SVerticalBox::Slot()
					.FillHeight(1.0f)
					[
						SAssignNew(PresetListView, SListView<TSharedPtr<FPresetListItem>>)
						.ListItemsSource(&PresetListItems)
						.OnGenerateRow(this, &SUECVarPresetPanel::OnGeneratePresetRow)
						.OnSelectionChanged(this, &SUECVarPresetPanel::OnPresetSelectionChanged)
						.HeaderRow
						(
							SNew(SHeaderRow)
							+ SHeaderRow::Column(TEXT("Preset"))
							.DefaultLabel(LOCTEXT("PresetColumn", "Preset"))
							.FillWidth(1.0f)
						)
					]
					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(0.0f, 4.0f, 0.0f, 0.0f)
					[
						SNew(SHorizontalBox)
						+ SHorizontalBox::Slot().AutoWidth().Padding(0, 0, 2, 0)
						[
							SNew(SButton).Text(LOCTEXT("New", "New")).OnClicked(this, &SUECVarPresetPanel::OnNewPreset)
						]
						+ SHorizontalBox::Slot().AutoWidth().Padding(2, 0)
						[
							SNew(SButton).Text(LOCTEXT("Dup", "Dup")).OnClicked(this, &SUECVarPresetPanel::OnDuplicatePreset)
						]
						+ SHorizontalBox::Slot().AutoWidth().Padding(2, 0)
						[
							SNew(SButton).Text(LOCTEXT("Del", "Del")).OnClicked(this, &SUECVarPresetPanel::OnDeletePreset)
						]
					]
				]
			]
			+ SSplitter::Slot()
			.Value(0.68f)
			[
				SNew(SBorder)
				.Padding(4.0f)
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot()
					.AutoHeight()
					[
						SNew(SHorizontalBox)
						+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 4, 0)
						[
							SNew(STextBlock).Text(LOCTEXT("NameLabel", "Name:"))
						]
						+ SHorizontalBox::Slot().FillWidth(0.3f).Padding(0, 0, 8, 0)
						[
							SNew(SEditableTextBox)
							.Text(this, &SUECVarPresetPanel::GetPresetNameText)
							.OnTextCommitted(this, &SUECVarPresetPanel::OnPresetNameTextCommitted)
						]
						+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 4, 0)
						[
							SNew(STextBlock).Text(LOCTEXT("CatLabel", "Category:"))
						]
						+ SHorizontalBox::Slot().FillWidth(0.2f).Padding(0, 0, 8, 0)
						[
							SNew(SEditableTextBox)
							.Text(this, &SUECVarPresetPanel::GetCategoryText)
							.OnTextChanged(this, &SUECVarPresetPanel::OnCategoryTextChanged)
						]
						+ SHorizontalBox::Slot().AutoWidth().Padding(4, 0, 0, 0)
						[
							SNew(SButton).Text(LOCTEXT("Rename", "Rename")).OnClicked(this, &SUECVarPresetPanel::OnRenamePreset)
						]
					]
					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(0.0f, 4.0f, 0.0f, 0.0f)
					[
						SNew(SHorizontalBox)
						+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 4, 0)
						[
							SNew(STextBlock).Text(LOCTEXT("DescLabel", "Description:"))
						]
						+ SHorizontalBox::Slot().FillWidth(0.55f).Padding(0, 0, 8, 0)
						[
							SNew(SEditableTextBox)
							.Text(this, &SUECVarPresetPanel::GetDescriptionText)
							.OnTextChanged(this, &SUECVarPresetPanel::OnDescriptionTextChanged)
						]
						+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center).Padding(0, 0, 4, 0)
						[
							SNew(STextBlock).Text(LOCTEXT("TagsLabel", "Tags:"))
						]
						+ SHorizontalBox::Slot().FillWidth(0.45f)
						[
							SNew(SEditableTextBox)
							.Text(this, &SUECVarPresetPanel::GetTagsText)
							.OnTextChanged(this, &SUECVarPresetPanel::OnTagsTextChanged)
							.HintText(LOCTEXT("TagsHint", "comma, separated"))
						]
					]
					+ SVerticalBox::Slot()
					.FillHeight(1.0f)
					.Padding(0.0f, 4.0f)
					[
						SAssignNew(VariableListView, SListView<TSharedPtr<FVariableListItem>>)
						.ListItemsSource(&VariableListItems)
						.SelectionMode(ESelectionMode::Multi)
						.OnGenerateRow(this, &SUECVarPresetPanel::OnGenerateVariableRow)
						.HeaderRow
						(
							SNew(SHeaderRow)
							+ SHeaderRow::Column(TEXT("Name"))
							.DefaultLabel(LOCTEXT("CVarName", "CVar Name"))
							.FillWidth(0.55f)
							+ SHeaderRow::Column(TEXT("Value"))
							.DefaultLabel(LOCTEXT("CVarValue", "Value"))
							.FillWidth(0.45f)
						)
					]
					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(0.0f, 4.0f, 0.0f, 0.0f)
					[
						SNew(STextBlock).Text(LOCTEXT("FavLabel", "Favorites (click to add to preset):"))
					]
					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(0.0f, 2.0f, 0.0f, 4.0f)
					[
						SAssignNew(FavoritesWrapBox, SWrapBox)
					]
					+ SVerticalBox::Slot()
					.AutoHeight()
					[
						SNew(SWrapBox)
						+ SWrapBox::Slot().Padding(0, 0, 4, 4)
						[
							SNew(SButton).Text(LOCTEXT("Add", "Add CVar")).OnClicked(this, &SUECVarPresetPanel::OnAddVariable)
						]
						+ SWrapBox::Slot().Padding(0, 0, 4, 4)
						[
							SNew(SButton).Text(LOCTEXT("Remove", "Remove")).OnClicked(this, &SUECVarPresetPanel::OnRemoveVariable)
						]
						+ SWrapBox::Slot().Padding(0, 0, 4, 4)
						[
							SNew(SButton).Text(LOCTEXT("Refresh", "Refresh Values")).OnClicked(this, &SUECVarPresetPanel::OnRefreshValues)
						]
						+ SWrapBox::Slot().Padding(0, 0, 4, 4)
						[
							SNew(SButton).Text(LOCTEXT("Paste", "Paste Clipboard")).OnClicked(this, &SUECVarPresetPanel::OnPasteFromClipboard)
						]
						+ SWrapBox::Slot().Padding(0, 0, 4, 4)
						[
							SNew(SButton).Text(LOCTEXT("FavAdd", "★ Favorite")).OnClicked(this, &SUECVarPresetPanel::OnAddSelectedToFavorites)
						]
						+ SWrapBox::Slot().Padding(0, 0, 4, 4)
						[
							SNew(SButton).Text(LOCTEXT("Apply", "Apply")).OnClicked(this, &SUECVarPresetPanel::OnApplyPreset)
						]
						+ SWrapBox::Slot().Padding(0, 0, 4, 4)
						[
							SNew(SButton).Text(LOCTEXT("Save", "Save")).OnClicked(this, &SUECVarPresetPanel::OnSavePreset)
						]
						+ SWrapBox::Slot().Padding(0, 0, 4, 4)
						[
							SNew(SButton).Text(LOCTEXT("Import", "Import JSON")).OnClicked(this, &SUECVarPresetPanel::OnImportPreset)
						]
						+ SWrapBox::Slot().Padding(0, 0, 4, 4)
						[
							SNew(SButton).Text(LOCTEXT("Export", "Export JSON")).OnClicked(this, &SUECVarPresetPanel::OnExportPreset)
						]
						+ SWrapBox::Slot().Padding(0, 0, 4, 4)
						[
							SNew(SButton).Text(LOCTEXT("ExportIni", "Export .ini")).OnClicked(this, &SUECVarPresetPanel::OnExportConsoleVariablesIni)
						]
					]
				]
			]
		]
	];

	RefreshPresetList();
	RefreshFavoritesBar();
}

TSharedRef<ITableRow> SUECVarPresetPanel::OnGeneratePresetRow(
	TSharedPtr<FPresetListItem> Item,
	const TSharedRef<STableViewBase>& OwnerTable)
{
	// Display format: [Category] Name (tag, tag)
	FString Label = Item->Summary.PresetName;
	if (!Item->Summary.Category.IsEmpty())
	{
		Label = FString::Printf(TEXT("[%s] %s"), *Item->Summary.Category, *Item->Summary.PresetName);
	}

	if (Item->Summary.Tags.Num() > 0)
	{
		Label += FString::Printf(TEXT("  (%s)"), *FUECVarPresetManager::JoinTagsAsCommaSeparated(Item->Summary.Tags));
	}

	return SNew(STableRow<TSharedPtr<FPresetListItem>>, OwnerTable)
		[
			SNew(STextBlock).Text(FText::FromString(Label))
		];
}

TSharedRef<ITableRow> SUECVarPresetPanel::OnGenerateVariableRow(
	TSharedPtr<FVariableListItem> Item,
	const TSharedRef<STableViewBase>& OwnerTable)
{
	return SNew(STableRow<TSharedPtr<FVariableListItem>>, OwnerTable)
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot().FillWidth(0.55f).Padding(2.0f)
			[
				SNew(SEditableTextBox)
				.Text_Lambda([Item]() { return FText::FromString(Item->Name); })
				.OnTextCommitted_Lambda([Item](const FText& Text, ETextCommit::Type)
				{
					Item->Name = Text.ToString().TrimStartAndEnd();
				})
			]
			+ SHorizontalBox::Slot().FillWidth(0.45f).Padding(2.0f)
			[
				SNew(SEditableTextBox)
				.Text_Lambda([Item]() { return FText::FromString(Item->Value); })
				.OnTextCommitted_Lambda([Item](const FText& Text, ETextCommit::Type)
				{
					Item->Value = Text.ToString();
				})
			]
		];
}

void SUECVarPresetPanel::OnPresetSelectionChanged(TSharedPtr<FPresetListItem> Item, ESelectInfo::Type SelectInfo)
{
	if (!Item.IsValid())
	{
		return;
	}

	SelectedPresetName = Item->Summary.PresetName;
	LoadSelectedPresetIntoEditor();
}

void SUECVarPresetPanel::RefreshPresetList()
{
	PresetListItems.Reset();
	// Load summary per file so the list can show category/tags and apply filters.
	const TArray<FString> Names = FUECVarPresetManager::Get().ListPresetNames();
	for (const FString& Name : Names)
	{
		FUECVarPresetSummary Summary;
		Summary.PresetName = Name;
		FText Error;
		if (FUECVarPresetManager::Get().LoadPresetSummary(Name, Summary, Error))
		{
			if (PassesPresetFilter(Summary))
			{
				PresetListItems.Add(MakeShared<FPresetListItem>(FPresetListItem{MoveTemp(Summary)}));
			}
		}
	}

	if (PresetListView.IsValid())
	{
		PresetListView->RequestListRefresh();
	}
}

void SUECVarPresetPanel::RefreshFavoritesBar()
{
	if (!FavoritesWrapBox.IsValid())
	{
		return;
	}

	// Rebuild buttons each time — favorites list is typically small.
	FavoritesWrapBox->ClearChildren();
	FText Error;
	FUECVarPresetManager::Get().LoadFavorites(FavoritesData, Error);

	for (const FUECVarFavoriteEntry& Favorite : FavoritesData.Favorites)
	{
		const FString CVarName = Favorite.Name;
		const FText ToolTip = Favorite.Note.IsEmpty()
			? FText::FromString(CVarName)
			: FText::Format(LOCTEXT("FavTip", "{0}\n{1}"), FText::FromString(CVarName), FText::FromString(Favorite.Note));

		FavoritesWrapBox->AddSlot()
		.Padding(0.0f, 0.0f, 4.0f, 4.0f)
		[
			SNew(SButton)
			.Text(FText::FromString(CVarName))
			.ToolTipText(ToolTip)
			.OnClicked_Lambda([this, CVarName]()
			{
				return OnFavoriteClicked(CVarName);
			})
		];
	}
}

void SUECVarPresetPanel::LoadSelectedPresetIntoEditor()
{
	if (SelectedPresetName.IsEmpty())
	{
		return;
	}

	FUECVarPresetData Data;
	FText Error;
	if (!FUECVarPresetManager::Get().LoadPreset(SelectedPresetName, Data, Error))
	{
		FMessageDialog::Open(EAppMsgType::Ok, Error);
		return;
	}

	SetEditorFromData(Data);
}

bool SUECVarPresetPanel::GetCurrentEditorData(FUECVarPresetData& OutData) const
{
	// Gather UI state into a preset document for save/apply/export.
	OutData = FUECVarPresetData();
	OutData.SchemaVersion = 1;
	OutData.PresetName = SelectedPresetName;
	OutData.Description = EditingDescription;
	OutData.Category = EditingCategory.TrimStartAndEnd();
	OutData.Tags = FUECVarPresetManager::ParseCommaSeparatedTags(EditingTagsString);
	OutData.CreatedUtc = FDateTime::UtcNow().ToIso8601();

	for (const TSharedPtr<FVariableListItem>& Item : VariableListItems)
	{
		if (Item.IsValid() && !Item->Name.IsEmpty())
		{
			FUECVarPresetEntry Entry;
			Entry.Name = Item->Name;
			Entry.Value = Item->Value;
			OutData.Variables.Add(MoveTemp(Entry));
		}
	}

	return !OutData.PresetName.IsEmpty();
}

void SUECVarPresetPanel::SetEditorFromData(const FUECVarPresetData& Data)
{
	// bIsLoadingPreset prevents text commit handlers from treating programmatic updates as user edits.
	bIsLoadingPreset = true;
	SelectedPresetName = Data.PresetName;
	LoadedPresetFileName = Data.PresetName;
	EditingDescription = Data.Description;
	EditingCategory = Data.Category;
	EditingTagsString = FUECVarPresetManager::JoinTagsAsCommaSeparated(Data.Tags);
	VariableListItems.Reset();

	for (const FUECVarPresetEntry& Entry : Data.Variables)
	{
		VariableListItems.Add(MakeShared<FVariableListItem>(FVariableListItem{Entry.Name, Entry.Value}));
	}

	if (VariableListView.IsValid())
	{
		VariableListView->RequestListRefresh();
	}

	bIsLoadingPreset = false;
}

bool SUECVarPresetPanel::PassesPresetFilter(const FUECVarPresetSummary& Summary) const
{
	// Category filter is exact match; search box matches name, description, category, or any tag.
	const FString CategoryFilterTrimmed = CategoryFilterString.TrimStartAndEnd();
	if (!CategoryFilterTrimmed.IsEmpty()
		&& !Summary.Category.Equals(CategoryFilterTrimmed, ESearchCase::IgnoreCase))
	{
		return false;
	}

	if (PresetFilterString.IsEmpty())
	{
		return true;
	}

	const FString Filter = PresetFilterString;
	auto ContainsFilter = [&Filter](const FString& Haystack)
	{
		return Haystack.Contains(Filter, ESearchCase::IgnoreCase);
	};

	if (ContainsFilter(Summary.PresetName) || ContainsFilter(Summary.Description) || ContainsFilter(Summary.Category))
	{
		return true;
	}

	for (const FString& TagName : Summary.Tags)
	{
		if (ContainsFilter(TagName))
		{
			return true;
		}
	}

	return false;
}

FText SUECVarPresetPanel::GetPresetFilterText() const { return FText::FromString(PresetFilterString); }
void SUECVarPresetPanel::OnPresetFilterTextChanged(const FText& NewText)
{
	PresetFilterString = NewText.ToString();
	RefreshPresetList();
}

FText SUECVarPresetPanel::GetCategoryFilterText() const { return FText::FromString(CategoryFilterString); }
void SUECVarPresetPanel::OnCategoryFilterTextChanged(const FText& NewText)
{
	CategoryFilterString = NewText.ToString();
	RefreshPresetList();
}

FText SUECVarPresetPanel::GetPresetNameText() const { return FText::FromString(SelectedPresetName); }
void SUECVarPresetPanel::OnPresetNameTextCommitted(const FText& NewText, ETextCommit::Type CommitType)
{
	if (!bIsLoadingPreset)
	{
		SelectedPresetName = FUECVarPresetManager::Get().SanitizePresetName(NewText.ToString());
	}
}

FText SUECVarPresetPanel::GetDescriptionText() const { return FText::FromString(EditingDescription); }
void SUECVarPresetPanel::OnDescriptionTextChanged(const FText& NewText) { EditingDescription = NewText.ToString(); }

FText SUECVarPresetPanel::GetCategoryText() const { return FText::FromString(EditingCategory); }
void SUECVarPresetPanel::OnCategoryTextChanged(const FText& NewText) { EditingCategory = NewText.ToString(); }

FText SUECVarPresetPanel::GetTagsText() const { return FText::FromString(EditingTagsString); }
void SUECVarPresetPanel::OnTagsTextChanged(const FText& NewText) { EditingTagsString = NewText.ToString(); }

FReply SUECVarPresetPanel::OnNewPreset()
{
	const FString NewName = FUECVarPresetManager::Get().MakeUniquePresetName(TEXT("NewPreset"));
	FUECVarPresetData Data;
	Data.PresetName = NewName;
	Data.Category = TEXT("General");
	Data.Variables.Add(FUECVarPresetEntry{TEXT("r.Nanite"), TEXT("1")});
	Data.CreatedUtc = FDateTime::UtcNow().ToIso8601();

	FText Error;
	if (!FUECVarPresetManager::Get().SavePreset(Data, Error))
	{
		FMessageDialog::Open(EAppMsgType::Ok, Error);
		return FReply::Handled();
	}

	SelectedPresetName = NewName;
	LoadedPresetFileName = NewName;
	RefreshPresetList();
	SetEditorFromData(Data);
	return FReply::Handled();
}

FReply SUECVarPresetPanel::OnDuplicatePreset()
{
	if (SelectedPresetName.IsEmpty()) { return FReply::Handled(); }

	const FString NewName = FUECVarPresetManager::Get().MakeUniquePresetName(SelectedPresetName + TEXT("Copy"));
	FText Error;
	if (!FUECVarPresetManager::Get().DuplicatePreset(SelectedPresetName, NewName, Error))
	{
		FMessageDialog::Open(EAppMsgType::Ok, Error);
		return FReply::Handled();
	}

	SelectedPresetName = NewName;
	LoadedPresetFileName = NewName;
	RefreshPresetList();
	LoadSelectedPresetIntoEditor();
	return FReply::Handled();
}

FReply SUECVarPresetPanel::OnDeletePreset()
{
	if (SelectedPresetName.IsEmpty()) { return FReply::Handled(); }

	if (FMessageDialog::Open(EAppMsgType::YesNo,
		FText::Format(LOCTEXT("DeleteConfirm", "Delete preset '{0}'?"), FText::FromString(SelectedPresetName)))
		!= EAppReturnType::Yes)
	{
		return FReply::Handled();
	}

	FText Error;
	if (!FUECVarPresetManager::Get().DeletePreset(SelectedPresetName, Error))
	{
		FMessageDialog::Open(EAppMsgType::Ok, Error);
		return FReply::Handled();
	}

	SelectedPresetName.Reset();
	LoadedPresetFileName.Reset();
	EditingDescription.Reset();
	EditingCategory.Reset();
	EditingTagsString.Reset();
	VariableListItems.Reset();
	if (VariableListView.IsValid()) { VariableListView->RequestListRefresh(); }
	RefreshPresetList();
	return FReply::Handled();
}

FReply SUECVarPresetPanel::OnRenamePreset()
{
	if (SelectedPresetName.IsEmpty()) { return FReply::Handled(); }

	FUECVarPresetData Data;
	if (!GetCurrentEditorData(Data)) { return FReply::Handled(); }

	const FString OldName = SelectedPresetName;
	const FString NewName = FUECVarPresetManager::Get().SanitizePresetName(Data.PresetName);
	if (NewName == OldName) { return FReply::Handled(); }

	FText Error;
	if (!FUECVarPresetManager::Get().RenamePreset(OldName, NewName, Error))
	{
		FMessageDialog::Open(EAppMsgType::Ok, Error);
		return FReply::Handled();
	}

	SelectedPresetName = NewName;
	LoadedPresetFileName = NewName;
	Data.PresetName = NewName;
	FUECVarPresetManager::Get().SavePreset(Data, Error);
	RefreshPresetList();
	return FReply::Handled();
}

FReply SUECVarPresetPanel::OnSavePreset()
{
	FUECVarPresetData Data;
	if (!GetCurrentEditorData(Data))
	{
		FMessageDialog::Open(EAppMsgType::Ok, LOCTEXT("NoName", "Enter a preset name before saving."));
		return FReply::Handled();
	}

	FText Error;
	if (!FUECVarPresetManager::Get().SavePreset(Data, Error, LoadedPresetFileName))
	{
		FMessageDialog::Open(EAppMsgType::Ok, Error);
		return FReply::Handled();
	}

	SelectedPresetName = Data.PresetName;
	LoadedPresetFileName = Data.PresetName;
	RefreshPresetList();
	return FReply::Handled();
}

FReply SUECVarPresetPanel::OnApplyPreset()
{
	FUECVarPresetData Data;
	if (!GetCurrentEditorData(Data)) { return FReply::Handled(); }

	const int32 Count = FUECVarPresetManager::Get().ApplyPreset(Data);
	FMessageDialog::Open(EAppMsgType::Ok,
		FText::Format(LOCTEXT("Applied", "Applied {0} console variable(s)."), FText::AsNumber(Count)));
	return FReply::Handled();
}

FReply SUECVarPresetPanel::OnAddVariable()
{
	VariableListItems.Add(MakeShared<FVariableListItem>(FVariableListItem{TEXT("r."), TEXT("")}));
	if (VariableListView.IsValid()) { VariableListView->RequestListRefresh(); }
	return FReply::Handled();
}

FReply SUECVarPresetPanel::OnRemoveVariable()
{
	if (!VariableListView.IsValid()) { return FReply::Handled(); }
	const TArray<TSharedPtr<FVariableListItem>> Selected = VariableListView->GetSelectedItems();
	for (const TSharedPtr<FVariableListItem>& Item : Selected)
	{
		VariableListItems.Remove(Item);
	}
	VariableListView->RequestListRefresh();
	return FReply::Handled();
}

FReply SUECVarPresetPanel::OnRefreshValues()
{
	FUECVarPresetData Data;
	if (!GetCurrentEditorData(Data)) { return FReply::Handled(); }
	FUECVarPresetManager::Get().RefreshValuesFromConsole(Data);
	SetEditorFromData(Data);
	return FReply::Handled();
}

FReply SUECVarPresetPanel::OnPasteFromClipboard()
{
	// Typical source: multi-line selection from the output log after running console commands.
	FString ClipboardText;
	FPlatformApplicationMisc::ClipboardPaste(ClipboardText);
	if (ClipboardText.IsEmpty())
	{
		FMessageDialog::Open(EAppMsgType::Ok, LOCTEXT("ClipEmpty", "Clipboard is empty."));
		return FReply::Handled();
	}

	TArray<FUECVarPresetEntry> Parsed;
	FUECVarPresetManager::ParseConsoleCaptureText(ClipboardText, Parsed);
	if (Parsed.Num() == 0)
	{
		FMessageDialog::Open(EAppMsgType::Ok, LOCTEXT("ClipParseFail", "No CVar lines found in clipboard."));
		return FReply::Handled();
	}

	for (const FUECVarPresetEntry& Entry : Parsed)
	{
		VariableListItems.Add(MakeShared<FVariableListItem>(FVariableListItem{Entry.Name, Entry.Value}));
	}

	if (VariableListView.IsValid()) { VariableListView->RequestListRefresh(); }
	return FReply::Handled();
}

FReply SUECVarPresetPanel::OnExportConsoleVariablesIni()
{
	FUECVarPresetData Data;
	if (!GetCurrentEditorData(Data)) { return FReply::Handled(); }

	// Persisting to ConsoleVariables.ini affects the next editor/game launch — confirm explicitly.
	const EAppReturnType::Type Confirm = FMessageDialog::Open(EAppMsgType::YesNo, LOCTEXT(
		"IniWarn",
		"Export to ConsoleVariables.ini?\n\n"
		"CVars in [Startup] are applied on editor/game launch and persist on disk.\n"
		"Only export to Config/ConsoleVariables.ini if you intend permanent startup changes.\n\n"
		"Continue?"));

	if (Confirm != EAppReturnType::Yes) { return FReply::Handled(); }

	IDesktopPlatform* DesktopPlatform = FDesktopPlatformModule::Get();
	if (!DesktopPlatform) { return FReply::Handled(); }

	const void* ParentWindow = FSlateApplication::Get().FindBestParentWindowHandleForDialogs(nullptr);
	TArray<FString> OutFiles;
	const FString DefaultPath = FPaths::Combine(FPaths::ProjectConfigDir(), TEXT("ConsoleVariables.ini"));
	const bool bSaved = DesktopPlatform->SaveFileDialog(
		ParentWindow,
		TEXT("Export ConsoleVariables.ini"),
		FPaths::GetPath(DefaultPath),
		FPaths::GetCleanFilename(DefaultPath),
		TEXT("INI files (*.ini)|*.ini"),
		EFileDialogFlags::None,
		OutFiles);

	if (!bSaved || OutFiles.Num() == 0) { return FReply::Handled(); }

	FText Error;
	if (!FUECVarPresetManager::Get().AppendToConsoleVariablesIniFile(Data, OutFiles[0], Error))
	{
		FMessageDialog::Open(EAppMsgType::Ok, Error);
		return FReply::Handled();
	}

	FMessageDialog::Open(EAppMsgType::Ok,
		FText::Format(LOCTEXT("IniDone", "Appended preset to:\n{0}"), FText::FromString(OutFiles[0])));
	return FReply::Handled();
}

FReply SUECVarPresetPanel::OnAddSelectedToFavorites()
{
	if (!VariableListView.IsValid()) { return FReply::Handled(); }

	const TArray<TSharedPtr<FVariableListItem>> Selected = VariableListView->GetSelectedItems();
	if (Selected.Num() == 0)
	{
		FMessageDialog::Open(EAppMsgType::Ok, LOCTEXT("FavSelect", "Select one or more CVar rows to add to favorites."));
		return FReply::Handled();
	}

	FText Error;
	for (const TSharedPtr<FVariableListItem>& Item : Selected)
	{
		if (Item.IsValid() && !Item->Name.IsEmpty())
		{
			FUECVarPresetManager::Get().AddFavorite(Item->Name, FString(), Error);
		}
	}

	RefreshFavoritesBar();
	return FReply::Handled();
}

FReply SUECVarPresetPanel::OnFavoriteClicked(FString CVarName)
{
	// Add to the current preset, or refresh value if the CVar row already exists.
	FUECVarPresetEntry Entry;
	Entry.Name = CVarName;
	if (IConsoleVariable* CVar = IConsoleManager::Get().FindConsoleVariable(*CVarName))
	{
		Entry.Value = CVar->GetString();
	}

	for (const TSharedPtr<FVariableListItem>& Item : VariableListItems)
	{
		if (Item.IsValid() && Item->Name.Equals(CVarName, ESearchCase::IgnoreCase))
		{
			Item->Value = Entry.Value;
			if (VariableListView.IsValid()) { VariableListView->RequestListRefresh(); }
			return FReply::Handled();
		}
	}

	VariableListItems.Add(MakeShared<FVariableListItem>(FVariableListItem{Entry.Name, Entry.Value}));
	if (VariableListView.IsValid()) { VariableListView->RequestListRefresh(); }
	return FReply::Handled();
}

FReply SUECVarPresetPanel::OnImportPreset()
{
	IDesktopPlatform* DesktopPlatform = FDesktopPlatformModule::Get();
	if (!DesktopPlatform) { return FReply::Handled(); }

	const void* ParentWindow = FSlateApplication::Get().FindBestParentWindowHandleForDialogs(nullptr);
	TArray<FString> OutFiles;
	if (!DesktopPlatform->OpenFileDialog(ParentWindow, TEXT("Import CVar Preset JSON"), FPaths::ProjectDir(),
		TEXT(""), TEXT("JSON files (*.json)|*.json"), EFileDialogFlags::None, OutFiles)
		|| OutFiles.Num() == 0)
	{
		return FReply::Handled();
	}

	FUECVarPresetData Data;
	FText Error;
	if (!FUECVarPresetManager::Get().ImportPresetFromFile(OutFiles[0], Data, Error))
	{
		FMessageDialog::Open(EAppMsgType::Ok, Error);
		return FReply::Handled();
	}

	Data.PresetName = FUECVarPresetManager::Get().MakeUniquePresetName(Data.PresetName);
	if (!FUECVarPresetManager::Get().SavePreset(Data, Error))
	{
		FMessageDialog::Open(EAppMsgType::Ok, Error);
		return FReply::Handled();
	}

	SelectedPresetName = Data.PresetName;
	RefreshPresetList();
	SetEditorFromData(Data);
	return FReply::Handled();
}

FReply SUECVarPresetPanel::OnExportPreset()
{
	FUECVarPresetData Data;
	if (!GetCurrentEditorData(Data)) { return FReply::Handled(); }

	IDesktopPlatform* DesktopPlatform = FDesktopPlatformModule::Get();
	if (!DesktopPlatform) { return FReply::Handled(); }

	const void* ParentWindow = FSlateApplication::Get().FindBestParentWindowHandleForDialogs(nullptr);
	TArray<FString> OutFiles;
	if (!DesktopPlatform->SaveFileDialog(ParentWindow, TEXT("Export CVar Preset JSON"), FPaths::ProjectDir(),
		Data.PresetName + TEXT(".json"), TEXT("JSON files (*.json)|*.json"), EFileDialogFlags::None, OutFiles)
		|| OutFiles.Num() == 0)
	{
		return FReply::Handled();
	}

	FText Error;
	if (!FUECVarPresetManager::Get().ExportPresetToFile(Data, OutFiles[0], Error))
	{
		FMessageDialog::Open(EAppMsgType::Ok, Error);
	}
	return FReply::Handled();
}

#undef LOCTEXT_NAMESPACE
