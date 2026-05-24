# UECVarPreset

[![Release](https://img.shields.io/github/v/release/HoppyPoppy/UECVarPreset)](https://github.com/HoppyPoppy/UECVarPreset/releases)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![UE](https://img.shields.io/badge/Unreal-5.7-0E1128?logo=unrealengine)](https://www.unrealengine.com/)

**CVar Preset Manager** — Unreal Editor plugin for UE **5.7**

Save, organize, and apply console variable (CVar) presets in the editor. **Editor-only** — no runtime impact on packaged builds.

## Features (v1.0.0)

- Named presets (create, duplicate, rename, delete, save)
- One-click apply via `IConsoleManager`
- JSON import/export for team sharing
- Category, tags, search and category filters
- Favorites bar, clipboard paste, `ConsoleVariables.ini` append export
- **Japanese UI** when the editor language is `ja` — see [docs/LOCALIZATION.md](docs/LOCALIZATION.md)

## Distribution

**GitHub only** — free, [MIT](LICENSE) open source. Not on Fab or Epic Marketplace.

| Item | Value |
|------|-------|
| UE version | **5.7** (`EngineVersion` 5.7.0 in `.uplugin`) |
| Primary testing | **Windows Editor** (verified) |
| Mac Editor | Intended to compile; **not verified** on macOS for v1.0.0 |
| UI languages | English (native), Japanese (`ja`) |

## Install

```bash
cd YourProject/Plugins
git clone https://github.com/HoppyPoppy/UECVarPreset.git
```

Enable **UECVarPreset** in **Edit → Plugins**, restart the editor, then open **Window → CVar Presets** (under **Tools**).

See [docs/marketplace/QUICK_START.md](docs/marketplace/QUICK_START.md) for a short walkthrough.

## Project data

Presets and favorites are stored under:

```
YourProject/Config/UECVarPreset/
  Presets/*.json
  Favorites.json
```

Commit this folder to source control to share presets with your team.

## Save behavior

- **Save** writes the current preset to disk **without** a success dialog (errors only).
- Changing the **Name** field and clicking **Save** updates the JSON file and removes the previous file name when it differs.
- Use **Rename** for an explicit rename (delete old file + write new).

## Documentation

| File | Purpose |
|------|---------|
| [docs/00_TARGET_DECISION.md](docs/00_TARGET_DECISION.md) | Target decision (B-1) |
| [docs/01_V1_SCOPE.md](docs/01_V1_SCOPE.md) | v1.0 scope |
| [docs/DISTRIBUTION_STRATEGY.md](docs/DISTRIBUTION_STRATEGY.md) | GitHub distribution |
| [docs/LOCALIZATION.md](docs/LOCALIZATION.md) | Editor language / GatherText |
| [docs/GITHUB_RELEASE_CHECKLIST.md](docs/GITHUB_RELEASE_CHECKLIST.md) | Release checklist |

## Local build (optional)

```bat
cd YourProject
"C:\Engine\Launcher\UE_5.7\Engine\Build\BatchFiles\Build.bat" YourProjectEditor Win64 Development -Project=YourProject.uproject
```

## Release status

**v1.0.0** — [published on GitHub](https://github.com/HoppyPoppy/UECVarPreset/releases/tag/v1.0.0). Windows Editor QA: [QA_SMOKE_TEST.md](docs/QA_SMOKE_TEST.md).

## License

MIT — see [LICENSE](LICENSE). Copyright © 2026 Ken.Kuwano.

## Contributing

Bug reports and feature requests: [GitHub Issues](https://github.com/HoppyPoppy/UECVarPreset/issues). Pull requests welcome.

## Support

GitHub Issues: https://github.com/HoppyPoppy/UECVarPreset/issues
