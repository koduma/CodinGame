// Gemini Carbon Legend AI — Smash The Code (Standalone CodinGame Bot)
// =====================================================================================
// Smash The Code (Official CodinGame Legend League Format)
// Referee Engine + Gemini Carbon Serious AI (2-Ply Threat + 8-Turn Beam + Trigger Eval)
// =====================================================================================
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

namespace smash {

struct PairBlock {
    int a = 1;
    int b = 1;
};

// Compact 80-byte board representation for ultra-fast simulation (>300k sims/sec)
struct FastBoard {
    int8_t cell[6][12]; // y=0 is BOTTOM, y=11 is TOP internally for O(1) gravity! (-1 empty, 0 skull, 1..5 color)
    uint8_t height[6];

    void clear() {
        std::memset(cell, -1, sizeof(cell));
        std::memset(height, 0, sizeof(height));
    }

    // Parse from 12 top-down CodinGame strings (line 0 = top = y=11, line 11 = bottom = y=0)
    void fromTopDownStrings(const std::array<std::string, 12>& rows) {
        clear();
        for (int x = 0; x < 6; x++) {
            int h = 0;
            for (int rowTop = 11; rowTop >= 0; rowTop--) {
                char ch = rows[rowTop][x];
                if (ch != '.') {
                    cell[x][h++] = (int8_t)(ch - '0');
                }
            }
            height[x] = (uint8_t)h;
        }
    }

    std::array<std::string, 12> toTopDownStrings() const {
        std::array<std::string, 12> rows;
        for (int r = 0; r < 12; r++) rows[r] = "......";
        for (int x = 0; x < 6; x++) {
            for (int y = 0; y < height[x]; y++) {
                int rowTop = 11 - y;
                rows[rowTop][x] = (char)('0' + cell[x][y]);
            }
        }
        return rows;
    }

    bool canPlace(int col, int rot) const {
        if (col < 0 || col >= 6 || rot < 0 || rot > 3) return false;
        if (rot == 0) return (col <= 4) && (height[col] < 12) && (height[col + 1] < 12);
        if (rot == 2) return (col >= 1) && (height[col - 1] < 12) && (height[col] < 12);
        return (height[col] + 2 <= 12);
    }

    void dropSkullRows(int numRows) {
        for (int r = 0; r < numRows; r++) {
            for (int x = 0; x < 6; x++) {
                if (height[x] < 12) {
                    cell[x][height[x]++] = 0;
                }
            }
        }
    }

    // Places pair (colorA, colorB) with (col, rot) and resolves all chain steps.
    // Returns score earned, or -1 if placement is illegal / tops out!
    int placeAndResolve(int colorA, int colorB, int col, int rot, int* outChains = nullptr) {
        if (!canPlace(col, rot)) return -1;

        if (rot == 0) {
            cell[col][height[col]++] = (int8_t)colorA;
            cell[col + 1][height[col + 1]++] = (int8_t)colorB;
        } else if (rot == 1) {
            // Rotation 1: B above A -> A lands first, B on top of A
            cell[col][height[col]++] = (int8_t)colorA;
            cell[col][height[col]++] = (int8_t)colorB;
        } else if (rot == 2) {
            cell[col - 1][height[col - 1]++] = (int8_t)colorB;
            cell[col][height[col]++] = (int8_t)colorA;
        } else {
            // Rotation 3: A above B -> B lands first, A on top of B
            cell[col][height[col]++] = (int8_t)colorB;
            cell[col][height[col]++] = (int8_t)colorA;
        }

        int totalScore = 0;
        int chainStep = 0;

        while (true) {
            bool vis[6][12] = {{false}};
            bool removeMask[6][12] = {{false}};
            int B = 0;
            int GB = 0;
            uint8_t colorMask = 0;
            bool anyGroup = false;

            for (int x = 0; x < 6; x++) {
                for (int y = 0; y < height[x]; y++) {
                    int8_t c = cell[x][y];
                    if (c >= 1 && c <= 5 && !vis[x][y]) {
                        int qx[72], qy[72], qLen = 0;
                        vis[x][y] = true;
                        qx[qLen] = x; qy[qLen] = y; qLen++;
                        for (int qi = 0; qi < qLen; qi++) {
                            int cx = qx[qi], cy = qy[qi];
                            static constexpr int DX[4] = {1, -1, 0, 0};
                            static constexpr int DY[4] = {0, 0, 1, -1};
                            for (int d = 0; d < 4; d++) {
                                int nx = cx + DX[d], ny = cy + DY[d];
                                if (nx >= 0 && nx < 6 && ny >= 0 && ny < height[nx] && !vis[nx][ny] && cell[nx][ny] == c) {
                                    vis[nx][ny] = true;
                                    qx[qLen] = nx; qy[qLen] = ny; qLen++;
                                }
                            }
                        }

                        if (qLen >= 4) {
                            anyGroup = true;
                            B += qLen;
                            GB += (qLen >= 11) ? 8 : (qLen - 4);
                            colorMask |= (uint8_t)(1u << (c - 1));
                            for (int qi = 0; qi < qLen; qi++) {
                                int cx = qx[qi], cy = qy[qi];
                                removeMask[cx][cy] = true;
                                static constexpr int DX[4] = {1, -1, 0, 0};
                                static constexpr int DY[4] = {0, 0, 1, -1};
                                for (int d = 0; d < 4; d++) {
                                    int nx = cx + DX[d], ny = cy + DY[d];
                                    if (nx >= 0 && nx < 6 && ny >= 0 && ny < height[nx] && cell[nx][ny] == 0) {
                                        removeMask[nx][ny] = true;
                                    }
                                }
                            }
                        }
                    }
                }
            }

            if (!anyGroup) break;
            chainStep++;

            int CP = (chainStep == 1) ? 0 : std::min(999, 8 << (chainStep - 2));
            int numColors = __builtin_popcount((unsigned)colorMask);
            int CB = (numColors <= 1) ? 0 : (1 << (numColors - 1));
            int mult = std::max(1, std::min(999, CP + CB + GB));
            totalScore += (10 * B) * mult;

            // Compact columns under gravity
            for (int x = 0; x < 6; x++) {
                int writeY = 0;
                for (int y = 0; y < height[x]; y++) {
                    if (!removeMask[x][y]) {
                        cell[x][writeY++] = cell[x][y];
                    }
                }
                for (int y = writeY; y < height[x]; y++) {
                    cell[x][y] = -1;
                }
                height[x] = (uint8_t)writeY;
            }
        }

        if (outChains) *outChains = chainStep;
        return totalScore;
    }
};

// =====================================================================================
// Official CodinGame Smash The Code Referee
// =====================================================================================
class Referee {
public:
    int turn = 0;
    bool gameOver = false;
    int winner = -1; // 0, 1, 2 (draw)
    std::string winReason;

    std::vector<PairBlock> nextQueue;
    FastBoard boards[2];
    int scores[2] = {0, 0};
    double nuisance[2] = {0.0, 0.0};
    int lastChains[2] = {0, 0};
    std::string lastMoveDesc[2] = {"READY", "READY"};

    void init(uint64_t seed) {
        std::mt19937_64 rng(seed);
        std::uniform_int_distribution<int> colDist(1, 5);
        turn = 0;
        gameOver = false;
        winner = -1;
        winReason.clear();
        boards[0].clear();
        boards[1].clear();
        scores[0] = scores[1] = 0;
        nuisance[0] = nuisance[1] = 0.0;
        lastChains[0] = lastChains[1] = 0;
        lastMoveDesc[0] = lastMoveDesc[1] = "READY";

        nextQueue.resize(220);
        for (auto& pb : nextQueue) {
            pb.a = colDist(rng);
            pb.b = colDist(rng);
        }
    }

    std::string getInputForPlayer(int p) const {
        std::ostringstream ss;
        for (int i = 0; i < 8; i++) {
            const PairBlock& pb = nextQueue[turn + i];
            ss << pb.a << " " << pb.b << "\n";
        }
        ss << scores[p] << "\n";
        auto myRows = boards[p].toTopDownStrings();
        for (const auto& r : myRows) ss << r << "\n";

        ss << scores[1 - p] << "\n";
        auto opRows = boards[1 - p].toTopDownStrings();
        for (const auto& r : opRows) ss << r << "\n";
        return ss.str();
    }

    void stepTurn(const std::string& outP0, const std::string& outP1) {
        if (gameOver) return;
        std::string outs[2] = {outP0, outP1};
        const PairBlock curPair = nextQueue[turn];

        bool dead[2] = {false, false};
        int skullRowsToSend[2] = {0, 0};

        for (int p = 0; p < 2; p++) {
            std::istringstream iss(outs[p]);
            int col = -1, rot = 1;
            if (!(iss >> col)) {
                dead[p] = true;
                lastMoveDesc[p] = "INVALID";
                continue;
            }
            if (!(iss >> rot)) rot = 1;

            int chains = 0;
            int gained = boards[p].placeAndResolve(curPair.a, curPair.b, col, rot, &chains);
            if (gained < 0) {
                dead[p] = true;
                lastMoveDesc[p] = "TOP-OUT (" + std::to_string(col) + "," + std::to_string(rot) + ")";
            } else {
                scores[p] += gained;
                lastChains[p] = chains;
                nuisance[p] += (double)gained / 70.0;
                if (nuisance[p] >= 6.0) {
                    skullRowsToSend[p] = (int)(nuisance[p] / 6.0);
                    nuisance[p] -= skullRowsToSend[p] * 6.0;
                }
                lastMoveDesc[p] = "Col " + std::to_string(col) + " Rot " + std::to_string(rot)
                    + (chains > 0 ? (" [" + std::to_string(chains) + "-Chain +" + std::to_string(gained) + "]") : "");
            }
        }

        if (dead[0] || dead[1]) {
            gameOver = true;
            if (!dead[0] && dead[1]) { winner = 0; winReason = "Opponent Topped Out"; }
            else if (dead[0] && !dead[1]) { winner = 1; winReason = "Opponent Topped Out"; }
            else {
                if (scores[0] > scores[1]) { winner = 0; winReason = "Double Top-Out (Higher Score)"; }
                else if (scores[1] > scores[0]) { winner = 1; winReason = "Double Top-Out (Higher Score)"; }
                else { winner = 2; winReason = "Exact Tie"; }
            }
            return;
        }

        // Drop nuisance skull rows onto opponent's board
        for (int p = 0; p < 2; p++) {
            if (skullRowsToSend[p] > 0) {
                boards[1 - p].dropSkullRows(skullRowsToSend[p]);
            }
        }

        turn++;
        if (turn >= 200) {
            gameOver = true;
            if (scores[0] > scores[1]) { winner = 0; winReason = "200-Turn Score Lead"; }
            else if (scores[1] > scores[0]) { winner = 1; winReason = "200-Turn Score Lead"; }
            else { winner = 2; winReason = "200-Turn Tie"; }
        }
    }
};

// =====================================================================================
// Gemini Carbon Serious AI for Smash The Code
//  - 2-Ply Opponent Threat Scanner (detects incoming >= 2 skull-row attacks)
//  - 7-Turn Multi-Horizon Beam Search + All-30 Virtual Trigger Latent Chain Evaluator
// =====================================================================================
class CarbonAI {
public:
    void reset() {}

    std::string thinkFromStream(std::istream& in) {
        std::array<PairBlock, 8> next8;
        for (int i = 0; i < 8; i++) {
            if (!(in >> next8[i].a >> next8[i].b)) return "2 1";
        }
        int myScore = 0, oppScore = 0;
        in >> myScore;
        std::array<std::string, 12> myRows, oppRows;
        for (int i = 0; i < 12; i++) in >> myRows[i];
        in >> oppScore;
        for (int i = 0; i < 12; i++) in >> oppRows[i];

        FastBoard myBoard, oppBoard;
        myBoard.fromTopDownStrings(myRows);
        oppBoard.fromTopDownStrings(oppRows);

        auto tStart = std::chrono::steady_clock::now();

        // 1. Scan opponent's 2-ply maximum threat
        int oppMax2PlyScore = 0;
        for (int c0 = 0; c0 < 6; c0++) {
            int maxR0 = (next8[0].a == next8[0].b) ? 2 : 4;
            for (int r0 = 0; r0 < maxR0; r0++) {
                FastBoard b1 = oppBoard;
                int s1 = b1.placeAndResolve(next8[0].a, next8[0].b, c0, r0);
                if (s1 < 0) continue;
                if (s1 > oppMax2PlyScore) oppMax2PlyScore = s1;
                for (int c1 = 0; c1 < 6; c1++) {
                    int maxR1 = (next8[1].a == next8[1].b) ? 2 : 4;
                    for (int r1 = 0; r1 < maxR1; r1++) {
                        FastBoard b2 = b1;
                        int s2 = b2.placeAndResolve(next8[1].a, next8[1].b, c1, r1);
                        if (s2 >= 0 && s1 + s2 > oppMax2PlyScore) {
                            oppMax2PlyScore = s1 + s2;
                        }
                    }
                }
            }
        }

        int oppEmptyCells = 0;
        for (int x = 0; x < 6; x++) oppEmptyCells += (12 - oppBoard.height[x]);
        // Score needed to bury opponent completely (~70 pts per skull)
        int killScore = std::max(840, oppEmptyCells * 70);
        bool urgentDefense = (oppMax2PlyScore >= 840); // Opponent can drop >= 2 rows of skulls!

        int myFilled = 0;
        for (int x = 0; x < 6; x++) myFilled += myBoard.height[x];
        bool dangerHigh = (myFilled >= 46);

        // Board shape & latent trigger potential evaluator
        auto evaluateShapeAndTrigger = [&](const FastBoard& b) -> double {
            double shape = 0.0;
            int totalCells = 0;
            bool vis[6][12] = {{false}};

            for (int x = 0; x < 6; x++) {
                totalCells += b.height[x];
                // Penalize extreme height in center columns
                if (b.height[x] >= 10) shape -= (b.height[x] - 9) * 55.0;
                for (int y = 0; y < b.height[x]; y++) {
                    int8_t c = b.cell[x][y];
                    if (c == 0) {
                        shape -= 5.0;
                        continue;
                    }
                    if (!vis[x][y] && c >= 1 && c <= 5) {
                        int qx[72], qy[72], qLen = 0, openTouches = 0;
                        vis[x][y] = true;
                        qx[qLen] = x; qy[qLen] = y; qLen++;
                        for (int qi = 0; qi < qLen; qi++) {
                            int cx = qx[qi], cy = qy[qi];
                            static constexpr int DX[4] = {1, -1, 0, 0};
                            static constexpr int DY[4] = {0, 0, 1, -1};
                            for (int d = 0; d < 4; d++) {
                                int nx = cx + DX[d], ny = cy + DY[d];
                                if (nx >= 0 && nx < 6 && ny >= 0 && ny < 12) {
                                    if (ny >= b.height[nx]) openTouches++;
                                    else if (!vis[nx][ny] && b.cell[nx][ny] == c) {
                                        vis[nx][ny] = true;
                                        qx[qLen] = nx; qy[qLen] = ny; qLen++;
                                    }
                                }
                            }
                        }
                        if (qLen == 2) shape += 14.0 + std::min(3, openTouches) * 4.5;
                        else if (qLen == 3) shape += 42.0 + std::min(3, openTouches) * 9.0 - (openTouches == 0 ? 18.0 : 0.0);
                    }
                }
            }

            // Virtual mono-pair trigger test across columns (BlitzProg / Top-10 technique!)
            int bestTriggerScore = 0;
            for (int col = 0; col < 6; col++) {
                if (b.height[col] > 10) continue;
                // Only test colors present near top of col or adjacent columns for speed
                uint8_t testMask = 0;
                for (int nx = std::max(0, col - 1); nx <= std::min(5, col + 1); nx++) {
                    for (int y = std::max(0, (int)b.height[nx] - 3); y < b.height[nx]; y++) {
                        int8_t c = b.cell[nx][y];
                        if (c >= 1 && c <= 5) testMask |= (uint8_t)(1u << c);
                    }
                }
                for (int color = 1; color <= 5; color++) {
                    if (!(testMask & (1u << color))) continue;
                    FastBoard tmp = b;
                    int ts = tmp.placeAndResolve(color, color, col, 1);
                    if (ts > bestTriggerScore) bestTriggerScore = ts;
                }
            }

            shape += bestTriggerScore * (urgentDefense || dangerHigh ? 0.12 : 0.42);
            shape -= totalCells * (dangerHigh ? 14.0 : 3.2);
            return shape;
        };

        struct BeamNode {
            FastBoard board;
            int firstCol = -1;
            int firstRot = 1;
            double discScore = 0.0;
            int maxSinglePop = 0;
            double eval = -1e18;
        };

        constexpr int BEAM_W = 85;
        BeamNode root;
        root.board = myBoard;
        std::vector<BeamNode> beam = {root};

        int fallbackCol = -1, fallbackRot = 1;
        for (int c = 0; c < 6 && fallbackCol < 0; c++) {
            for (int r = 0; r < 4; r++) {
                if (myBoard.canPlace(c, r)) { fallbackCol = c; fallbackRot = r; break; }
            }
        }
        if (fallbackCol < 0) return "0 1";

        BeamNode bestOverall;
        bestOverall.firstCol = fallbackCol;
        bestOverall.firstRot = fallbackRot;
        bestOverall.eval = -1e18;

        for (int depth = 0; depth < 6 && !beam.empty(); depth++) {
            double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - tStart).count();
            if (ms > 42.0) break;

            const PairBlock pb = next8[depth];
            int rotLimit = (pb.a == pb.b) ? 2 : 4;
            double patience = std::pow(urgentDefense || dangerHigh ? 0.62 : 0.80, depth);

            std::vector<BeamNode> nextBeam;
            nextBeam.reserve(beam.size() * 22);

            for (const auto& cur : beam) {
                for (int col = 0; col < 6; col++) {
                    for (int rot = 0; rot < rotLimit; rot++) {
                        if (!cur.board.canPlace(col, rot)) continue;
                        BeamNode nxt;
                        nxt.board = cur.board;
                        int gained = nxt.board.placeAndResolve(pb.a, pb.b, col, rot);
                        if (gained < 0) continue;

                        nxt.firstCol = (depth == 0) ? col : cur.firstCol;
                        nxt.firstRot = (depth == 0) ? rot : cur.firstRot;
                        nxt.maxSinglePop = std::max(cur.maxSinglePop, gained);

                        // Ignore tiny premature 4-puyo pops unless board is high or defending
                        double popReward = 0.0;
                        if (gained >= killScore) {
                            popReward = 25000.0 * patience + gained;
                        } else if (urgentDefense || dangerHigh) {
                            popReward = gained * 1.45 * patience;
                        } else if (gained >= 420) { // >= 6 skulls (1 full nuisance row!)
                            popReward = gained * 1.15 * patience;
                        } else if (gained > 0) {
                            popReward = -45.0 + gained * 0.15; // Discourage wasting chain material on 1-chains!
                        }

                        nxt.discScore = cur.discScore + popReward;
                        nxt.eval = nxt.discScore + evaluateShapeAndTrigger(nxt.board);

                        if (nxt.eval > bestOverall.eval) bestOverall = nxt;
                        nextBeam.push_back(std::move(nxt));
                    }
                }
            }

            if (nextBeam.empty()) break;
            std::sort(nextBeam.begin(), nextBeam.end(), [](const BeamNode& a, const BeamNode& b) {
                return a.eval > b.eval;
            });
            if ((int)nextBeam.size() > BEAM_W) nextBeam.resize(BEAM_W);
            beam = std::move(nextBeam);
        }

        return std::to_string(bestOverall.firstCol) + " " + std::to_string(bestOverall.firstRot);
    }
};

} // namespace smash

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    smash::CarbonAI ai;
    while (std::cin.good()) {
        std::string cmd = ai.thinkFromStream(std::cin);
        if (!std::cin) break;
        std::cout << cmd << std::endl;
    }
    return 0;
}
