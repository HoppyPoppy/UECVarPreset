# GitHub 公開手順（初回のみ）

ローカルでは **コミット済み**（`master`）と **タグ `v1.0.0`** まで完了しています。

リポジトリ: **https://github.com/HoppyPoppy/UECVarPreset**（作成後）

---

## 1. GitHub CLI にログイン（未実施の場合）

PowerShell:

```powershell
& "$env:ProgramFiles\GitHub CLI\gh.exe" auth login
```

- GitHub.com → HTTPS → Login with a web browser

## 2. リポジトリ作成 + push

```powershell
cd c:\Users\ken.kuwano\Desktop\UECVarPreset

$gh = "$env:ProgramFiles\GitHub CLI\gh.exe"

& $gh repo create HoppyPoppy/UECVarPreset --public --source=. --remote=origin --push
```

既に空リポジトリを Web で作った場合:

```powershell
git remote add origin https://github.com/HoppyPoppy/UECVarPreset.git
git push -u origin master
git push origin v1.0.0
```

## 3. GitHub Release

```powershell
& $gh release create v1.0.0 --title "v1.0.0" --notes-file CHANGELOG.md
```

## 4. リポジトリ About（Web）

- **Description:** `Save and apply Unreal Editor CVar presets (UE 5.7, Editor-only)`
- **Topics:** `unreal-engine`, `unreal-engine-plugin`, `unreal-editor`, `console-variables`, `cvar`, `game-development`

## 5. 任意

- `docs/images/` にスクリーンショットを追加し README にリンク
- `README.ja.md` を追加
