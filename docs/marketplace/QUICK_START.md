# UECVarPreset — Quick Start

> Estimated time: **2 minutes**

---

## 1. Enable the plugin

1. Open your Unreal project.
2. Go to **Edit → Plugins**.
3. Search for **UECVarPreset**.
4. Enable the plugin and restart the editor when prompted.

---

## 2. Open the preset panel

- Open the editor tab: **Window → CVar Presets** (registered under **Tools**).

---

## 3. Capture your current CVars

**Option A — From the console (recommended for first preset)**

1. Set the CVars you need in the editor console, for example:
   ```
   r.Nanite 0
   r.ShaderDevelopmentMode 1
   ```
2. In the UECVarPreset panel, click **Paste Clipboard** (after copying console output) or **Add CVar** to add rows manually.
3. Click **New** to create a preset, or edit the **Name** field and click **Save** (no success dialog — errors only).

**Option B — Manual entry**

1. Click **Add CVar**.
2. Enter CVar name and value.
3. Enter a **Name** and click **Save**.

Presets are stored under:

```
YourProject/Config/UECVarPreset/Presets/<PresetName>.json
```

Commit this folder to source control so your team shares the same presets.

---

## 4. Apply a preset

1. Select a preset in the left list.
2. Click **Apply**.
3. Changed CVars take effect immediately in the editor (same as typing in the console).

> CVars that do not exist in your engine build are skipped with a warning in the Output Log.

---

## 5. Category, tags, and filters

| Field | Purpose |
|-------|---------|
| **Category** | Group presets (e.g. `Rendering`, `Network`) |
| **Tags** | Comma-separated labels for search |
| **Category filter** | Left panel — exact match, empty = all |
| **Search** | Matches name, description, category, and tags |

## 6. Favorites

1. Select CVar row(s) in the preset editor.
2. Click **★ Favorite** — stored in `Config/UECVarPreset/Favorites.json`.
3. Click a favorite button to add that CVar (with live value) to the current preset.

## 7. Paste from clipboard

Copy lines from the output log, e.g.:

```
r.Nanite 0
r.ShaderDevelopmentMode=1
```

Click **Paste Clipboard** to append them to the current preset.

## 8. Export to ConsoleVariables.ini

1. Click **Export .ini**.
2. Confirm the warning (startup persistence).
3. Choose `Config/ConsoleVariables.ini` or another path — preset CVars are **appended** under `[Startup]`.

## 9. Export / import JSON (share with others)

| Action | Steps |
|--------|--------|
| **Export** | Select preset → **Export to JSON** → choose file path |
| **Import** | **Import from JSON** → select file → preset appears in the list |

Share the JSON file via email, Slack, or Git.

---

## Example preset JSON

```json
{
  "SchemaVersion": 1,
  "PresetName": "NaniteDebug",
  "Description": "Disable Nanite for mesh debugging",
  "Variables": [
    { "Name": "r.Nanite", "Value": "0" }
  ]
}
```

---

## Troubleshooting

| Issue | Solution |
|-------|----------|
| Panel does not appear | Confirm plugin is enabled; restart editor |
| CVar not applied | Check spelling; some CVars are read-only or cook-time only |
| Preset missing after restart | Ensure files exist under `Config/UECVarPreset/Presets/` |

---

## Support

https://github.com/HoppyPoppy/UECVarPreset/issues
