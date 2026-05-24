# UECVarPreset — v1.0 機能境界（1ページ）

> 対象：初回 **GitHub** 公開（v1.0）。Fab / Marketplace は公開しない  
> モジュール方針：**Editor-only**（Runtime モジュールなし）

---

## v1.0 でやること（Must）

| # | 機能 | 説明 |
|---|------|------|
| 1 | **プリセット保存** | 現在 Editor で有効な CVar のうち、ユーザーが選択した（または全）エントリを名前付きプリセットとして保存 |
| 2 | **プリセット適用** | 一覧からワンクリックで CVar 値を一括適用（`IConsoleManager::FindConsoleVariable` 経由） |
| 3 | **プリセット管理 UI** | Editor ツールパネル（`Window` メニューから起動）。作成・改名・削除・複製 |
| 4 | **エクスポート / インポート** | JSON ファイルでプリセットを共有（Git コミット可能なテキスト形式） |
| 5 | **プロジェクト保存** | プリセットを `Config/UECVarPreset/Presets/` 配下に保持（プロジェクト単位でチーム共有可能） |

---

## v1.0 でやらないこと（Won't — スコープ外）

| 項目 | 理由 | 将来 |
|------|------|------|
| PIE 専用設定（B-2） | B-2 として別プラグイン化 | v2 連携 or 別製品 |
| `ConsoleVariables.ini` への**サイレント**自動書き込み | 破壊的リスク | v1.0 は**確認ダイアログ付き**の手動 Export .ini のみ |
| 全 CVar の自動列挙・スキャン UI | 数千件のフィルタは v1 では重い | v1.1 |
| コマンドライン / コックピット連携 | 初回テスト範囲外 | v2 |
| マルチユーザー同期・クラウド | インフラコスト大 | 対象外 |
| Mac 専用機能 | Win 先行 | v1.0.0 は **Win 検証済み**、Mac は未検証（README に明記） |

---

## 技術仕様

### モジュール構成

```
UECVarPreset/
├── UECVarPreset.uplugin          # EditorModule のみ
└── Source/
    └── UECVarPresetEditor/
        ├── UECVarPresetEditor.Build.cs
        ├── Public/
        └── Private/
            ├── UECVarPresetModule.cpp
            ├── UECVarPresetSettings.cpp    # デフォルト保存パス等
            ├── UECVarPresetManager.cpp     # 保存/読込/適用ロジック
            └── SUECVarPresetPanel.cpp      # Slate UI
```

| 項目 | 決定 |
|------|------|
| Runtime モジュール | **なし** |
| 対象 API | `HAL/IConsoleManager.h` — `FindConsoleVariable`, `GetString`, `Set` |
| UI フレームワーク | Slate（`SCompoundWidget`） |
| 依存モジュール（最小） | `Core`, `CoreUObject`, `Engine`, `UnrealEd`, `Slate`, `SlateCore`, `EditorStyle` / `AppFramework` |

### データ形式（JSON v1）

```json
{
  "SchemaVersion": 1,
  "PresetName": "NaniteDebug",
  "Description": "Optional note",
  "CreatedUtc": "2026-05-24T00:00:00Z",
  "Variables": [
    { "Name": "r.Nanite", "Value": "0" },
    { "Name": "r.ShaderDevelopmentMode", "Value": "1" }
  ]
}
```

| フィールド | 必須 | 備考 |
|-----------|------|------|
| `SchemaVersion` | はい | 将来のマイグレーション用。v1 は `1` 固定 |
| `PresetName` | はい | ファイル名にも使用（サニタイズ済み） |
| `Variables[].Name` | はい | CVar 名（大文字小文字はエンジンに合わせる） |
| `Variables[].Value` | はい | 文字列表現（`GetString()` / `Set()` 互換） |

**保存先（デフォルト）**

- プロジェクト内：`{ProjectDir}/Config/UECVarPreset/Presets/*.json`
- ユーザー Export：任意パス（ファイルダイアログ）

### UI（v1 最小）

| 領域 | 要素 |
|------|------|
| 左 | プリセット一覧（検索ボックス付き） |
| 右上 | 選択プリセット内の CVar 一覧（Name / Value） |
| 右下 | アクション：適用 / **Save**（成功ダイアログなし） / Import・Export JSON / Export .ini 等 |
| ツールバー | 「現在の変更をキャプチャ」— 手入力で CVar 名+値を追加も可 |

### 適用時の挙動

1. JSON から `Variables` を読み込む
2. 各 `Name` に対し `IConsoleManager::Get().FindConsoleVariable(Name)`
3. 見つかった CVar のみ `Set(Value, ECVF_SetByCode)` で適用
4. 見つからない CVar は **警告ログ** を出しスキップ（クラッシュしない）

---

## 品質バー（v1.0 リリース条件）

手順・記録用: **[QA_SMOKE_TEST.md](./QA_SMOKE_TEST.md)**

- [x] UE 5.7 Editor（Win）でプラグイン有効化・パネル起動 — Q1–Q3
- [x] プリセット保存 → エディタ再起動 → 適用が再現できる — Q4–Q6
- [x] JSON エクスポート → 別マシンでインポート → 適用が再現できる — Q9–Q10
- [x] 存在しない CVar 名を含むプリセットでクラッシュしない — Q11–Q12
- [x] 空プロジェクト・サンプル（Third Person）の両方で動作 — `UECVarPresetTest` + Q20

**QA 完了（2026-05-24）:** 手動 Q1–Q20 + 自動 A1–A4 — [QA_SMOKE_TEST.md](./QA_SMOKE_TEST.md)

---

## 見積もり

| フェーズ | 目安 |
|---------|------|
| プラグイン骨格 + モジュール | 1〜2日 |
| 保存/読込/適用ロジック | 2〜3日 |
| Slate UI | 2〜3日 |
| Export/Import + エッジケース | 1〜2日 |
| GitHub README・スクショ・Release | 2〜3日 |
| **合計** | **約 2〜3週間** |

---

## v1.0.0 に含める追加機能（実装済み）

初回 GitHub リリース **v1.0.0** にすべて同梱する。

- [x] プリセットに **Category** / **Tags**（JSON 後方互換）
- [x] カテゴリフィルタ + 名前・説明・タグの横断検索
- [x] **Favorites** — `Config/UECVarPreset/Favorites.json`、★ボタンで登録
- [x] **Paste Clipboard** — コンソールログ形式の一括取り込み
- [x] **Export .ini** — `ConsoleVariables.ini` の `[Startup]` へ追記（確認ダイアログ付き）
- [x] **日本語 UI** — `Content/Localization/UECVarPreset/ja/`（エラーダイアログ含む）
- [x] **Save 時の旧ファイル削除** — Name を変更して Save した場合、旧 `.json` を削除

## v1.0.x / 今後の候補

- B-2（PIE 設定）との連携プリセット
- お気に入りの並べ替え / グループ
- `ConsoleVariables.ini` へのマージプレビュー
