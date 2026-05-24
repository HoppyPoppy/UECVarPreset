# Fab Submission Checklist — UECVarPreset

> **⚠️ 使用しない（アーカイブ）**  
> 現方針では **Fab / Marketplace に公開しません**。将来方針が変わった場合のみ参照してください。

> 公開作業は [GITHUB_RELEASE_CHECKLIST.md](../GITHUB_RELEASE_CHECKLIST.md) を使用すること。

---

## Product readiness

- [ ] Plugin compiles on UE 5.7 Win Editor
- [ ] All v1.0 Must features in [01_V1_SCOPE.md](../01_V1_SCOPE.md) implemented
- [ ] No crashes when applying preset with invalid CVar names
- [ ] Empty project smoke test passed
- [ ] Sample project / Third Person smoke test passed

---

## Plugin metadata (`.uplugin`)

- [ ] `FriendlyName`: UECVarPreset
- [ ] `VersionName`: 1.0.0
- [ ] `EngineVersion`: 5.7.0
- [ ] `Category`: Editor
- [ ] Editor module only (no Runtime module listed)
- [ ] `SupportURL` or documentation link set

---

## Documentation package

- [ ] [PRODUCT_PAGE.md](./PRODUCT_PAGE.md) — placeholders `{{SUPPORT_EMAIL}}`, `{{YEAR}}`, `{{PUBLISHER_NAME}}` replaced
- [ ] [QUICK_START.md](./QUICK_START.md) — included in Fab download / linked
- [ ] [CHANGELOG.md](./CHANGELOG.md) — 1.0.0 section dated
- [ ] [SUPPORT.md](./SUPPORT.md) — valid support email

---

## Fab listing assets

- [ ] **Icon** 128×128 PNG
- [ ] **Icon** 256×256 PNG (if required)
- [ ] **Featured image** / gallery image (1920×1080 recommended)
- [ ] **Screenshots** (minimum 3, target 5) with captions from PRODUCT_PAGE
- [ ] Short description (under character limit)
- [ ] Long description pasted from PRODUCT_PAGE
- [ ] **Price**: $0.00 (free) — per [MARKETPLACE_STRATEGY.md](../MARKETPLACE_STRATEGY.md)
- [ ] **UE compatibility**: 5.7 selected on Fab form
- [ ] **Category / tags** set (Editor, Productivity, CVar, Debug)

---

## Legal & account

- [ ] Fab seller account active
- [ ] Tax / payout information complete (if applicable)
- [ ] No third-party copyrighted assets in plugin without license
- [ ] Epic EULA / Fab content guidelines reviewed

---

## Quality & policy

- [ ] No malicious code; no network calls in v1.0
- [ ] Source builds cleanly without modifying engine
- [ ] Plugin does not override engine files outside its folder
- [ ] README states Editor-only and Windows-primary testing

---

## GitHub parity (before Fab)

- [ ] GitHub tag matches Fab package version (e.g. `v1.0.0`)
- [ ] README on GitHub lists both install paths (clone + Fab after release)
- [ ] Issues URL set as `SupportURL` in `.uplugin`

## Post-submission

- [ ] Save Fab product ID / URL
- [ ] Add Fab install link to GitHub README
- [ ] Monitor review feedback email
- [ ] Prepare hotfix on GitHub first, then update Fab package

---

## Placeholders to fill before submit

| Placeholder | Your value |
|-------------|------------|
| `{{SUPPORT_EMAIL}}` | |
| `{{PUBLISHER_NAME}}` | |
| `{{REPO_URL}}` | https://github.com/{{GITHUB_USER}}/UECVarPreset |
| `{{GITHUB_USER}}` | |
| `{{YEAR}}` | 2026 |
| `{{RELEASE_DATE}}` | |
