# UECVarPreset — Product Page (Fab Listing Draft)

> **⚠️ アーカイブ — Fab では公開しません。** GitHub README を正とします。  
> 以下は将来用のドラフトです。

> Copy-paste source for Fab product description. Replace `{{...}}` placeholders before submission.

---

## Title

**UECVarPreset — CVar Preset Manager for Unreal Editor**

---

## Short Description (〜180 characters)

Save, organize, and apply console variable presets in the Unreal Editor. Share JSON presets with your team via source control.

---

## Long Description

### Overview

**UECVarPreset** is an editor-only productivity plugin for Unreal Engine 5.7. It lets you capture the console variables (CVars) you use every day for debugging, profiling, and rendering experiments—and reapply them with one click.

Stop copying CVar lines from chat or editing `ConsoleVariables.ini` by hand. Create named presets, export them as JSON, and commit them to your project so the whole team uses the same debug settings.

### Key Features

- **Named presets** — Save a set of CVar name/value pairs under a memorable name (e.g. `NaniteOff`, `ShaderDebug`, `NetProfile`).
- **One-click apply** — Restore an entire preset instantly in the editor.
- **Project-local storage** — Presets live under your project's `Config/UECVarPreset/` folder (team-friendly).
- **JSON export / import** — Share presets outside the engine or across machines.
- **Editor-only** — No runtime module. Zero impact on packaged builds.

### Who Is This For?

- Programmers toggling `r.*` and profiling CVars daily
- Technical artists running rendering experiments
- Teams that want consistent debug setups across machines

### Requirements

- Unreal Engine **5.7**
- **Windows** editor (primary tested platform)
- Editor-only plugin (not loaded in standalone game builds)

### Installation

**From GitHub (available now)**

```bash
cd YourProject/Plugins
git clone https://github.com/HoppyPoppy/UECVarPreset.git
```

**From Fab (when listed)**

1. Download and install from Fab into your engine or project.

**Both paths**

1. Enable **UECVarPreset** in **Edit → Plugins**.
2. Restart the editor.
3. Open **Window → UECVarPreset**.

See `QUICK_START.md` for a 2-minute walkthrough.

### Support

GitHub Issues: https://github.com/HoppyPoppy/UECVarPreset/issues  
Email (optional): — use GitHub Issues  
Response target: within 3 business days (best effort).

---

## What's Included

- UECVarPreset editor module (source)
- Quick Start PDF / Markdown
- Sample preset JSON files (optional)

---

## Technical Details

| Item | Value |
|------|-------|
| Plugin type | Editor |
| Platforms | Win64 (editor) |
| UE versions | 5.7 |
| Dependencies | Engine modules only (no third-party) |

---

## Screenshots (captions for Fab upload)

1. **Main panel** — Preset list and CVar table  
2. **Apply preset** — Before/after console output (optional)  
3. **Export dialog** — JSON file save  
4. **Project folder** — `Config/UECVarPreset/Presets/` in Content Browser or Explorer  
5. **Plugins window** — UECVarPreset enabled  

---

## Version History

See `CHANGELOG.md`.

---

## Legal

Distributed under Fab / Epic standard end-user license terms.  
Copyright © 2026 Ken.Kuwano. MIT License (see LICENSE).
