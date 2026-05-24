# Changelog

All notable changes to **UECVarPreset** are documented in this file.

Format based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/).

---

## [Unreleased]

---

## [1.0.0] - 2026-05-24

First public release (GitHub).

### Added

- Editor tool panel for CVar preset management (**Window → CVar Presets**)
- Save, duplicate, rename, delete named presets
- One-click apply via `IConsoleManager`
- Project-local storage under `Config/UECVarPreset/Presets/` (JSON SchemaVersion 1)
- JSON export and import
- **Category** and **Tags** on presets (optional JSON fields)
- Category filter and text search (name, description, tags)
- **Favorites** bar — `Config/UECVarPreset/Favorites.json`
- **Paste Clipboard** — import console log lines (`r.Foo=1`, `r.Foo 1`, …)
- **Export .ini** — append to `ConsoleVariables.ini` `[Startup]` with confirmation dialog
- **Editor localization** — English (native) and Japanese (`ja`) via editor language settings
- Graceful skip for unknown CVar names (warning in Output Log)

### Notes

- Editor-only plugin (no runtime module)
- Unreal Engine **5.7**, Windows Editor (primary tested platform)

---

## Template for future releases

```markdown
## [1.0.1] - YYYY-MM-DD

### Fixed
- ...

### Changed
- ...
```
