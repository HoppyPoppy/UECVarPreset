# UECVarPreset — 公開・配布方針

> 作成日：2026-05-24  
> 最終更新：2026-05-24 — **GitHub のみ**（Fab / Marketplace は当面非公開）

---

## 1. 公開チャネル

| チャネル | 方針 |
|---------|------|
| **GitHub** | **唯一の配布先**（公開リポジトリ・無料・MIT） |
| **Fab / Epic Marketplace** | **当面公開しない**（将来も未定。必要になった時点で再検討） |

**確定：GitHub でのみ無料公開する。**

### GitHub 公開

| 項目 | 方針 |
|------|------|
| リポジトリ | Public |
| ライセンス | **MIT** |
| サポート | **GitHub Issues** |
| リリース | Git tag（例: `v1.0.0`）+ GitHub Releases |
| ドキュメント | `README.md`（英語）+ `docs/`。日本語は `README.ja.md` 任意 |
| インストール | `YourProject/Plugins/UECVarPreset` に clone または submodule |

```bash
cd YourProject/Plugins
git clone https://github.com/HoppyPoppy/UECVarPreset.git
```

---

## 2. 対応 Unreal Engine バージョン

| 項目 | 決定 |
|------|------|
| **開発・検証の基準** | UE **5.7** |
| **README 記載** | **UE 5.7**（`EngineVersion` 5.7.0） |
| **初回テスト** | **5.7 Win Editor 必須** |
| **Mac** | コンパイル想定。v1.0 は **Windows 検証済み** と明記 |
| **Linux Editor** | 対象外 |

### `.uplugin` 記載例

```json
"EngineVersion": "5.7.0",
"SupportedTargetPlatforms": [ "Win64" ],
"SupportURL": "https://github.com/HoppyPoppy/UECVarPreset/issues",
"Modules": [
  {
    "Name": "UECVarPresetEditor",
    "Type": "Editor",
    "LoadingPhase": "Default"
  }
]
```

---

## 3. 価格・ライセンス

| 項目 | 方針 |
|------|------|
| 価格 | 無料 |
| ライセンス | MIT（[LICENSE](../LICENSE)） |
| 収益化 | なし（OSS として維持） |

---

## 4. ブランディング（GitHub）

| 項目 | 内容 |
|------|------|
| リポジトリ名 | `UECVarPreset` |
| 説明 | CVar preset manager for Unreal Editor — save, share, apply in one click |
| **Topics** | `unreal-engine`, `unreal-engine-plugin`, `editor-plugin`, `cvar`, `gamedev` |

---

## 5. サポート

| 項目 | 方針 |
|------|------|
| 連絡先 | GitHub Issues のみ |
| 返答目標 | ベストエフォート・営業日 3日以内目標 |
| ドキュメント言語 | README / QUICK_START は英語必須。日本語は任意 |

---

## 6. リリースタイムライン（目安）

| 週 | 内容 |
|----|------|
| 1 | プラグイン骨格 + 保存/適用 |
| 2 | UI + Export/Import |
| 3 | テスト + README + LICENSE + tag `v1.0.0` 公開 |
| 4+ | Issues 対応・`v1.0.x` パッチ |

---

## 7. 関連ドキュメント

| ファイル | 用途 |
|---------|------|
| [GITHUB_RELEASE_CHECKLIST.md](./GITHUB_RELEASE_CHECKLIST.md) | 初回公開チェックリスト |
| [marketplace/QUICK_START.md](./marketplace/QUICK_START.md) | 使い方（Fab 記載なし） |
| [marketplace/CHANGELOG.md](./marketplace/CHANGELOG.md) | 変更履歴（Release 本文用） |
| [marketplace/SUPPORT.md](./marketplace/SUPPORT.md) | サポート・FAQ |
| [marketplace/](./marketplace/) | 旧 Fab 用ドラフト（**参照のみ・公開予定なし**） |
