// Copyright UECVarPreset Contributors. All Rights Reserved.

#include "UECVarPresetManager.h"

#include "HAL/FileManager.h"
#include "HAL/IConsoleManager.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"

#define LOCTEXT_NAMESPACE "UECVarPreset"

DEFINE_LOG_CATEGORY(LogUECVarPreset);

namespace UECVarPresetManagerPrivate
{
	/** Relative to FPaths::ProjectConfigDir(). */
	static const FString PresetsSubPath = TEXT("UECVarPreset/Presets");

	static FString GetUtcNowString()
	{
		return FDateTime::UtcNow().ToIso8601();
	}
}

FUECVarPresetManager& FUECVarPresetManager::Get()
{
	static FUECVarPresetManager Instance;
	return Instance;
}

// --- Paths -------------------------------------------------------------------

FString FUECVarPresetManager::GetConfigRootDirectory() const
{
	return FPaths::Combine(FPaths::ProjectConfigDir(), TEXT("UECVarPreset"));
}

FString FUECVarPresetManager::GetPresetsDirectory() const
{
	return FPaths::Combine(FPaths::ProjectConfigDir(), UECVarPresetManagerPrivate::PresetsSubPath);
}

FString FUECVarPresetManager::GetFavoritesFilePath() const
{
	return FPaths::Combine(GetConfigRootDirectory(), TEXT("Favorites.json"));
}

void FUECVarPresetManager::EnsurePresetsDirectoryExists() const
{
	IFileManager::Get().MakeDirectory(*GetConfigRootDirectory(), true);
	IFileManager::Get().MakeDirectory(*GetPresetsDirectory(), true);
}

FString FUECVarPresetManager::SanitizePresetName(const FString& Name) const
{
	// Preset names become file names; strip characters invalid on all supported platforms.
	FString Safe = Name.TrimStartAndEnd();
	Safe.ReplaceInline(TEXT("/"), TEXT("_"));
	Safe.ReplaceInline(TEXT("\\"), TEXT("_"));
	Safe.ReplaceInline(TEXT(":"), TEXT("_"));
	Safe.ReplaceInline(TEXT("*"), TEXT("_"));
	Safe.ReplaceInline(TEXT("?"), TEXT("_"));
	Safe.ReplaceInline(TEXT("\""), TEXT("_"));
	Safe.ReplaceInline(TEXT("<"), TEXT("_"));
	Safe.ReplaceInline(TEXT(">"), TEXT("_"));
	Safe.ReplaceInline(TEXT("|"), TEXT("_"));
	return Safe;
}

FString FUECVarPresetManager::GetPresetFilePath(const FString& PresetName) const
{
	const FString SafeName = SanitizePresetName(PresetName);
	return FPaths::Combine(GetPresetsDirectory(), SafeName + TEXT(".json"));
}

FString FUECVarPresetManager::MakeUniquePresetName(const FString& BaseName) const
{
	const FString SanitizedBase = SanitizePresetName(BaseName);
	if (SanitizedBase.IsEmpty())
	{
		return MakeUniquePresetName(TEXT("NewPreset"));
	}

	const TArray<FString> Existing = ListPresetNames();
	if (!Existing.Contains(SanitizedBase))
	{
		return SanitizedBase;
	}

	for (int32 Index = 2; Index < 10000; ++Index)
	{
		const FString Candidate = FString::Printf(TEXT("%s%d"), *SanitizedBase, Index);
		if (!Existing.Contains(Candidate))
		{
			return Candidate;
		}
	}

	// Extremely unlikely fallback if thousands of similarly named presets exist.
	return SanitizedBase + FGuid::NewGuid().ToString(EGuidFormats::Digits);
}

// --- Preset discovery --------------------------------------------------------

TArray<FString> FUECVarPresetManager::ListPresetNames() const
{
	TArray<FString> Names;
	const FString Dir = GetPresetsDirectory();
	if (!IFileManager::Get().DirectoryExists(*Dir))
	{
		return Names;
	}

	TArray<FString> Files;
	IFileManager::Get().FindFiles(Files, *FPaths::Combine(Dir, TEXT("*.json")), true, false);
	for (const FString& File : Files)
	{
		FString BaseName = FPaths::GetBaseFilename(File);
		Names.Add(MoveTemp(BaseName));
	}
	Names.Sort();
	return Names;
}

// --- JSON (schema version 1) -------------------------------------------------

bool FUECVarPresetManager::SerializeToJson(const FUECVarPresetData& Data, FString& OutJson, FText& OutError) const
{
	const TSharedRef<FJsonObject> Root = MakeShared<FJsonObject>();
	Root->SetNumberField(TEXT("SchemaVersion"), Data.SchemaVersion);
	Root->SetStringField(TEXT("PresetName"), Data.PresetName);
	Root->SetStringField(TEXT("Description"), Data.Description);
	Root->SetStringField(TEXT("CreatedUtc"), Data.CreatedUtc);
	// Optional Category/Tags — omitted when empty to keep older JSON files compact.
	if (!Data.Category.IsEmpty())
	{
		Root->SetStringField(TEXT("Category"), Data.Category);
	}

	if (Data.Tags.Num() > 0)
	{
		TArray<TSharedPtr<FJsonValue>> TagArray;
		TagArray.Reserve(Data.Tags.Num());
		for (const FString& Tag : Data.Tags)
		{
			TagArray.Add(MakeShared<FJsonValueString>(Tag));
		}
		Root->SetArrayField(TEXT("Tags"), TagArray);
	}

	TArray<TSharedPtr<FJsonValue>> VarArray;
	VarArray.Reserve(Data.Variables.Num());
	for (const FUECVarPresetEntry& Entry : Data.Variables)
	{
		const TSharedRef<FJsonObject> VarObj = MakeShared<FJsonObject>();
		VarObj->SetStringField(TEXT("Name"), Entry.Name);
		VarObj->SetStringField(TEXT("Value"), Entry.Value);
		VarArray.Add(MakeShared<FJsonValueObject>(VarObj));
	}
	Root->SetArrayField(TEXT("Variables"), VarArray);

	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&OutJson);
	if (!FJsonSerializer::Serialize(Root, Writer))
	{
		OutError = LOCTEXT("Err_SerializeJson", "Failed to serialize JSON.");
		return false;
	}
	return true;
}

bool FUECVarPresetManager::DeserializeFromJson(const FString& Json, FUECVarPresetData& OutData, FText& OutError) const
{
	TSharedPtr<FJsonObject> Root;
	const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(Json);
	if (!FJsonSerializer::Deserialize(Reader, Root) || !Root.IsValid())
	{
		OutError = LOCTEXT("Err_InvalidJson", "Invalid JSON.");
		return false;
	}

	double SchemaVersion = 0;
	if (!Root->TryGetNumberField(TEXT("SchemaVersion"), SchemaVersion) || static_cast<int32>(SchemaVersion) != 1)
	{
		OutError = LOCTEXT("Err_UnsupportedSchema", "Unsupported or missing SchemaVersion (expected 1).");
		return false;
	}

	OutData.SchemaVersion = 1;
	Root->TryGetStringField(TEXT("PresetName"), OutData.PresetName);
	Root->TryGetStringField(TEXT("Description"), OutData.Description);
	Root->TryGetStringField(TEXT("CreatedUtc"), OutData.CreatedUtc);
	Root->TryGetStringField(TEXT("Category"), OutData.Category);
	OutData.Tags.Reset();

	const TArray<TSharedPtr<FJsonValue>>* TagArray = nullptr;
	if (Root->TryGetArrayField(TEXT("Tags"), TagArray))
	{
		for (const TSharedPtr<FJsonValue>& TagValue : *TagArray)
		{
			const FString Tag = TagValue->AsString().TrimStartAndEnd();
			if (!Tag.IsEmpty())
			{
				OutData.Tags.Add(Tag);
			}
		}
	}

	OutData.Variables.Reset();

	const TArray<TSharedPtr<FJsonValue>>* VarArray = nullptr;
	if (Root->TryGetArrayField(TEXT("Variables"), VarArray))
	{
		for (const TSharedPtr<FJsonValue>& Value : *VarArray)
		{
			const TSharedPtr<FJsonObject> VarObj = Value->AsObject();
			if (!VarObj.IsValid())
			{
				continue;
			}

			FUECVarPresetEntry Entry;
			VarObj->TryGetStringField(TEXT("Name"), Entry.Name);
			VarObj->TryGetStringField(TEXT("Value"), Entry.Value);
			if (!Entry.Name.IsEmpty())
			{
				OutData.Variables.Add(MoveTemp(Entry));
			}
		}
	}

	if (OutData.PresetName.IsEmpty())
	{
		OutError = LOCTEXT("Err_PresetNameRequired", "PresetName is required.");
		return false;
	}

	return true;
}

bool FUECVarPresetManager::PopulateSummaryFromData(const FUECVarPresetData& Data, FUECVarPresetSummary& OutSummary) const
{
	OutSummary.PresetName = Data.PresetName;
	OutSummary.Description = Data.Description;
	OutSummary.Category = Data.Category;
	OutSummary.Tags = Data.Tags;
	return true;
}

// --- Preset CRUD -------------------------------------------------------------

bool FUECVarPresetManager::LoadPresetSummary(const FString& PresetName, FUECVarPresetSummary& OutSummary, FText& OutError) const
{
	FUECVarPresetData Data;
	if (!LoadPreset(PresetName, Data, OutError))
	{
		return false;
	}

	return PopulateSummaryFromData(Data, OutSummary);
}

bool FUECVarPresetManager::LoadPreset(const FString& PresetName, FUECVarPresetData& OutData, FText& OutError) const
{
	const FString Path = GetPresetFilePath(PresetName);
	FString Json;
	if (!FFileHelper::LoadFileToString(Json, *Path))
	{
		OutError = FText::Format(
			LOCTEXT("Err_CouldNotReadPreset", "Could not read preset file: {Path}"),
			FText::FromString(Path));
		return false;
	}

	if (!DeserializeFromJson(Json, OutData, OutError))
	{
		return false;
	}

	OutData.PresetName = SanitizePresetName(OutData.PresetName);
	return true;
}

bool FUECVarPresetManager::SavePreset(const FUECVarPresetData& Data, FText& OutError, const FString& ReplacePreviousFileName)
{
	if (Data.PresetName.IsEmpty())
	{
		OutError = LOCTEXT("Err_PresetNameEmpty", "Preset name is empty.");
		return false;
	}

	EnsurePresetsDirectoryExists();

	FUECVarPresetData ToSave = Data;
	ToSave.SchemaVersion = 1;
	ToSave.PresetName = SanitizePresetName(ToSave.PresetName);
	if (ToSave.CreatedUtc.IsEmpty())
	{
		ToSave.CreatedUtc = UECVarPresetManagerPrivate::GetUtcNowString();
	}

	FString Json;
	if (!SerializeToJson(ToSave, Json, OutError))
	{
		return false;
	}

	const FString Path = GetPresetFilePath(ToSave.PresetName);
	if (!FFileHelper::SaveStringToFile(Json, *Path))
	{
		OutError = FText::Format(
			LOCTEXT("Err_CouldNotWritePreset", "Could not write preset file: {Path}"),
			FText::FromString(Path));
		return false;
	}

	if (!ReplacePreviousFileName.IsEmpty())
	{
		const FString SanitizedPrevious = SanitizePresetName(ReplacePreviousFileName);
		if (!SanitizedPrevious.IsEmpty() && !SanitizedPrevious.Equals(ToSave.PresetName, ESearchCase::CaseSensitive))
		{
			FText DeleteError;
			DeletePreset(SanitizedPrevious, DeleteError);
		}
	}

	return true;
}

bool FUECVarPresetManager::DeletePreset(const FString& PresetName, FText& OutError) const
{
	const FString Path = GetPresetFilePath(PresetName);
	if (!IFileManager::Get().FileExists(*Path))
	{
		OutError = LOCTEXT("Err_PresetFileNotExist", "Preset file does not exist.");
		return false;
	}

	if (!IFileManager::Get().Delete(*Path))
	{
		OutError = FText::Format(
			LOCTEXT("Err_CouldNotDelete", "Could not delete: {Path}"),
			FText::FromString(Path));
		return false;
	}

	return true;
}

bool FUECVarPresetManager::DuplicatePreset(const FString& SourceName, const FString& NewName, FText& OutError)
{
	FUECVarPresetData Data;
	if (!LoadPreset(SourceName, Data, OutError))
	{
		return false;
	}

	Data.PresetName = SanitizePresetName(NewName);
	Data.CreatedUtc = UECVarPresetManagerPrivate::GetUtcNowString();
	return SavePreset(Data, OutError);
}

bool FUECVarPresetManager::RenamePreset(const FString& OldName, const FString& NewName, FText& OutError)
{
	const FString SanitizedNew = SanitizePresetName(NewName);
	if (SanitizedNew.IsEmpty())
	{
		OutError = LOCTEXT("Err_NewPresetNameEmpty", "New preset name is empty.");
		return false;
	}

	FUECVarPresetData Data;
	if (!LoadPreset(OldName, Data, OutError))
	{
		return false;
	}

	// Rename is implemented as delete + write under the new file name.
	if (!DeletePreset(OldName, OutError))
	{
		return false;
	}

	Data.PresetName = SanitizedNew;
	Data.CreatedUtc = UECVarPresetManagerPrivate::GetUtcNowString();
	return SavePreset(Data, OutError);
}

bool FUECVarPresetManager::ExportPresetToFile(const FUECVarPresetData& Data, const FString& FilePath, FText& OutError) const
{
	FString Json;
	if (!SerializeToJson(Data, Json, OutError))
	{
		return false;
	}

	if (!FFileHelper::SaveStringToFile(Json, *FilePath))
	{
		OutError = FText::Format(
			LOCTEXT("Err_CouldNotWrite", "Could not write: {Path}"),
			FText::FromString(FilePath));
		return false;
	}

	return true;
}

bool FUECVarPresetManager::ImportPresetFromFile(const FString& FilePath, FUECVarPresetData& OutData, FText& OutError) const
{
	FString Json;
	if (!FFileHelper::LoadFileToString(Json, *FilePath))
	{
		OutError = FText::Format(
			LOCTEXT("Err_CouldNotRead", "Could not read: {Path}"),
			FText::FromString(FilePath));
		return false;
	}

	return DeserializeFromJson(Json, OutData, OutError);
}

// --- Console -----------------------------------------------------------------

int32 FUECVarPresetManager::ApplyPreset(const FUECVarPresetData& Data) const
{
	int32 AppliedCount = 0;
	IConsoleManager& ConsoleManager = IConsoleManager::Get();

	for (const FUECVarPresetEntry& Entry : Data.Variables)
	{
		if (Entry.Name.IsEmpty())
		{
			continue;
		}

		IConsoleVariable* CVar = ConsoleManager.FindConsoleVariable(*Entry.Name);
		if (!CVar)
		{
			UE_LOG(LogUECVarPreset, Warning, TEXT("CVar not found, skipped: %s"), *Entry.Name);
			continue;
		}

		// ECVF_SetByCode matches values set from the editor console (non-cheated when possible).
		CVar->Set(*Entry.Value, ECVF_SetByCode);
		++AppliedCount;
	}

	return AppliedCount;
}

void FUECVarPresetManager::RefreshValuesFromConsole(FUECVarPresetData& InOutData) const
{
	IConsoleManager& ConsoleManager = IConsoleManager::Get();
	for (FUECVarPresetEntry& Entry : InOutData.Variables)
	{
		if (Entry.Name.IsEmpty())
		{
			continue;
		}

		if (IConsoleVariable* CVar = ConsoleManager.FindConsoleVariable(*Entry.Name))
		{
			Entry.Value = CVar->GetString();
		}
	}
}

TArray<FString> FUECVarPresetManager::ParseCommaSeparatedTags(const FString& TagString)
{
	TArray<FString> Tags;
	TagString.ParseIntoArray(Tags, TEXT(","), true);
	for (FString& Tag : Tags)
	{
		Tag = Tag.TrimStartAndEnd();
	}
	Tags.RemoveAll([](const FString& Tag) { return Tag.IsEmpty(); });
	return Tags;
}

FString FUECVarPresetManager::JoinTagsAsCommaSeparated(const TArray<FString>& Tags)
{
	return FString::Join(Tags, TEXT(", "));
}

TArray<FString> FUECVarPresetManager::ListUniqueCategories(const TArray<FUECVarPresetSummary>& Summaries) const
{
	TSet<FString> UniqueCategories;
	for (const FUECVarPresetSummary& Summary : Summaries)
	{
		const FString Trimmed = Summary.Category.TrimStartAndEnd();
		if (!Trimmed.IsEmpty())
		{
			UniqueCategories.Add(Trimmed);
		}
	}

	TArray<FString> Categories = UniqueCategories.Array();
	Categories.Sort();
	return Categories;
}

// --- ConsoleVariables.ini export ---------------------------------------------

bool FUECVarPresetManager::BuildConsoleVariablesIniContent(const FUECVarPresetData& Data, FString& OutContent, FText& OutError) const
{
	if (Data.Variables.Num() == 0)
	{
		OutError = LOCTEXT("Err_NoVariablesToExport", "Preset has no variables to export.");
		return false;
	}

	OutContent.Reset();
	OutContent += FString::Printf(
		TEXT("; Exported by UECVarPreset — preset \"%s\"\r\n"),
		*Data.PresetName);
	if (!Data.Description.IsEmpty())
	{
		OutContent += FString::Printf(TEXT("; %s\r\n"), *Data.Description);
	}
	// CVars in [Startup] are applied on editor/game launch — see Engine Config/ConsoleVariables.ini.
	OutContent += TEXT("[Startup]\r\n");

	for (const FUECVarPresetEntry& Entry : Data.Variables)
	{
		if (Entry.Name.IsEmpty())
		{
			continue;
		}
		OutContent += FString::Printf(TEXT("%s=%s\r\n"), *Entry.Name, *Entry.Value);
	}

	return true;
}

bool FUECVarPresetManager::AppendToConsoleVariablesIniFile(const FUECVarPresetData& Data, const FString& FilePath, FText& OutError) const
{
	FString Block;
	if (!BuildConsoleVariablesIniContent(Data, Block, OutError))
	{
		return false;
	}

	FString Existing;
	if (FPaths::FileExists(FilePath))
	{
		FFileHelper::LoadFileToString(Existing, *FilePath);
	}

	if (!Existing.IsEmpty() && !Existing.EndsWith(TEXT("\n")))
	{
		Existing += TEXT("\r\n");
	}

	Existing += TEXT("\r\n");
	Existing += Block;

	if (!FFileHelper::SaveStringToFile(Existing, *FilePath))
	{
		OutError = FText::Format(
			LOCTEXT("Err_CouldNotWriteIni", "Could not write: {Path}"),
			FText::FromString(FilePath));
		return false;
	}

	return true;
}

// --- Favorites ---------------------------------------------------------------

bool FUECVarPresetManager::LoadFavorites(FUECVarFavoritesData& OutData, FText& OutError) const
{
	OutData = FUECVarFavoritesData();
	const FString Path = GetFavoritesFilePath();
	if (!FPaths::FileExists(Path))
	{
		// Missing file is valid — favorites are optional.
		return true;
	}

	FString Json;
	if (!FFileHelper::LoadFileToString(Json, *Path))
	{
		OutError = FText::Format(
			LOCTEXT("Err_CouldNotReadFavorites", "Could not read favorites: {Path}"),
			FText::FromString(Path));
		return false;
	}

	TSharedPtr<FJsonObject> Root;
	const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(Json);
	if (!FJsonSerializer::Deserialize(Reader, Root) || !Root.IsValid())
	{
		OutError = LOCTEXT("Err_InvalidFavoritesJson", "Invalid favorites JSON.");
		return false;
	}

	double SchemaVersion = 0;
	Root->TryGetNumberField(TEXT("SchemaVersion"), SchemaVersion);
	OutData.SchemaVersion = 1;

	const TArray<TSharedPtr<FJsonValue>>* FavArray = nullptr;
	if (Root->TryGetArrayField(TEXT("Favorites"), FavArray))
	{
		for (const TSharedPtr<FJsonValue>& Value : *FavArray)
		{
			const TSharedPtr<FJsonObject> Obj = Value->AsObject();
			if (!Obj.IsValid())
			{
				continue;
			}

			FUECVarFavoriteEntry Entry;
			Obj->TryGetStringField(TEXT("Name"), Entry.Name);
			Obj->TryGetStringField(TEXT("Note"), Entry.Note);
			Entry.Name = Entry.Name.TrimStartAndEnd();
			if (!Entry.Name.IsEmpty())
			{
				OutData.Favorites.Add(MoveTemp(Entry));
			}
		}
	}

	return true;
}

bool FUECVarPresetManager::SaveFavorites(const FUECVarFavoritesData& Data, FText& OutError)
{
	EnsurePresetsDirectoryExists();

	const TSharedRef<FJsonObject> Root = MakeShared<FJsonObject>();
	Root->SetNumberField(TEXT("SchemaVersion"), 1);

	TArray<TSharedPtr<FJsonValue>> FavArray;
	for (const FUECVarFavoriteEntry& Entry : Data.Favorites)
	{
		const TSharedRef<FJsonObject> Obj = MakeShared<FJsonObject>();
		Obj->SetStringField(TEXT("Name"), Entry.Name);
		if (!Entry.Note.IsEmpty())
		{
			Obj->SetStringField(TEXT("Note"), Entry.Note);
		}
		FavArray.Add(MakeShared<FJsonValueObject>(Obj));
	}
	Root->SetArrayField(TEXT("Favorites"), FavArray);

	FString Json;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&Json);
	if (!FJsonSerializer::Serialize(Root, Writer))
	{
		OutError = LOCTEXT("Err_SerializeFavorites", "Failed to serialize favorites.");
		return false;
	}

	if (!FFileHelper::SaveStringToFile(Json, *GetFavoritesFilePath()))
	{
		OutError = LOCTEXT("Err_CouldNotWriteFavorites", "Could not write Favorites.json.");
		return false;
	}

	return true;
}

bool FUECVarPresetManager::AddFavorite(const FString& CVarName, const FString& Note, FText& OutError)
{
	const FString TrimmedName = CVarName.TrimStartAndEnd();
	if (TrimmedName.IsEmpty())
	{
		OutError = LOCTEXT("Err_CVarNameEmpty", "CVar name is empty.");
		return false;
	}

	FUECVarFavoritesData Data;
	if (!LoadFavorites(Data, OutError))
	{
		return false;
	}

	for (const FUECVarFavoriteEntry& Entry : Data.Favorites)
	{
		if (Entry.Name.Equals(TrimmedName, ESearchCase::IgnoreCase))
		{
			return true; // Idempotent add.
		}
	}

	FUECVarFavoriteEntry NewEntry;
	NewEntry.Name = TrimmedName;
	NewEntry.Note = Note;
	Data.Favorites.Add(MoveTemp(NewEntry));
	return SaveFavorites(Data, OutError);
}

bool FUECVarPresetManager::RemoveFavorite(const FString& CVarName, FText& OutError)
{
	FUECVarFavoritesData Data;
	if (!LoadFavorites(Data, OutError))
	{
		return false;
	}

	const int32 Removed = Data.Favorites.RemoveAll([&CVarName](const FUECVarFavoriteEntry& Entry)
	{
		return Entry.Name.Equals(CVarName, ESearchCase::IgnoreCase);
	});

	if (Removed == 0)
	{
		return true;
	}

	return SaveFavorites(Data, OutError);
}

// --- Clipboard / log parsing -------------------------------------------------

void FUECVarPresetManager::ParseConsoleCaptureText(const FString& Text, TArray<FUECVarPresetEntry>& OutEntries)
{
	TArray<FString> Lines;
	Text.ParseIntoArrayLines(Lines, false);

	for (FString Line : Lines)
	{
		Line.TrimStartAndEndInline();
		// Skip comments and ini section headers.
		if (Line.IsEmpty() || Line.StartsWith(TEXT(";")) || Line.StartsWith(TEXT("#")))
		{
			continue;
		}

		if (Line.StartsWith(TEXT("[")) && Line.EndsWith(TEXT("]")))
		{
			continue;
		}

		FString Name;
		FString Value;
		// Console accepts both "cvar value" and "cvar=value" forms.
		if (Line.Split(TEXT("="), &Name, &Value))
		{
			Name.TrimStartAndEndInline();
			Value.TrimStartAndEndInline();
		}
		else if (Line.Split(TEXT(" "), &Name, &Value))
		{
			Name.TrimStartAndEndInline();
			Value.TrimStartAndEndInline();
		}
		else
		{
			continue;
		}

		if (Name.IsEmpty())
		{
			continue;
		}

		FUECVarPresetEntry Entry;
		Entry.Name = MoveTemp(Name);
		Entry.Value = MoveTemp(Value);
		OutEntries.Add(MoveTemp(Entry));
	}
}

#undef LOCTEXT_NAMESPACE
