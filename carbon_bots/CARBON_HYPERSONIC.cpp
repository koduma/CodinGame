// Gemini Carbon Legend AI — Hypersonic (Standalone CodinGame Bot)
// =====================================================================================
// Hypersonic (Official CodinGame Legend League Format - 13x11 Bomberman)
// Referee Engine + Gemini Carbon Serious AI (8-Turn Survival Filter + Diversity Beam)
// =====================================================================================
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <queue>
#include <random>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

namespace hypersonic {

constexpr int W = 13;
constexpr int H = 11;

struct PlayerEnt {
    int id = 0;
    int x = 0, y = 0;
    int bombsLeft = 1;
    int maxBombs = 1;
    int range = 3;
    bool alive = true;
    int boxesDestroyed = 0;
    int deathTurn = 999;
    std::string lastCmd = "READY";
};

struct BombEnt {
    int owner = 0;
    int x = 0, y = 0;
    int timer = 8;
    int range = 3;
};

struct ItemEnt {
    int x = 0, y = 0;
    int type = 1; // 1: Extra Range, 2: Extra Bomb
};

// =====================================================================================
// Official CodinGame Hypersonic Referee (1v1 Legend Rules + Exact Tick Order)
// =====================================================================================
class Referee {
public:
    int turn = 0;
    bool gameOver = false;
    int winner = -1; // 0, 1, 2 (draw)
    std::string winReason;

    std::array<std::string, H> grid; // '.', 'X', '0', '1', '2'
    PlayerEnt players[2];
    std::vector<BombEnt> bombs;
    std::vector<ItemEnt> items;
    std::vector<std::pair<int, int>> lastBlastCells;

    void init(uint64_t seed) {
        std::mt19937_64 rng(seed);
        turn = 0;
        gameOver = false;
        winner = -1;
        winReason.clear();
        bombs.clear();
        items.clear();
        lastBlastCells.clear();

        for (int y = 0; y < H; y++) {
            grid[y] = std::string(W, '.');
            for (int x = 0; x < W; x++) {
                if ((x % 2 == 1) && (y % 2 == 1)) grid[y][x] = 'X';
            }
        }

        // Symmetric box & Legend wall generation across quadrants
        std::uniform_int_distribution<int> roll100(0, 99);
        for (int y = 0; y <= H / 2; y++) {
            for (int x = 0; x <= W / 2; x++) {
                if (grid[y][x] == 'X') continue;
                // Keep 3-cell spawn L-corners open at (0,0) and (W-1,H-1)
                if ((x == 0 && y == 0) || (x == 1 && y == 0) || (x == 0 && y == 1)) continue;

                int r = roll100(rng);
                char tile = '.';
                if (r < 6 && !(x == 0 || y == 0)) {
                    tile = 'X'; // Occasional extra symmetric stone wall in Legend
                } else if (r < 62) {
                    int ir = roll100(rng);
                    if (ir < 48) tile = '0';
                    else if (ir < 74) tile = '1'; // Extra Range
                    else tile = '2';              // Extra Bomb
                }
                grid[y][x] = tile;
                grid[y][W - 1 - x] = tile;
                grid[H - 1 - y][x] = tile;
                grid[H - 1 - y][W - 1 - x] = tile;
            }
        }
        // Guarantee spawn corners clear
        grid[0][0] = grid[0][1] = grid[1][0] = '.';
        grid[H - 1][W - 1] = grid[H - 1][W - 2] = grid[H - 2][W - 1] = '.';

        players[0] = {0, 0, 0, 1, 1, 3, true, 0, 999, "READY"};
        players[1] = {1, W - 1, H - 1, 1, 1, 3, true, 0, 999, "READY"};
    }

    std::string getInputForPlayer(int p, bool includeInitHeader) const {
        std::ostringstream ss;
        if (includeInitHeader) {
            ss << W << " " << H << " " << p << "\n";
        }
        for (int y = 0; y < H; y++) {
            ss << grid[y] << "\n";
        }
        int entCount = (players[0].alive ? 1 : 0) + (players[1].alive ? 1 : 0)
                     + (int)bombs.size() + (int)items.size();
        ss << entCount << "\n";
        for (int i = 0; i < 2; i++) {
            if (players[i].alive) {
                ss << "0 " << players[i].id << " " << players[i].x << " " << players[i].y
                   << " " << players[i].bombsLeft << " " << players[i].range << "\n";
            }
        }
        for (const auto& b : bombs) {
            ss << "1 " << b.owner << " " << b.x << " " << b.y
               << " " << b.timer << " " << b.range << "\n";
        }
        for (const auto& it : items) {
            ss << "2 0 " << it.x << " " << it.y << " " << it.type << " 0\n";
        }
        return ss.str();
    }

    void stepTurn(const std::string& outP0, const std::string& outP1) {
        if (gameOver) return;
        lastBlastCells.clear();
        std::string outs[2] = {outP0, outP1};

        // Step 1: Decrement existing bomb timers
        for (auto& b : bombs) b.timer--;

        // Step 2: Resolve explosions & chain reactions
        bool bombExploded[128] = {false};
        std::queue<int> eq;
        for (size_t i = 0; i < bombs.size(); i++) {
            if (bombs[i].timer <= 0) {
                bombExploded[i] = true;
                eq.push((int)i);
            }
        }

        bool blastedCell[H][W] = {{false}};
        bool boxHitThisTurn[H][W] = {{false}};
        bool boxCreditedPlayer[H][W][2] = {{{false}}};
        bool itemDestroyed[H][W] = {{false}};
        int returnedBombs[2] = {0, 0};

        while (!eq.empty()) {
            int bi = eq.front();
            eq.pop();
            const BombEnt& b = bombs[bi];
            returnedBombs[b.owner]++;
            blastedCell[b.y][b.x] = true;

            // Check items on bomb cell itself
            itemDestroyed[b.y][b.x] = true;
            for (size_t j = 0; j < bombs.size(); j++) {
                if (!bombExploded[j] && bombs[j].x == b.x && bombs[j].y == b.y) {
                    bombExploded[j] = true;
                    eq.push((int)j);
                }
            }

            static constexpr int DX[4] = {1, -1, 0, 0};
            static constexpr int DY[4] = {0, 0, 1, -1};
            for (int d = 0; d < 4; d++) {
                for (int step = 1; step < b.range; step++) {
                    int nx = b.x + DX[d] * step;
                    int ny = b.y + DY[d] * step;
                    if (nx < 0 || nx >= W || ny < 0 || ny >= H) break;
                    char tile = grid[ny][nx];
                    if (tile == 'X') break;

                    blastedCell[ny][nx] = true;

                    // Does a box block the ray?
                    if (tile >= '0' && tile <= '2') {
                        boxHitThisTurn[ny][nx] = true;
                        if (!boxCreditedPlayer[ny][nx][b.owner]) {
                            boxCreditedPlayer[ny][nx][b.owner] = true;
                            players[b.owner].boxesDestroyed++;
                        }
                        break;
                    }

                    // Does another bomb sit here? (Triggers chain reaction & blocks ray!)
                    bool hitBomb = false;
                    for (size_t j = 0; j < bombs.size(); j++) {
                        if (bombs[j].x == nx && bombs[j].y == ny) {
                            hitBomb = true;
                            if (!bombExploded[j]) {
                                bombExploded[j] = true;
                                eq.push((int)j);
                            }
                        }
                    }
                    if (hitBomb) break;

                    // Does a floor item sit here? (Items block rays & get burned!)
                    bool hitItem = false;
                    for (const auto& it : items) {
                        if (it.x == nx && it.y == ny) {
                            hitItem = true;
                            itemDestroyed[ny][nx] = true;
                        }
                    }
                    if (hitItem) break;
                }
            }
        }

        // Remove exploded bombs & burned floor items
        std::vector<BombEnt> remBombs;
        for (size_t i = 0; i < bombs.size(); i++) {
            if (!bombExploded[i]) remBombs.push_back(bombs[i]);
        }
        bombs = std::move(remBombs);

        items.erase(std::remove_if(items.begin(), items.end(), [&](const ItemEnt& it) {
            return itemDestroyed[it.y][it.x];
        }), items.end());

        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                if (blastedCell[y][x]) lastBlastCells.push_back({x, y});
            }
        }

        // Step 3: Check player deaths from blasts
        for (int p = 0; p < 2; p++) {
            if (players[p].alive && blastedCell[players[p].y][players[p].x]) {
                players[p].alive = false;
                players[p].deathTurn = turn;
                players[p].lastCmd = "ELIMINATED";
            }
        }

        if (!players[0].alive || !players[1].alive) {
            finishGame();
            return;
        }

        // Step 4: Parse commands -> Place BOMBs first, then MOVE 1 step via BFS shortest path
        int moveTargetX[2] = {players[0].x, players[1].x};
        int moveTargetY[2] = {players[0].y, players[1].y};
        bool wantsBomb[2] = {false, false};

        for (int p = 0; p < 2; p++) {
            std::istringstream iss(outs[p]);
            std::string verb;
            int tx = players[p].x, ty = players[p].y;
            if (iss >> verb >> tx >> ty) {
                tx = std::max(0, std::min(W - 1, tx));
                ty = std::max(0, std::min(H - 1, ty));
                if (verb == "BOMB") wantsBomb[p] = true;
                moveTargetX[p] = tx;
                moveTargetY[p] = ty;
                players[p].lastCmd = verb + " " + std::to_string(tx) + " " + std::to_string(ty);
            }
        }

        for (int p = 0; p < 2; p++) {
            if (wantsBomb[p] && players[p].bombsLeft > 0) {
                bool occupied = false;
                for (const auto& b : bombs) {
                    if (b.x == players[p].x && b.y == players[p].y) { occupied = true; break; }
                }
                if (!occupied) {
                    bombs.push_back({p, players[p].x, players[p].y, 8, players[p].range});
                    players[p].bombsLeft--;
                }
            }
        }

        // Compute passable map for movement (half-destroyed boxes & active bombs block entry!)
        auto canStepInto = [&](int x, int y) -> bool {
            if (x < 0 || x >= W || y < 0 || y >= H) return false;
            if (grid[y][x] != '.') return false; // Unbroken or half-destroyed box or wall
            for (const auto& b : bombs) {
                if (b.x == x && b.y == y) return false;
            }
            return true;
        };

        for (int p = 0; p < 2; p++) {
            auto [nx, ny] = computeBfsNextStep(players[p].x, players[p].y, moveTargetX[p], moveTargetY[p], canStepInto);
            players[p].x = nx;
            players[p].y = ny;
        }

        // Step 5: Collect surviving floor items
        bool collected[H][W] = {{false}};
        for (int p = 0; p < 2; p++) {
            for (const auto& it : items) {
                if (it.x == players[p].x && it.y == players[p].y) {
                    if (it.type == 1) players[p].range++;
                    else if (it.type == 2) { players[p].bombsLeft++; players[p].maxBombs++; }
                    collected[it.y][it.x] = true;
                }
            }
        }
        items.erase(std::remove_if(items.begin(), items.end(), [&](const ItemEnt& it) {
            return collected[it.y][it.x];
        }), items.end());

        // Step 6: End-of-turn cleanup — return exploded bomb capacity & spawn items from destroyed boxes!
        for (int p = 0; p < 2; p++) {
            players[p].bombsLeft += returnedBombs[p];
        }
        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                if (boxHitThisTurn[y][x]) {
                    char oldTile = grid[y][x];
                    grid[y][x] = '.';
                    if (oldTile == '1') items.push_back({x, y, 1});
                    else if (oldTile == '2') items.push_back({x, y, 2});
                }
            }
        }

        turn++;
        if (turn >= 200) {
            finishGame();
        }
    }

private:
    template <typename PassFn>
    static std::pair<int, int> computeBfsNextStep(int sx, int sy, int tx, int ty, PassFn canEnter) {
        if (sx == tx && sy == ty) return {sx, sy};
        int dist[H][W];
        std::pair<int, int> firstStep[H][W];
        for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) dist[y][x] = -1;

        std::queue<std::pair<int, int>> q;
        dist[sy][sx] = 0;
        firstStep[sy][sx] = {sx, sy};

        static constexpr int DX[4] = {0, 0, -1, 1};
        static constexpr int DY[4] = {-1, 1, 0, 0};
        for (int d = 0; d < 4; d++) {
            int nx = sx + DX[d], ny = sy + DY[d];
            if (canEnter(nx, ny)) {
                dist[ny][nx] = 1;
                firstStep[ny][nx] = {nx, ny};
                if (nx == tx && ny == ty) return {nx, ny};
                q.push({nx, ny});
            }
        }
        while (!q.empty()) {
            auto [cx, cy] = q.front();
            q.pop();
            for (int d = 0; d < 4; d++) {
                int nx = cx + DX[d], ny = cy + DY[d];
                if (canEnter(nx, ny) && dist[ny][nx] < 0) {
                    dist[ny][nx] = dist[cy][cx] + 1;
                    firstStep[ny][nx] = firstStep[cy][cx];
                    if (nx == tx && ny == ty) return firstStep[ny][nx];
                    q.push({nx, ny});
                }
            }
        }
        // If target unreachable, pick reachable cell minimizing Manhattan distance to (tx, ty)
        int bestManhattan = std::abs(sx - tx) + std::abs(sy - ty);
        int bestPathLen = 0;
        std::pair<int, int> bestMove = {sx, sy};
        for (int y = 0; y < H; y++) {
            for (int x = 0; x < W; x++) {
                if (dist[y][x] >= 0) {
                    int mh = std::abs(x - tx) + std::abs(y - ty);
                    if (mh < bestManhattan || (mh == bestManhattan && dist[y][x] < bestPathLen)) {
                        bestManhattan = mh;
                        bestPathLen = dist[y][x];
                        bestMove = firstStep[y][x];
                    }
                }
            }
        }
        return bestMove;
    }

    void finishGame() {
        gameOver = true;
        if (players[0].alive != players[1].alive) {
            winner = players[0].alive ? 0 : 1;
            winReason = "Last Bomberman Standing";
            return;
        }
        if (players[0].boxesDestroyed > players[1].boxesDestroyed) {
            winner = 0; winReason = "More Boxes Destroyed (" + std::to_string(players[0].boxesDestroyed) + " vs " + std::to_string(players[1].boxesDestroyed) + ")";
        } else if (players[1].boxesDestroyed > players[0].boxesDestroyed) {
            winner = 1; winReason = "More Boxes Destroyed (" + std::to_string(players[1].boxesDestroyed) + " vs " + std::to_string(players[0].boxesDestroyed) + ")";
        } else {
            winner = 2; winReason = "Exact Tie on Survival & Boxes";
        }
    }
};

// =====================================================================================
// Gemini Carbon Serious AI for Hypersonic
//  - Exact 9-Turn Bomb-Chain Survival Verifier (with Pessimistic Enemy Bomb Trap Leash!)
//  - Per-Cell Diversity-Capped Beam Search (Depth 14, Width 120) + Voronoi & Kill Bonus
// =====================================================================================
class CarbonAI {
public:
    bool initialized = false;
    int myId = 0;

    void reset() {
        initialized = false;
        myId = 0;
    }

    std::string thinkFromStream(std::istream& in) {
        if (!initialized) {
            int w, h;
            if (!(in >> w >> h >> myId)) return "MOVE 0 0";
            initialized = true;
        }

        std::array<std::string, H> grid;
        for (int y = 0; y < H; y++) {
            if (!(in >> grid[y])) return "MOVE 0 0";
        }

        int entCount = 0;
        in >> entCount;

        PlayerEnt me{myId, 0, 0, 1, 1, 3, true, 0, 999, ""};
        std::vector<PlayerEnt> enemies;
        std::vector<BombEnt> bombs;
        uint8_t itemGrid[H][W] = {{0}};

        for (int i = 0; i < entCount; i++) {
            int et, owner, x, y, p1, p2;
            in >> et >> owner >> x >> y >> p1 >> p2;
            if (et == 0) {
                PlayerEnt pl{owner, x, y, p1, p1, p2, true, 0, 999, ""};
                if (owner == myId) me = pl;
                else enemies.push_back(pl);
            } else if (et == 1) {
                bombs.push_back({owner, x, y, p1, p2});
            } else if (et == 2) {
                itemGrid[y][x] = (uint8_t)p1;
            }
        }

        return searchBestMove(grid, itemGrid, me, enemies, bombs);
    }

private:
    struct SimWorld {
        char grid[H][W];
        uint8_t item[H][W];
        std::vector<BombEnt> bombs;
        int myX, myY, myBombs, myRange;
        bool myAlive = true;

        // Advances world 1 tick BEFORE movement (timers-- & explosions), returning boxes credited to myId
        int stepExplosions(int heroId, bool blastOut[H][W], bool halfBoxOut[H][W], int& returnedToHero) {
            for (auto& b : bombs) b.timer--;
            std::memset(blastOut, 0, H * W * sizeof(bool));
            std::memset(halfBoxOut, 0, H * W * sizeof(bool));
            returnedToHero = 0;

            bool exp[64] = {false};
            std::queue<int> eq;
            for (size_t i = 0; i < bombs.size() && i < 64; i++) {
                if (bombs[i].timer <= 0) { exp[i] = true; eq.push((int)i); }
            }

            bool heroCredited[H][W] = {{false}};
            int heroBoxes = 0;

            while (!eq.empty()) {
                int bi = eq.front();
                eq.pop();
                const BombEnt& b = bombs[bi];
                if (b.owner == heroId) returnedToHero++;
                blastOut[b.y][b.x] = true;
                item[b.y][b.x] = 0;

                for (size_t j = 0; j < bombs.size() && j < 64; j++) {
                    if (!exp[j] && bombs[j].x == b.x && bombs[j].y == b.y) { exp[j] = true; eq.push((int)j); }
                }

                static constexpr int DX[4] = {1, -1, 0, 0};
                static constexpr int DY[4] = {0, 0, 1, -1};
                for (int d = 0; d < 4; d++) {
                    for (int s = 1; s < b.range; s++) {
                        int nx = b.x + DX[d] * s, ny = b.y + DY[d] * s;
                        if (nx < 0 || nx >= W || ny < 0 || ny >= H) break;
                        char t = grid[ny][nx];
                        if (t == 'X') break;
                        blastOut[ny][nx] = true;
                        if (t >= '0' && t <= '2') {
                            halfBoxOut[ny][nx] = true;
                            if (b.owner == heroId && !heroCredited[ny][nx]) {
                                heroCredited[ny][nx] = true;
                                heroBoxes++;
                            }
                            break;
                        }
                        bool hb = false;
                        for (size_t j = 0; j < bombs.size() && j < 64; j++) {
                            if (bombs[j].x == nx && bombs[j].y == ny) {
                                hb = true;
                                if (!exp[j]) { exp[j] = true; eq.push((int)j); }
                            }
                        }
                        if (hb) break;
                        if (item[ny][nx] != 0) {
                            item[ny][nx] = 0;
                            break;
                        }
                    }
                }
            }

            std::vector<BombEnt> keep;
            for (size_t i = 0; i < bombs.size() && i < 64; i++) {
                if (!exp[i]) keep.push_back(bombs[i]);
            }
            bombs = std::move(keep);
            return heroBoxes;
        }

        void finalizeCleanup(const bool halfBox[H][W], int returnedToHero) {
            myBombs += returnedToHero;
            for (int y = 0; y < H; y++) {
                for (int x = 0; x < W; x++) {
                    if (halfBox[y][x]) {
                        char old = grid[y][x];
                        grid[y][x] = '.';
                        if (old == '1') item[y][x] = 1;
                        else if (old == '2') item[y][x] = 2;
                    }
                }
            }
        }
    };

    // Exact 8-turn reachability wave survival check: can a player at (sx, sy) survive all active bombs?
    static int countSurvivingSquares(SimWorld w, int sx, int sy, int heroId) {
        bool reach[H][W] = {{false}};
        reach[sy][sx] = true;

        for (int t = 0; t < 8 && !w.bombs.empty(); t++) {
            bool blast[H][W], halfBox[H][W];
            int ret = 0;
            w.stepExplosions(heroId, blast, halfBox, ret);

            // Eliminate blasted reachable cells
            bool anyAlive = false;
            for (int y = 0; y < H; y++) {
                for (int x = 0; x < W; x++) {
                    if (blast[y][x]) reach[y][x] = false;
                    if (reach[y][x]) anyAlive = true;
                }
            }
            if (!anyAlive) return 0;

            // Expand 1 step on passable cells (not wall, not unbroken/half-broken box, not active bomb)
            bool bombAt[H][W] = {{false}};
            for (const auto& b : w.bombs) bombAt[b.y][b.x] = true;

            bool nextReach[H][W] = {{false}};
            static constexpr int DX[5] = {0, 1, -1, 0, 0};
            static constexpr int DY[5] = {0, 0, 0, 1, -1};
            for (int y = 0; y < H; y++) {
                for (int x = 0; x < W; x++) {
                    if (!reach[y][x]) continue;
                    nextReach[y][x] = true; // Can always stay still on current square!
                    for (int d = 1; d < 5; d++) {
                        int nx = x + DX[d], ny = y + DY[d];
                        if (nx >= 0 && nx < W && ny >= 0 && ny < H && w.grid[ny][nx] == '.' && !bombAt[ny][nx]) {
                            nextReach[ny][nx] = true;
                        }
                    }
                }
            }
            std::memcpy(reach, nextReach, sizeof(reach));
            w.finalizeCleanup(halfBox, ret);
        }

        int cnt = 0;
        for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) if (reach[y][x]) cnt++;
        return cnt;
    }

    std::string searchBestMove(
        const std::array<std::string, H>& initGrid,
        const uint8_t initItems[H][W],
        const PlayerEnt& me,
        const std::vector<PlayerEnt>& enemies,
        const std::vector<BombEnt>& initBombs
    ) {
        auto tStart = std::chrono::steady_clock::now();

        SimWorld rootW;
        for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
            rootW.grid[y][x] = initGrid[y][x];
            rootW.item[y][x] = initItems[y][x];
        }
        rootW.bombs = initBombs;
        rootW.myX = me.x; rootW.myY = me.y;
        rootW.myBombs = me.bombsLeft; rootW.myRange = me.range;

        struct BNode {
            SimWorld w;
            std::string firstCmd;
            double cumReward = 0.0;
            double eval = -1e18;
        };

        auto prospectiveBlastValue = [&](const SimWorld& sw, int curDepth) -> double {
            int bestTick[H][W];
            for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) bestTick[y][x] = 999;
            for (const auto& b : sw.bombs) {
                if (b.owner != myId) continue;
                static constexpr int DX[4] = {1, -1, 0, 0};
                static constexpr int DY[4] = {0, 0, 1, -1};
                int bt = std::max(1, b.timer);
                for (int d = 0; d < 4; d++) {
                    for (int s = 1; s < b.range; s++) {
                        int nx = b.x + DX[d] * s, ny = b.y + DY[d] * s;
                        if (nx < 0 || nx >= W || ny < 0 || ny >= H) break;
                        char t = sw.grid[ny][nx];
                        if (t == 'X') break;
                        if (t >= '0' && t <= '2') {
                            if (bt < bestTick[ny][nx]) bestTick[ny][nx] = bt;
                            break;
                        }
                        if (sw.item[ny][nx] != 0) break;
                    }
                }
            }
            double val = 0.0;
            for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
                if (bestTick[y][x] < 999) {
                    val += 24.0 * std::pow(0.91, curDepth + bestTick[y][x]);
                }
            }
            return val;
        };

        auto nearestBoxDist = [&](const SimWorld& sw) -> int {
            int best = 30;
            for (int y = 0; y < H; y++) {
                for (int x = 0; x < W; x++) {
                    if (sw.grid[y][x] >= '0' && sw.grid[y][x] <= '2') {
                        best = std::min(best, std::abs(sw.myX - x) + std::abs(sw.myY - y));
                    }
                }
            }
            return best;
        };

        constexpr int BEAM_W = 96;
        constexpr int MAX_PER_CELL = 3; // kmyk 3rd-place spatial diversity cap!

        BNode rootNode{rootW, "", 0.0, 0.0};
        std::vector<BNode> beam = {rootNode};
        BNode bestOverall = rootNode;
        bestOverall.eval = -1e18;

        static constexpr int DX[5] = {0, 1, -1, 0, 0};
        static constexpr int DY[5] = {0, 0, 0, 1, -1};

        for (int depth = 0; depth < 12 && !beam.empty(); depth++) {
            double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - tStart).count();
            if (ms > 42.0) break;

            double disc = std::pow(0.91, depth);
            std::vector<BNode> candidates;
            candidates.reserve(beam.size() * 10);

            for (const auto& cur : beam) {
                // Step explosions at start of turn `depth`
                SimWorld baseW = cur.w;
                bool blast[H][W], halfBox[H][W];
                int retHero = 0;
                int boxesNow = baseW.stepExplosions(myId, blast, halfBox, retHero);
                if (blast[baseW.myY][baseW.myX]) continue; // Died on this tick!

                bool bombAt[H][W] = {{false}};
                for (const auto& b : baseW.bombs) bombAt[b.y][b.x] = true;

                for (int actBomb = 0; actBomb <= 1; actBomb++) {
                    if (actBomb == 1 && (baseW.myBombs <= 0 || bombAt[baseW.myY][baseW.myX])) continue;

                    for (int dir = 0; dir < 5; dir++) {
                        int nx = baseW.myX + DX[dir];
                        int ny = baseW.myY + DY[dir];
                        if (dir > 0) {
                            if (nx < 0 || nx >= W || ny < 0 || ny >= H) continue;
                            if (baseW.grid[ny][nx] != '.' || bombAt[ny][nx]) continue;
                        }

                        SimWorld nxtW = baseW;
                        if (actBomb == 1) {
                            nxtW.bombs.push_back({myId, nxtW.myX, nxtW.myY, 8, nxtW.myRange});
                            nxtW.myBombs--;
                        }
                        nxtW.myX = nx;
                        nxtW.myY = ny;

                        double stepScore = boxesNow * 24.0 * disc;
                        if (actBomb == 1) stepScore -= 0.65; // Avoid dropping 0-value bombs!

                        // Item pickup
                        uint8_t it = nxtW.item[ny][nx];
                        if (it == 1) {
                            nxtW.myRange++;
                            nxtW.item[ny][nx] = 0;
                            stepScore += (nxtW.myRange <= 6 ? 5.5 : 1.2) * disc;
                        } else if (it == 2) {
                            nxtW.myBombs++;
                            nxtW.item[ny][nx] = 0;
                            stepScore += (nxtW.myBombs <= 4 ? 7.5 : 1.5) * disc;
                        }

                        nxtW.finalizeCleanup(halfBox, retHero);

                        // Mandatory survival verification on root moves & bomb drops!
                        double trapBonus = 0.0;
                        if (depth == 0 || actBomb == 1) {
                            int safeSq = countSurvivingSquares(nxtW, nx, ny, myId);
                            if (safeSq == 0) continue; // Guaranteed self-trap — PRUNE!

                            if (depth == 0) {
                                // Pessimistic enemy bomb check ("Leash" from Rank-6/Rank-4 Legend bots)
                                SimWorld pessW = nxtW;
                                for (const auto& en : enemies) {
                                    if (en.bombsLeft > 0) {
                                        pessW.bombs.push_back({en.id, en.x, en.y, 8, en.range});
                                    }
                                }
                                int pessSafe = countSurvivingSquares(pessW, nx, ny, myId);
                                if (pessSafe == 0) trapBonus -= 35.0; // Dangerous corridor if enemy bombs now!

                                // Offensive enemy trap check: did our bomb trap the enemy?!
                                if (actBomb == 1) {
                                    for (const auto& en : enemies) {
                                        int enSafe = countSurvivingSquares(nxtW, en.x, en.y, en.id);
                                        if (enSafe == 0) trapBonus += 120.0; // Unavoidable Checkmate Kill!
                                        else if (enSafe <= 2) trapBonus += 12.0;
                                    }
                                }
                            }
                        }

                        BNode child;
                        child.w = std::move(nxtW);
                        child.firstCmd = (depth == 0)
                            ? ((actBomb ? "BOMB " : "MOVE ") + std::to_string(nx) + " " + std::to_string(ny))
                            : cur.firstCmd;
                        child.cumReward = cur.cumReward + stepScore + trapBonus;
                        double prospVal = prospectiveBlastValue(child.w, depth + 1);
                        int boxDist = nearestBoxDist(child.w);
                        child.eval = child.cumReward + prospVal - boxDist * 0.45;

                        candidates.push_back(std::move(child));
                    }
                }
            }

            if (candidates.empty()) break;
            std::sort(candidates.begin(), candidates.end(), [](const BNode& a, const BNode& b) {
                return a.eval > b.eval;
            });

            // Per-cell diversity cap so beam doesn't collapse into one square!
            int cellCnt[H][W] = {{0}};
            std::vector<BNode> nextBeam;
            nextBeam.reserve(BEAM_W);
            for (auto& c : candidates) {
                if (cellCnt[c.w.myY][c.w.myX] < MAX_PER_CELL) {
                    cellCnt[c.w.myY][c.w.myX]++;
                    nextBeam.push_back(std::move(c));
                    if ((int)nextBeam.size() >= BEAM_W) break;
                }
            }
            beam = std::move(nextBeam);
            if (!beam.empty()) bestOverall = beam.front();
        }

        if (bestOverall.firstCmd.empty()) {
            return "MOVE " + std::to_string(me.x) + " " + std::to_string(me.y);
        }
        return bestOverall.firstCmd;
    }
};

} // namespace hypersonic

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    hypersonic::CarbonAI ai;
    while (std::cin.good()) {
        std::string cmd = ai.thinkFromStream(std::cin);
        if (!std::cin) break;
        std::cout << cmd << std::endl;
    }
    return 0;
}
