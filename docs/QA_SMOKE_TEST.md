# UECVarPreset — v1.0.0 Smoke Test (QA)

> 対象: [01_V1_SCOPE.md](./01_V1_SCOPE.md) の品質バー  
> 環境: **UE 5.7** / **Windows Editor**  
> テストプロジェクト: `UECVarPresetTest`（空に近い Editor プロジェクト）

---

## 事前準備

1. `UECVarPresetTest` の `Plugins/UECVarPreset` が最新（junction またはコピー）
2. ビルド済み: `UECVarPresetTestEditor` Win64 Development
3. エディタで **UECVarPreset** が有効（`.uproject` の `Plugins` セクション）

---

## 自動確認済み（エージェント / ビルド）

| ID | 項目 | 結果 | 備考 |
|----|------|------|------|
| A1 | Win64 Development ビルド | **PASS** | `UECVarPresetTestEditor` 成功 |
| A2 | `.uplugin` `EngineVersion` 5.7.0 | **PASS** | 5.5 不一致警告の再発防止 |
| A3 | 未知 CVar の適用（コードレビュー） | **PASS** | 見つからない CVar は Warning ログ + スキップ、`ApplyPreset` はクラッシュしない設計 |
| A4 | GatherText / `.locres` 生成 | **PASS** | `Scripts/BuildLocalization.bat` exit 0 |

---

## 手動チェックリスト（エディタ操作）— **完了（2026-05-24）**

実施者による手動 QA 完了。全項目 **PASS**。

### 1. 起動・UI

- [x] **Q1** `UECVarPresetTest` を UE 5.7 で開く。プラグイン互換ダイアログが出ない
- [x] **Q2** **Window → CVar Presets**（Tools）でパネルが開く
- [x] **Q3** 左リストに **New** で作成したプリセットが表示される

### 2. 保存・再起動

- [x] **Q4** コンソールで `r.Nanite 0` 等を設定 → **Paste Clipboard** または手動で行追加 → **Save**
- [x] **Q5** `Config/UECVarPreset/Presets/<名前>.json` が作成される
- [x] **Q6** エディタを再起動 → 同プリセットを選択 → **Apply** で値が戻る（再現）

### 3. 名前変更（C3 回帰）

- [x] **Q7** **Name** を変更して **Save** → 新しい `.json` のみ残り、旧ファイル名の `.json` が消える
- [x] **Q8** **Rename** ボタンでも同様にリネームできる

### 4. インポート / エクスポート

- [x] **Q9** **Export JSON** → ファイル保存
- [x] **Q10** 別フォルダの JSON を **Import JSON** → 一覧に追加・**Apply** 可能  
  （別マシンは ZIP 共有または Git で JSON のみ渡して Q10 を実施）

### 5. エッジケース

- [x] **Q11** 存在しない CVar 名（例: `r.ThisCVarDoesNotExist_UECVarPreset`）を含むプリセットで **Apply** → クラッシュせず、適用数ダイアログが 0 または一部のみ
- [x] **Q12** ログに `LogUECVarPreset: Warning: CVar not found` が出る（Output Log）

### 6. 日本語 UI（任意だが v1.0 推奨）

- [x] **Q13** **Edit → Editor Preferences → Region & Language → 日本語** → 再起動
- [x] **Q14** パネルボタンが日本語（**保存** 相当の **Save** 表記、**新規** 等）
- [x] **Q15** 意図的に空のプリセット名で **Save** → 日本語エラーダイアログ

### 7. 追加機能（v1.0.0）

- [x] **Q16** Category / Tags 入力 → Save → JSON に反映
- [x] **Q17** 検索・カテゴリフィルタで一覧が絞れる
- [x] **Q18** **★ Favorite** → お気に入りバーに表示 → クリックでプリセットに行追加
- [x] **Q19** **Export .ini** → 確認ダイアログ → 追記成功メッセージ

### 8. 別プロジェクト（品質バー）

- [x] **Q20** **Third Person** 等のサンプルプロジェクトにプラグインを入れ、Q2・Q4・Q6 が通る

---

## 記録

```
日付: 2026-05-24
UE ビルド: 5.7.4 (Launcher UE_5.7)
実施者: 手動 QA（ユーザー確認）
プロジェクト: UECVarPresetTest + Third Person（Q20）
結果サマリー: PASS（Q1–Q20、A1–A4）
メモ: v1.0.0 GitHub 公開前の品質バーを満たす
```

---

## 品質バーとの対応

| 01_V1_SCOPE 品質バー | 対応テスト |
|---------------------|-----------|
| プラグイン有効化・パネル起動 | Q1–Q3 |
| 保存 → 再起動 → 適用 | Q4–Q6 |
| JSON エクスポート → インポート | Q9–Q10 |
| 未知 CVar でクラッシュしない | Q11–Q12（+ A3） |
| 空 + サンプルプロジェクト | Q1–Q6（空）/ Q20（サンプル） |

---

## 既知の制限

- **Mac Editor**: v1.0.0 では未検証（README 記載どおり）
- **Save 成功ダイアログ**: なし（仕様）
- **Fab / Marketplace**: 対象外
