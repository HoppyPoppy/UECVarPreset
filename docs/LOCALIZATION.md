# Localization (Editor Language / エディタ言語)

UECVarPreset follows the standard Unreal Editor localization pipeline. UI strings use `LOCTEXT` in namespace **`UECVarPreset`**. When the editor UI culture is **Japanese (`ja`)**, translated text is loaded from compiled `.locres` files.

## Shipped files

```
Content/Localization/UECVarPreset/
  en/UECVarPreset.locres   (native)
  ja/UECVarPreset.locres   (Japanese)
  ja/UECVarPreset.po       (editable source for translators)
```

## How to switch language in the editor

1. **Edit → Editor Preferences → General → Region & Language**
2. Set **Editor Language** to **日本語 (Japanese)**
3. Restart the editor when prompted

The **CVar Presets** tab title, buttons, dialogs, and hints should appear in Japanese.

## Rebuild localization (developers)

From a project that contains this plugin at `Plugins/UECVarPreset`:

```bat
Scripts\BuildLocalization.bat
```

Or manually (paths relative to project directory):

```bat
UnrealEditor-Cmd.exe YourProject.uproject -run=GatherText ^
  -config="Plugins/UECVarPreset/Config/Localization/UECVarPreset.ini" ^
  -unattended -nopause -NullRHI
```

After editing `ja/UECVarPreset.po`, run the script again to regenerate `.locres`.

## Adding another language

1. Add `CulturesToGenerate=xx` in [Config/Localization/UECVarPreset.ini](../Config/Localization/UECVarPreset.ini)
2. Copy `ja/UECVarPreset.po` to `xx/UECVarPreset.po` and translate `msgstr` entries
3. Run `BuildLocalization.bat`

## Notes

- Preset **names**, CVar **values**, categories, and tags stored in JSON are **user data** — they are not localized.
- Manager **error dialogs** use the same `LOCTEXT` namespace (`UECVarPreset`) as the panel UI, so they follow the editor language when `.locres` is up to date.
- After adding or changing `LOCTEXT` in `UECVarPresetManager.cpp`, run `Scripts\BuildLocalization.bat` and commit updated `.po` / `.locres` files.
