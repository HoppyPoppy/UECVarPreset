# UECVarPreset — Support

---

## Contact

| Channel |
|---------|
| **GitHub Issues:** https://github.com/HoppyPoppy/UECVarPreset/issues |

For bug reports and feature requests, use GitHub Issues. This project is distributed on GitHub only (not on Fab).

Please include:

- Unreal Engine version (e.g. 5.7.0)
- Operating system (e.g. Windows 11)
- Plugin version (see `CHANGELOG.md` or About box)
- Steps to reproduce
- Relevant log excerpts from **Output Log** (Window → Developer Tools → Output Log)

---

## Response time

We aim to respond within **3 business days**. Initial v1.0 support is best-effort.

---

## FAQ

### Does this plugin affect packaged builds?

No. UECVarPreset is an **editor-only** module. It is not loaded in shipping game builds.

### Can I use presets in PIE only?

v1.0 applies CVars in the editor context (including PIE session while the editor is running). Dedicated PIE-only presets are planned as a separate product (PIE Preset Manager).

### Where are presets stored?

By default: `{YourProject}/Config/UECVarPreset/Presets/*.json`

### Can I edit JSON by hand?

Yes. Use `SchemaVersion: 1` and the format documented in `QUICK_START.md`.

### Mac support?

The plugin is intended to compile on Mac editors, but v1.0 was primarily tested on Windows. Report platform-specific issues with your macOS version.

---

## Bug reports

1. Check [CHANGELOG.md](./CHANGELOG.md) for known fixes in newer versions.
2. Open a GitHub Issue at https://github.com/HoppyPoppy/UECVarPreset/issues with reproduction steps.
3. Attach a sample preset JSON if the issue is preset-related.

---

## Feature requests

We welcome feedback for v1.1 (tags, ini export, PIE integration). Open a GitHub Issue with label `enhancement` (or title prefix `[Feature]`).
