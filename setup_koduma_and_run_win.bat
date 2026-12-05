@echo off
chcp 65001 >nul
echo ====================================================================
echo  CodinGame Carbon Arena v3 — Auto-Setup with koduma/CodinGame (Win11)
echo ====================================================================

taskkill /F /IM cg_carbon_arena.exe >nul 2>&1

if not exist koduma_bots (
    echo [1/3] Cloning https://github.com/koduma/CodinGame.git into koduma_bots\ ...
    git clone https://github.com/koduma/CodinGame.git koduma_bots
)

if exist koduma_bots\LEGENDS_OF_CODE_AND_MAGIC.cpp (
    echo [2/3] Compiling koduma's 4 Legend C++ bots with g++ -O3 ...
    g++ -std=c++17 -O3 koduma_bots\LEGENDS_OF_CODE_AND_MAGIC.cpp -o koduma_bots\koduma_locm.exe
    g++ -std=c++17 -O3 koduma_bots\FALL_CHALLENGE_2020.cpp       -o koduma_bots\koduma_fc2020.exe
    g++ -std=c++17 -O3 koduma_bots\SMASH_THE_CODE.cpp            -o koduma_bots\koduma_smash.exe
    g++ -std=c++17 -O3 koduma_bots\HYPERSONIC.cpp                -o koduma_bots\koduma_hypersonic.exe
) else (
    echo [Note] If git is not installed, place LEGENDS_OF_CODE_AND_MAGIC.cpp, FALL_CHALLENGE_2020.cpp, SMASH_THE_CODE.cpp, HYPERSONIC.cpp inside koduma_bots\ and re-run!
)

echo [3/3] Building C++17 4-Game Referee + Gemini Carbon AI Server (v3) ...
g++ -std=c++17 -O2 cg_carbon_arena.cpp -lws2_32 -o cg_carbon_arena.exe
if %ERRORLEVEL% NEQ 0 (
    echo [ERROR] g++ build failed. Ensure MinGW-w64 g++ is in PATH.
    pause
    exit /b 1
)

echo Launching CodinGame Carbon Arena GUI...
cg_carbon_arena.exe
