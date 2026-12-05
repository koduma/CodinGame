#!/usr/bin/env bash
set -e
echo "===================================================================="
echo " CodinGame Carbon Arena v3 — Auto-Setup with koduma/CodinGame (Linux)"
echo "===================================================================="

pkill -f "./cg_carbon_arena" 2>/dev/null || true

if [ ! -d "koduma_bots" ]; then
    echo "[1/3] Cloning https://github.com/koduma/CodinGame.git into ./koduma_bots ..."
    git clone https://github.com/koduma/CodinGame.git koduma_bots || mkdir -p koduma_bots
fi

if [ -f "koduma_bots/LEGENDS_OF_CODE_AND_MAGIC.cpp" ]; then
    echo "[2/3] Compiling koduma's 4 Legend C++ bots with g++ -O3 ..."
    g++ -std=c++17 -O3 koduma_bots/LEGENDS_OF_CODE_AND_MAGIC.cpp -o koduma_bots/koduma_locm
    g++ -std=c++17 -O3 koduma_bots/FALL_CHALLENGE_2020.cpp       -o koduma_bots/koduma_fc2020
    g++ -std=c++17 -O3 koduma_bots/SMASH_THE_CODE.cpp            -o koduma_bots/koduma_smash
    g++ -std=c++17 -O3 koduma_bots/HYPERSONIC.cpp                -o koduma_bots/koduma_hypersonic
fi

echo "[3/3] Building C++17 4-Game Referee + Gemini Carbon AI Server (v3) ..."
g++ -std=c++17 -O2 cg_carbon_arena.cpp -pthread -o cg_carbon_arena
echo "Launching CodinGame Carbon Arena GUI..."
./cg_carbon_arena
