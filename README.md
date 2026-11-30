# CodinGame Carbon Arena（4タイトル公式準拠レフェリー ＋ Gemini Carbon 本気AI ＋ `koduma/CodinGame` 対戦スイート）

#### g++ -std=c++17 -O3 koduma_bots/LEGENDS_OF_CODE_AND_MAGIC.cpp -o koduma_bots/koduma_locm
#### g++ -std=c++17 -O3 koduma_bots/FALL_CHALLENGE_2020.cpp       -o koduma_bots/koduma_fc2020
#### g++ -std=c++17 -O3 koduma_bots/SMASH_THE_CODE.cpp            -o koduma_bots/koduma_smash
#### g++ -std=c++17 -O3 koduma_bots/HYPERSONIC.cpp                -o koduma_bots/koduma_hypersonic

対応タイトル：
1. **Legends of Code & Magic**（全160枚完全収録・30ターンドラフト＋バトル・ルーン・6キーワード能力完全準拠）
2. **Fall Challenge 2020 (Witch's Brew)**（全36種ポーション・全42種Tome呪文・Urgencyボーナス・Tax同時解決完全準拠）
3. **Smash The Code**（6×12ぷよ連鎖物理・`10*B*clamp(CP+CB+GB,1,999)`・70点おじゃまドクロ列降下完全準拠）
4. **Hypersonic**（13×11対称マップ生成・8ターン誘爆チェーン・アイテム焼失/遮蔽・BFS最短経路移動完全準拠）

## 1. ワンクリック起動（`koduma/CodinGame` の自動クローン＆コンパイル付き）

- **Windows 11（MinGW-w64 `g++`）**：`setup_koduma_and_run_win.bat` をダブルクリック
- **Linux / macOS**：`./setup_koduma_and_run_linux.sh` を実行

`https://github.com/koduma/CodinGame.git` を自動で `koduma_bots/` に取得して4本すべて `g++ -O3` でビルドし、ブラウザでビジュアル対戦アリーナ（`http://127.0.0.1:18085/`）が開きます。画面右のドロップダウンで `koduma/CodinGame Bot` が自動選択され、**「▶ Battle & Replay」**（1試合アニメーション再生）や **「⚔️ 10-Game Swap Bench」**（同一シード先後入れ替え10連戦）をワンクリックで実行できます。

## 2. コマンドライン（CLI高速ベンチマーク・先後入れ替え勝率計測）

```bash
# Windows の場合の例（先後入れ替え 20 試合）
cg_carbon_arena.exe --cli --game locm       --p1 "koduma_bots\koduma_locm.exe"       --p2 BUILTIN:CARBON --games 20 --swap
cg_carbon_arena.exe --cli --game fc2020     --p1 "koduma_bots\koduma_fc2020.exe"     --p2 BUILTIN:CARBON --games 20 --swap
cg_carbon_arena.exe --cli --game smash      --p1 "koduma_bots\koduma_smash.exe"      --p2 BUILTIN:CARBON --games 20 --swap
cg_carbon_arena.exe --cli --game hypersonic --p1 "koduma_bots\koduma_hypersonic.exe" --p2 BUILTIN:CARBON --games 20 --swap
```

## 3. 単体提出用 Gemini Carbon AI ソースコード（`carbon_bots/`）

CodinGame IDEへそのまま単体貼り付け・または単体実行バイナリとしてコンパイル可能な4ファイルも `carbon_bots/` に収録しています：
- `carbon_bots/CARBON_LEGENDS_OF_CODE_AND_MAGIC.cpp`
- `carbon_bots/CARBON_FALL_CHALLENGE_2020.cpp`
- `carbon_bots/CARBON_SMASH_THE_CODE.cpp`
- `carbon_bots/CARBON_HYPERSONIC.cpp`
