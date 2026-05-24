# GitHub 初回公開チェックリスト — UECVarPreset v1.0

> GitHub 公開専用。Fab / Marketplace への出品は **行わない**。

---

## リポジトリ準備

- [ ] GitHub に **Public** リポジトリ作成（例: `UECVarPreset`）
- [ ] `LICENSE` 追加（**MIT** 推奨 — [MARKETPLACE_STRATEGY.md](./MARKETPLACE_STRATEGY.md)）
- [ ] `.gitignore` 追加（Unreal 用: `Binaries/`, `Intermediate/`, `Saved/`, `.vs/` 等）
- [ ] プラグイン本体を `Plugins/UECVarPreset/` 配下に配置
- [ ] エンジン直下ではなく **プロジェクト Plugins 形式**で clone 可能な構成

---

## コード・品質

- [x] [01_V1_SCOPE.md](./01_V1_SCOPE.md) の Must 機能がすべて動作
- [x] UE 5.7 Win Editor でビルド・起動確認
- [x] 存在しない CVar でクラッシュしない
- [x] 空プロジェクトで smoke test（+ Third Person — [QA_SMOKE_TEST.md](./QA_SMOKE_TEST.md) Q20）

---

## README（リポジトリトップ）

- [ ] 英語 `README.md`（インストール・スクリーンショット・要件・ライセンス）
- [ ] インストール手順:
  ```text
  cd YourProject/Plugins
  git clone https://github.com/HoppyPoppy/UECVarPreset.git
  ```
- [ ] UE バージョン要件（5.7）を明記
- [ ] **Editor-only** / Win 主検証 を明記
- [ ] スクリーンショット 1〜3 枚（`docs/images/` 推奨）
- [ ] ライセンス節（MIT）と Contributing 簡易案内
- [ ] （任意）`README.ja.md`

---

## メタデータ

- [ ] `.uplugin` の `VersionName`: `1.0.0`
- [ ] `.uplugin` の `SupportURL`: GitHub Issues URL
- [ ] GitHub **Topics** 設定（`unreal-engine`, `unreal-engine-plugin`, …）
- [ ] **About** に短い説明文（1行サマリー）

---

## リリース

- [ ] `CHANGELOG.md` の `[1.0.0]` に日付を記入
- [ ] Git tag: `v1.0.0`
- [ ] GitHub **Release** 作成（タイトル `v1.0.0`、本文に CHANGELOG を貼付）
- [ ] （任意）Release にソース zip — 通常は tag のソース zip で十分

---

## サポート導線

- [ ] [SUPPORT.md](./marketplace/SUPPORT.md) の連絡先を **GitHub Issues** に更新
- [ ] Issue テンプレート（`.github/ISSUE_TEMPLATE/bug_report.md`）任意
- [ ] `{{GITHUB_USER}}` / `{{REPO_URL}}` プレースホルダを実値に置換

---

## 公開後

- [ ] README にリポジトリ URL を記載
- [ ] 知人・社内で試用依頼 → Issues 収集
- [ ] README に「GitHub のみ配布・Fab 非公開」を明記

---

## プレースホルダ

| 項目 | 値 |
|------|-----|
| `{{GITHUB_USER}}` | HoppyPoppy |
| `{{REPO_URL}}` | https://github.com/HoppyPoppy/UECVarPreset |
