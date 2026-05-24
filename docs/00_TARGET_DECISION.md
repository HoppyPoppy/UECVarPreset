# 初回公開ターゲット — 確定記録

> 作成日：2026-05-24  
> 参照：[UE5_Plugin_Candidates_All.md](file:///c:/Users/ken.kuwano/Desktop/UE5_Plugin_Candidates_All.md) / 初回公開プラグイン選定プラン

---

## 確定ターゲット

| 項目 | 内容 |
|------|------|
| **候補ID** | B-1（ペンディング候補B） |
| **製品仮称** | **UECVarPreset**（CVar プリセットマネージャー） |
| **プラグイン名（技術）** | `UECVarPreset` |
| **初回公開** | はい（第1弾） |
| **配布** | **GitHub のみ**（無料・MIT）。Fab は当面公開しない |

**B-1 CVar プリセットマネージャー** を初回公開プラグインとして確定する。

---

## 検討した代替案と不採用理由

### B-2 PIE設定プリセットマネージャー（代替1）

| 観点 | 評価 |
|------|------|
| 難易度 | B-1 と同程度（1〜2週） |
| 不採用理由 | 実装パターンが B-1 とほぼ同型のため、**先に CVar 側で GitHub 公開フローを一度通す**方が学習コストが低い。2本目として B-2 を出すのが自然。 |

### UELogFlux（代替2・確定10本）

| 観点 | 評価 |
|------|------|
| 難易度 | 確定10本の中では最も初回向き |
| 不採用理由 | ログオーバーレイは **Runtime モジュール** が必要になり、Win/Mac・PIE・パッケージビルドのテスト範囲が広い。初回の「最低リスク・最低コスト」方針に対し、B-1 の Editor-only 設計が優位。 |
| 位置づけ | **第2弾候補**（B-2 の後、または並行検討） |

---

## 選定根拠（4軸）

| 軸 | UECVarPreset の評価 |
|----|---------------------|
| 実装難易度 | ◎ Editor モジュール + `IConsoleManager` + Slate パネルのみ |
| 工数 | ◎ 文書推定 1〜2週 + GitHub 公開（README・Release）約2〜3日 |
| スコープの閉じやすさ | ◎ v1.0 = 保存 / 適用 / エクスポート・インポートで完結可能 |
| テスト負荷 | ◎ Editor-only。ゲームパッケージ・コンソール不要 |

---

## 製品ポジション

- **誰向け**：毎日コンソールで `r.*` / `t.*` 等を切り替えるプログラマ・TA・テクニカルアーティスト
- **解く痛み**：チームで同じデバッグ用 CVar セットを共有できない / `ConsoleVariables.ini` 手編集が面倒
- **エンジン既存機能との差**：`ConsoleVariables.ini` は静的。本プラグインは **名前付きプリセットの即時切替・チーム共有** に特化

---

## ロードマップ上の位置

```
[1] UECVarPreset (B-1)  ← 今回
    ↓
[2] PIE設定プリセット (B-2) または UELogFlux
    ↓
[3] B-9 BPノードお気に入り / UELint / UEDataTableForge …
```

---

## 公開ロードマップ

```
v1.0 実装
  → GitHub 公開（MIT・Issues）
  → フィードバック・v1.0.x パッチ（GitHub Releases）
```

Fab / Marketplace への出品は **行わない**（方針として当面対象外）。

## 次のアクション

- [x] ターゲット確定（本書）
- [x] 配布方針（GitHub のみ）
- [x] [01_V1_SCOPE.md](./01_V1_SCOPE.md) に沿った実装
- [x] 手動 QA（[QA_SMOKE_TEST.md](./QA_SMOKE_TEST.md) Q1–Q20、2026-05-24）
- [x] [GITHUB_RELEASE_CHECKLIST.md](./GITHUB_RELEASE_CHECKLIST.md) に沿った GitHub **v1.0.0** 公開（リポジトリ: HoppyPoppy/UECVarPreset）
