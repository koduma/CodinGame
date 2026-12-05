<img width="1919" height="904" alt="Screenshot 2026-12-05 16 24 38" src="https://github.com/user-attachments/assets/dcc40ff8-45cb-479f-b895-3d4454bd3bf0" />
# CodinGame Carbon Arena Suite (v4 — Authentic Viewers & Verified Subprocess Protocol)

4タイトル統合ローカルレフェリー + `koduma/CodinGame` C++ Legend Bot 対戦サーバー + 本家 CodinGame 準拠リプレイビューアです。

#### g++ -std=c++17 -O3 koduma_bots/LEGENDS_OF_CODE_AND_MAGIC.cpp -o koduma_bots/koduma_locm
#### g++ -std=c++17 -O3 koduma_bots/FALL_CHALLENGE_2020.cpp -o koduma_bots/koduma_fc2020
#### g++ -std=c++17 -O3 koduma_bots/SMASH_THE_CODE.cpp -o koduma_bots/koduma_smash
#### g++ -std=c++17 -O3 koduma_bots/HYPERSONIC.cpp -o koduma_bots/koduma_hypersonic

## 収録タイトル
1. **Legends of Code & Magic (LOCM 1.0)** — 全160枚公式カードデータ、30ターン・ドラフト画面（Deck Statistics / Mana Curve / 6×5ピック一覧）＋ 1アクション単位バトル画面（上下木目ハンド・緑フェルト盤面・5ルーン八角形HPジェム）
2. **Fall Challenge 2020 (Witch's Brew)** — 全36ポーション＋全42トーム呪文、左右2列タペストリー、下から `tome[0..5]` の巻物＋魔道書、斜め2×5木製インベントリラック、紫カウンター注文5枠
3. **Smash The Code** — 6×12連鎖盤面、70pt/おじゃまドクロ換算、連鎖スコア計算完全準拠
4. **Hypersonic** — `HyperSonicReferee.cs` 完全準拠（13×11盤面、奇数座標固定壁のみ、4隅マンハッタン距離<2保護、30〜65対称ボックス、地上アイテム `2 0 x y type type`、1マスGreedy移動、全箱破壊後20ターン終了カウントダウン）

## v4 での主な修正点（Bot性能・盤面送信プロトコル・Windowsサブプロセス修正）
- **Windows JSON パスエスケープ破損の修正**: `/api/match` の `extractStr()` が `"koduma_bots\\koduma_hypersonic.exe"` のバックスラッシュをアンエスケープせず `CreateProcessA` に渡していた不具合を修正。
- **Windows `CREATE_NO_WINDOW` 時の `stderr` (`cerr`) パイプ保護**: `koduma` 製Botが毎ターン出力する `cerr` が無効な標準エラーハンドルで失敗・停止しないよう、継承可能な `"NUL"` ハンドルを接続。
- **Turn 0 コールドスタート・タイムアウト緩和**: 初回ターンの制限時間を `5000ms`（以降 `1500ms`）に引き上げ、Windows Defender スキャン等で Turn 0 にプロセスが強制終了されて以降 `MOVE 0 0` / `PASS` になる問題を解消。
- **Hypersonic 公式レフェリー仕様への完全一致**: 余分な `'X'` 壁生成の廃止、アイテム `param2 = type` 送信、公式1ステップ移動優先順（Down, Up, Right, Left）への統一、`BUILTIN:BASELINE` の角自滅ロジック廃止。
- **ブラウザ単体（Studio Mode）AI の全面刷新**: C++サーバー未起動時や古いバイナリ検出時でも、8ターン爆風生存検証つきビームサーチ（Hypersonic）・多段ビームサーチ（FC2020 / Smash）・30Tドラフト＋盤面トレードAI（LOCM）が動作し、静止や自滅が発生しないよう改善。
- **再生スピード調整**: `0.1x`, `0.25x`, `0.5x`（初期値）, `1x`, `2x`, `3x`, `8x` に対応。

## 起動方法

### Windows 11 (MinGW-w64 `g++`)
```bat
setup_koduma_and_run_win.bat
```
（既存の古い `cg_carbon_arena.exe` が起動中の場合も自動停止して再ビルドし、`http://127.0.0.1:18085` を開きます）

### Linux / WSL2
```bash
chmod +x setup_koduma_and_run_linux.sh
./setup_koduma_and_run_linux.sh
```
