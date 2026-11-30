// Gemini Carbon Legend AI — Fall Challenge 2020 / Witch's Brew (Standalone CodinGame Bot)
// =====================================================================================
// Fall Challenge 2020 (Witch's Brew - Official Legend League Format)
// Referee Engine + Gemini Carbon Serious AI (Zobrist-Hashed Non-Greedy Beam Search)
// =====================================================================================
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

namespace fc2020 {

struct PotionRecipe {
    std::array<int, 4> delta;
    int basePrice;
};

struct SpellDef {
    std::array<int, 4> delta;
    bool repeatable;
};

inline constexpr std::array<SpellDef, 4> INITIAL_PLAYER_SPELLS = {{
    {{ 2,  0,  0,  0}, false},
    {{-1,  1,  0,  0}, false},
    {{ 0, -1,  1,  0}, false},
    {{ 0,  0, -1,  1}, false},
}};

inline constexpr std::array<PotionRecipe, 36> ALL_POTION_RECIPES = {{
    {{-2, -2,  0,  0},  6}, {{-3, -2,  0,  0},  7}, {{ 0, -4,  0,  0},  8}, {{-2,  0, -2,  0},  8},
    {{-2, -3,  0,  0},  8}, {{-3,  0, -2,  0},  9}, {{ 0, -2, -2,  0}, 10}, {{ 0, -5,  0,  0}, 10},
    {{-2,  0,  0, -2}, 10}, {{-2,  0, -3,  0}, 11}, {{-3,  0,  0, -2}, 11}, {{ 0,  0, -4,  0}, 12},
    {{ 0, -2,  0, -2}, 12}, {{ 0, -3, -2,  0}, 12}, {{ 0, -2, -3,  0}, 13}, {{ 0,  0, -2, -2}, 14},
    {{ 0, -3,  0, -2}, 14}, {{-2,  0,  0, -3}, 14}, {{ 0,  0, -5,  0}, 15}, {{ 0,  0,  0, -4}, 16},
    {{ 0, -2,  0, -3}, 16}, {{ 0,  0, -3, -2}, 17}, {{ 0,  0, -2, -3}, 18}, {{ 0,  0,  0, -5}, 20},
    {{-2, -1,  0, -1},  9}, {{ 0, -2, -1, -1}, 12}, {{-1,  0, -2, -1}, 12}, {{-2, -2, -2,  0}, 13},
    {{-2, -2,  0, -2}, 15}, {{-2,  0, -2, -2}, 17}, {{ 0, -2, -2, -2}, 19},
    {{-1, -1, -1, -1}, 12}, {{-3, -1, -1, -1}, 14}, {{-1, -3, -1, -1}, 16}, {{-1, -1, -3, -1}, 18},
    {{-1, -1, -1, -3}, 20},
}};

inline constexpr std::array<SpellDef, 42> ALL_TOME_SPELLS = {{
    {{-3,  0,  0,  1}, true }, {{ 3, -1,  0,  0}, true }, {{ 1,  1,  0,  0}, false}, {{ 0,  0,  1,  0}, false},
    {{ 3,  0,  0,  0}, false}, {{ 2,  3, -2,  0}, true }, {{ 2,  1, -2,  1}, true }, {{ 3,  0,  1, -1}, true },
    {{ 3, -2,  1,  0}, true }, {{ 2, -3,  2,  0}, true }, {{ 2,  2,  0, -1}, true }, {{-4,  0,  2,  0}, true },
    {{ 2,  1,  0,  0}, false}, {{ 4,  0,  0,  0}, false}, {{ 0,  0,  0,  1}, false}, {{ 0,  2,  0,  0}, false},
    {{ 1,  0,  1,  0}, false}, {{-2,  0,  1,  0}, true }, {{-1, -1,  0,  1}, true }, {{ 0,  2, -1,  0}, true },
    {{ 2, -2,  0,  1}, true }, {{-3,  1,  1,  0}, true }, {{ 0,  2, -2,  1}, true }, {{ 1, -3,  1,  1}, true },
    {{ 0,  3,  0, -1}, true }, {{ 0, -3,  0,  2}, true }, {{ 1,  1,  1, -1}, true }, {{ 1,  2, -1,  0}, true },
    {{ 4,  1, -1,  0}, true }, {{-5,  0,  0,  2}, true }, {{-4,  0,  1,  1}, true }, {{ 0,  3,  2, -2}, true },
    {{ 1,  1,  3, -2}, true }, {{-5,  0,  3,  0}, true }, {{-2,  0, -1,  2}, true }, {{ 0,  0, -3,  3}, true },
    {{ 0, -3,  3,  0}, true }, {{-3,  3,  0,  0}, true }, {{-2,  2,  0,  0}, true }, {{ 0,  0, -2,  2}, true },
    {{ 0, -2,  2,  0}, true }, {{ 0,  0,  2, -1}, true },
}};

struct DeliveryCard {
    int id;
    std::array<int, 4> delta;
    int basePrice;
};

struct TomeCard {
    int id;
    std::array<int, 4> delta;
    bool repeatable;
    int stock = 0; // Accumulated tier-0 tax gems
};

struct PlayerSpell {
    int id;
    std::array<int, 4> delta;
    bool repeatable;
    bool active = true;
};

struct WitchPlayer {
    std::array<int, 4> inv = {3, 0, 0, 0};
    int score = 0;
    int potionsBrewed = 0;
    std::vector<PlayerSpell> spells;
    std::string lastActionDesc = "READY";

    int totalInv() const { return inv[0] + inv[1] + inv[2] + inv[3]; }
};

// =====================================================================================
// Official CodinGame Fall Challenge 2020 Referee
// =====================================================================================
class Referee {
public:
    int turn = 0;
    bool gameOver = false;
    int winner = -1; // 0, 1, 2 (draw)
    std::string winReason;

    int nextInstanceId = 0;
    std::vector<DeliveryCard> potionDeck;
    std::vector<DeliveryCard> deliveries; // Up to 5
    std::vector<TomeCard> tomeDeck;
    std::vector<TomeCard> tome;           // Up to 6
    int bonusValue[2] = {3, 1};
    int bonusCount[2] = {4, 4};

    WitchPlayer players[2];

    void init(uint64_t seed) {
        std::mt19937_64 rng(seed);
        turn = 0;
        gameOver = false;
        winner = -1;
        winReason.clear();
        nextInstanceId = 0;
        bonusValue[0] = 3; bonusValue[1] = 1;
        bonusCount[0] = 4; bonusCount[1] = 4;

        potionDeck.clear();
        for (const auto& r : ALL_POTION_RECIPES) {
            potionDeck.push_back({nextInstanceId++, r.delta, r.basePrice});
        }
        std::shuffle(potionDeck.begin(), potionDeck.end(), rng);

        tomeDeck.clear();
        for (const auto& s : ALL_TOME_SPELLS) {
            tomeDeck.push_back({nextInstanceId++, s.delta, s.repeatable, 0});
        }
        std::shuffle(tomeDeck.begin(), tomeDeck.end(), rng);

        deliveries.clear();
        for (int i = 0; i < 5 && !potionDeck.empty(); i++) {
            deliveries.push_back(potionDeck.back());
            potionDeck.pop_back();
        }
        tome.clear();
        for (int i = 0; i < 6 && !tomeDeck.empty(); i++) {
            tome.push_back(tomeDeck.back());
            tomeDeck.pop_back();
        }

        for (int p = 0; p < 2; p++) {
            players[p] = WitchPlayer{};
            for (const auto& sp : INITIAL_PLAYER_SPELLS) {
                players[p].spells.push_back({nextInstanceId++, sp.delta, sp.repeatable, true});
            }
        }
    }

    int getDeliveryBonusVal(int idx) const {
        if (idx == 0 && bonusCount[0] > 0) return bonusValue[0];
        if (idx == 1 && bonusCount[1] > 0) return bonusValue[1];
        return 0;
    }

    int getDeliveryBonusRem(int idx) const {
        if (idx == 0) return bonusCount[0];
        if (idx == 1) return bonusCount[1];
        return 0;
    }

    std::string getInputForPlayer(int p) const {
        std::ostringstream ss;
        const WitchPlayer& me  = players[p];
        const WitchPlayer& opp = players[1 - p];

        int actionCount = (int)(deliveries.size() + tome.size() + me.spells.size() + opp.spells.size());
        ss << actionCount << "\n";

        // 1. BREW
        for (size_t i = 0; i < deliveries.size(); i++) {
            const auto& d = deliveries[i];
            int bVal = getDeliveryBonusVal((int)i);
            int bRem = getDeliveryBonusRem((int)i);
            ss << d.id << " BREW "
               << d.delta[0] << " " << d.delta[1] << " " << d.delta[2] << " " << d.delta[3] << " "
               << (d.basePrice + bVal) << " " << bVal << " " << bRem << " 0 0\n";
        }
        // 2. LEARN
        for (size_t i = 0; i < tome.size(); i++) {
            const auto& t = tome[i];
            ss << t.id << " LEARN "
               << t.delta[0] << " " << t.delta[1] << " " << t.delta[2] << " " << t.delta[3] << " "
               << "0 " << i << " " << t.stock << " 0 " << (t.repeatable ? 1 : 0) << "\n";
        }
        // 3. CAST (self)
        for (const auto& sp : me.spells) {
            ss << sp.id << " CAST "
               << sp.delta[0] << " " << sp.delta[1] << " " << sp.delta[2] << " " << sp.delta[3] << " "
               << "0 -1 -1 " << (sp.active ? 1 : 0) << " " << (sp.repeatable ? 1 : 0) << "\n";
        }
        // 4. OPPONENT_CAST
        for (const auto& sp : opp.spells) {
            ss << sp.id << " OPPONENT_CAST "
               << sp.delta[0] << " " << sp.delta[1] << " " << sp.delta[2] << " " << sp.delta[3] << " "
               << "0 -1 -1 " << (sp.active ? 1 : 0) << " " << (sp.repeatable ? 1 : 0) << "\n";
        }
        // Player inventories
        ss << me.inv[0] << " " << me.inv[1] << " " << me.inv[2] << " " << me.inv[3] << " " << me.score << "\n";
        ss << opp.inv[0] << " " << opp.inv[1] << " " << opp.inv[2] << " " << opp.inv[3] << " " << opp.score << "\n";
        return ss.str();
    }

    void stepTurn(const std::string& outP0, const std::string& outP1) {
        if (gameOver) return;
        std::string outs[2] = {outP0, outP1};

        int tomeStockGain[6] = {0};
        std::vector<int> learntIds;
        std::vector<int> brewedIndices;

        for (int p = 0; p < 2; p++) {
            WitchPlayer& pl = players[p];
            std::istringstream iss(outs[p]);
            std::string verb;
            if (!(iss >> verb)) { pl.lastActionDesc = "WAIT"; continue; }

            if (verb == "REST") {
                for (auto& sp : pl.spells) sp.active = true;
                pl.lastActionDesc = "REST";
            } else if (verb == "WAIT") {
                pl.lastActionDesc = "WAIT";
            } else if (verb == "CAST") {
                int id = -1, times = 1;
                if (!(iss >> id)) continue;
                int optTimes = 1;
                if (iss >> optTimes) {
                    // Check if token was numeric times
                    if (optTimes >= 1) times = optTimes;
                }
                for (auto& sp : pl.spells) {
                    if (sp.id == id) {
                        if (!sp.active) break;
                        if (!sp.repeatable && times > 1) break;
                        std::array<int, 4> nxt = pl.inv;
                        bool ok = true;
                        int sum = 0;
                        for (int k = 0; k < 4; k++) {
                            nxt[k] += sp.delta[k] * times;
                            if (nxt[k] < 0) ok = false;
                            sum += nxt[k];
                        }
                        if (ok && sum <= 10) {
                            pl.inv = nxt;
                            sp.active = false;
                            pl.lastActionDesc = "CAST " + std::to_string(id) + (times > 1 ? (" x" + std::to_string(times)) : "");
                        }
                        break;
                    }
                }
            } else if (verb == "LEARN") {
                int id = -1;
                if (!(iss >> id)) continue;
                for (size_t idx = 0; idx < tome.size(); idx++) {
                    if (tome[idx].id == id) {
                        if (pl.inv[0] >= (int)idx) {
                            pl.inv[0] -= (int)idx;
                            for (size_t t = 0; t < idx; t++) tomeStockGain[t]++;
                            int gain = std::min(10 - pl.totalInv(), tome[idx].stock);
                            pl.inv[0] += std::max(0, gain);
                            pl.spells.push_back({nextInstanceId++, tome[idx].delta, tome[idx].repeatable, true});
                            learntIds.push_back(id);
                            pl.lastActionDesc = "LEARN " + std::to_string(id);
                        }
                        break;
                    }
                }
            } else if (verb == "BREW") {
                int id = -1;
                if (!(iss >> id)) continue;
                for (size_t idx = 0; idx < deliveries.size(); idx++) {
                    if (deliveries[idx].id == id) {
                        bool ok = true;
                        for (int k = 0; k < 4; k++) {
                            if (pl.inv[k] + deliveries[idx].delta[k] < 0) ok = false;
                        }
                        if (ok) {
                            for (int k = 0; k < 4; k++) pl.inv[k] += deliveries[idx].delta[k];
                            int gained = deliveries[idx].basePrice + getDeliveryBonusVal((int)idx);
                            pl.score += gained;
                            pl.potionsBrewed++;
                            brewedIndices.push_back((int)idx);
                            pl.lastActionDesc = "BREW +" + std::to_string(gained);
                        }
                        break;
                    }
                }
            }
        }

        // Update Tome: remove learnt spells, refill from tomeDeck, then apply buffered tax gems!
        if (!learntIds.empty()) {
            tome.erase(std::remove_if(tome.begin(), tome.end(), [&](const TomeCard& tc) {
                return std::find(learntIds.begin(), learntIds.end(), tc.id) != learntIds.end();
            }), tome.end());
            while (tome.size() < 6 && !tomeDeck.empty()) {
                tome.push_back(tomeDeck.back());
                tomeDeck.pop_back();
            }
        }
        for (size_t i = 0; i < tome.size() && i < 6; i++) {
            tome[i].stock += tomeStockGain[i];
        }

        // Update Deliveries & Urgency Bonuses (exact simultaneous rules!)
        if (!brewedIndices.empty()) {
            for (int idx : brewedIndices) {
                if (idx == 0 && bonusCount[0] > 0) bonusCount[0]--;
                else if (idx == 1 && bonusCount[1] > 0) bonusCount[1]--;
            }
            if (bonusCount[0] <= 0) {
                bonusCount[0] = bonusCount[1];
                bonusCount[1] = 0;
                bonusValue[0] = (bonusCount[0] > 0) ? 1 : 0;
                bonusValue[1] = 0;
            }

            std::vector<int> uniq = brewedIndices;
            std::sort(uniq.rbegin(), uniq.rend());
            uniq.erase(std::unique(uniq.begin(), uniq.end()), uniq.end());
            for (int idx : uniq) {
                if (idx >= 0 && idx < (int)deliveries.size()) {
                    deliveries.erase(deliveries.begin() + idx);
                }
            }
            while (deliveries.size() < 5 && !potionDeck.empty()) {
                deliveries.push_back(potionDeck.back());
                potionDeck.pop_back();
            }
        }

        turn++;
        bool endTriggered = (turn >= 100)
            || (players[0].potionsBrewed >= 6)
            || (players[1].potionsBrewed >= 6)
            || deliveries.empty();

        if (endTriggered) {
            gameOver = true;
            int finalScore[2];
            for (int p = 0; p < 2; p++) {
                finalScore[p] = players[p].score + players[p].inv[1] + players[p].inv[2] + players[p].inv[3];
                players[p].score = finalScore[p];
            }
            if (finalScore[0] > finalScore[1]) { winner = 0; winReason = "Higher Rupee Total"; }
            else if (finalScore[1] > finalScore[0]) { winner = 1; winReason = "Higher Rupee Total"; }
            else { winner = 2; winReason = "Exact Tie"; }
        }
    }
};

// =====================================================================================
// Gemini Carbon Serious AI for Fall Challenge 2020
//  - Zobrist-Hashed Deduplicated Beam Search (Width 240)
//  - Non-Greedy BREW Exploration (reads 1-2 turn setups past immediate cheap potions!)
//  - Opponent-Aware 6th-Potion Finish & Tome Engine Valuation
// =====================================================================================
class CarbonAI {
public:
    int turnIdx = 0;
    int myBrewsCount = 0;
    int oppBrewsCount = 0;
    int prevMyScore = 0;
    int prevOppScore = 0;

    void reset() {
        turnIdx = 0;
        myBrewsCount = 0;
        oppBrewsCount = 0;
        prevMyScore = 0;
        prevOppScore = 0;
    }

    std::string thinkFromStream(std::istream& in) {
        int actionCount = 0;
        if (!(in >> actionCount)) return "WAIT";

        struct ActRow {
            int id;
            std::string type;
            std::array<int, 4> d;
            int price, tomeIdx, tax, castable, repeatable;
        };
        std::vector<ActRow> brews, learns, mySpells, oppSpells;
        for (int i = 0; i < actionCount; i++) {
            ActRow a;
            in >> a.id >> a.type >> a.d[0] >> a.d[1] >> a.d[2] >> a.d[3]
               >> a.price >> a.tomeIdx >> a.tax >> a.castable >> a.repeatable;
            if (a.type == "BREW") brews.push_back(a);
            else if (a.type == "LEARN") learns.push_back(a);
            else if (a.type == "CAST") mySpells.push_back(a);
            else if (a.type == "OPPONENT_CAST") oppSpells.push_back(a);
        }

        std::array<int, 4> myInv{}, oppInv{};
        int myScore = 0, oppScore = 0;
        in >> myInv[0] >> myInv[1] >> myInv[2] >> myInv[3] >> myScore;
        in >> oppInv[0] >> oppInv[1] >> oppInv[2] >> oppInv[3] >> oppScore;

        if (turnIdx > 0) {
            if (myScore > prevMyScore) myBrewsCount++;
            if (oppScore > prevOppScore) oppBrewsCount++;
        }
        prevMyScore = myScore;
        prevOppScore = oppScore;
        turnIdx++;

        auto tStart = std::chrono::steady_clock::now();
        double budgetMs = (turnIdx == 1) ? 120.0 : 36.0;

        // Estimate opponent's near-term score threat
        int oppEffectiveScore = oppScore + oppInv[1] + oppInv[2] + oppInv[3];
        for (const auto& b : brews) {
            if (oppInv[0] + b.d[0] >= 0 && oppInv[1] + b.d[1] >= 0 &&
                oppInv[2] + b.d[2] >= 0 && oppInv[3] + b.d[3] >= 0) {
                oppEffectiveScore = std::max(oppEffectiveScore, oppScore + b.price);
            }
        }

        struct SimSpell {
            int id;
            std::array<int, 4> d;
            bool active;
            bool repeatable;
        };
        struct Node {
            std::array<int, 4> inv;
            int score;
            int brewedCount;
            uint32_t brewedMask;
            uint32_t learntMask;
            std::vector<SimSpell> spells;
            std::string firstCmd;
            double eval;
        };

        auto spellQuality = [&](const std::array<int, 4>& d, bool rep) -> double {
            double net = d[0] * 1.05 + d[1] * 2.15 + d[2] * 3.25 + d[3] * 4.40;
            return net * (rep ? 1.28 : 1.0);
        };

        auto evalNode = [&](const Node& nd, int depth) -> double {
            double discount = std::pow(0.93, depth);
            double invVal = nd.inv[0] * 0.42 + nd.inv[1] * 1.45 + nd.inv[2] * 2.55 + nd.inv[3] * 3.65;

            // Closeness to highest-value remaining counter potions
            double bestProx = 0.0;
            for (size_t bi = 0; bi < brews.size(); bi++) {
                if (nd.brewedMask & (1u << bi)) continue;
                int deficit = 0;
                for (int k = 0; k < 4; k++) {
                    int need = -brews[bi].d[k] - nd.inv[k];
                    if (need > 0) deficit += need * (k + 1);
                }
                double pScore = (double)brews[bi].price / (1.0 + deficit * 0.55);
                if (pScore > bestProx) bestProx = pScore;
            }

            double engineVal = 0.0;
            int activeCnt = 0;
            for (const auto& sp : nd.spells) {
                engineVal += std::max(0.0, spellQuality(sp.d, sp.repeatable)) * 0.55;
                if (sp.active) activeCnt++;
            }

            double total = (nd.score - myScore) * 3.4 * discount + invVal * 0.65 + bestProx * 0.85 + engineVal + activeCnt * 0.18;

            // Opponent-aware 6th potion finish bonus/penalty!
            if (nd.brewedCount >= 6) {
                int myFinal = nd.score + nd.inv[1] + nd.inv[2] + nd.inv[3];
                if (myFinal > oppEffectiveScore + 4) {
                    total += 15000.0 / (depth + 1.0);
                } else {
                    total -= 8000.0; // Never suicide-finish the 6th potion while trailing!
                }
            }
            return total;
        };

        auto hashState = [](const Node& nd) -> uint64_t {
            uint64_t h = (uint64_t)nd.inv[0] | ((uint64_t)nd.inv[1] << 4)
                       | ((uint64_t)nd.inv[2] << 8) | ((uint64_t)nd.inv[3] << 12);
            h ^= ((uint64_t)nd.brewedMask << 16) ^ ((uint64_t)nd.learntMask << 24);
            uint64_t actMask = 0;
            for (size_t i = 0; i < nd.spells.size() && i < 24; i++) {
                if (nd.spells[i].active) actMask |= (1ull << i);
            }
            return h ^ (actMask * 0x9E3779B97F4A7C15ull) ^ ((uint64_t)nd.score << 42);
        };

        Node root;
        root.inv = myInv;
        root.score = myScore;
        root.brewedCount = myBrewsCount;
        root.brewedMask = 0;
        root.learntMask = 0;
        for (const auto& sp : mySpells) {
            root.spells.push_back({sp.id, sp.d, sp.castable != 0, sp.repeatable != 0});
        }
        root.eval = evalNode(root, 0);

        Node bestNode = root;
        bestNode.eval = -1e18;

        constexpr int BEAM_W = 220;
        std::vector<Node> beam = {root};
        std::unordered_set<uint64_t> visited;
        visited.reserve(8192);

        for (int depth = 0; depth < 14 && !beam.empty(); depth++) {
            double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - tStart).count();
            if (ms >= budgetMs) break;

            std::vector<Node> nextBeam;
            nextBeam.reserve(BEAM_W * 8);

            for (const auto& cur : beam) {
                if (cur.brewedCount >= 6) continue;

                // 1. BREW transitions (Non-greedy: we STILL allow CAST/LEARN below!)
                for (size_t bi = 0; bi < brews.size(); bi++) {
                    if (cur.brewedMask & (1u << bi)) continue;
                    const auto& b = brews[bi];
                    if (cur.inv[0] + b.d[0] >= 0 && cur.inv[1] + b.d[1] >= 0 &&
                        cur.inv[2] + b.d[2] >= 0 && cur.inv[3] + b.d[3] >= 0) {
                        Node nxt = cur;
                        for (int k = 0; k < 4; k++) nxt.inv[k] += b.d[k];
                        nxt.score += b.price;
                        nxt.brewedCount++;
                        nxt.brewedMask |= (1u << bi);
                        if (depth == 0) nxt.firstCmd = "BREW " + std::to_string(b.id);
                        nxt.eval = evalNode(nxt, depth + 1) + (b.tax > 0 ? b.tomeIdx * 1.4 : 0.0);
                        uint64_t h = hashState(nxt);
                        if (visited.insert(h).second) {
                            if (nxt.eval > bestNode.eval) bestNode = nxt;
                            nextBeam.push_back(std::move(nxt));
                        }
                    }
                }

                // 2. LEARN transitions (focused in early/mid game or when spell count < 11)
                if (depth <= 4 && cur.spells.size() < 12) {
                    for (size_t li = 0; li < learns.size(); li++) {
                        if (cur.learntMask & (1u << li)) continue;
                        const auto& l = learns[li];
                        // Effective tome cost shifts down if earlier spells in tome were learnt in this branch
                        int shift = __builtin_popcount(cur.learntMask & ((1u << li) - 1u));
                        int effCost = std::max(0, l.tomeIdx - shift);
                        if (cur.inv[0] >= effCost) {
                            Node nxt = cur;
                            nxt.inv[0] -= effCost;
                            int sumNow = nxt.inv[0] + nxt.inv[1] + nxt.inv[2] + nxt.inv[3];
                            nxt.inv[0] += std::min(10 - sumNow, l.tax);
                            nxt.learntMask |= (1u << li);
                            nxt.spells.push_back({-100 - (int)li, l.d, true, l.repeatable != 0});
                            if (depth == 0) nxt.firstCmd = "LEARN " + std::to_string(l.id);
                            double earlyBoost = (turnIdx <= 6 && cur.spells.size() < 9) ? 4.2 : 0.0;
                            nxt.eval = evalNode(nxt, depth + 1) + earlyBoost;
                            uint64_t h = hashState(nxt);
                            if (visited.insert(h).second) {
                                if (nxt.eval > bestNode.eval) bestNode = nxt;
                                nextBeam.push_back(std::move(nxt));
                            }
                        }
                    }
                }

                // 3. CAST transitions
                bool anyInactive = false;
                for (size_t si = 0; si < cur.spells.size(); si++) {
                    const auto& sp = cur.spells[si];
                    if (!sp.active) { anyInactive = true; continue; }
                    int maxT = sp.repeatable ? 5 : 1;
                    for (int times = 1; times <= maxT; times++) {
                        std::array<int, 4> nInv = cur.inv;
                        int sum = 0;
                        bool ok = true;
                        for (int k = 0; k < 4; k++) {
                            nInv[k] += sp.d[k] * times;
                            if (nInv[k] < 0) { ok = false; break; }
                            sum += nInv[k];
                        }
                        if (!ok || sum > 10) break;
                        Node nxt = cur;
                        nxt.inv = nInv;
                        nxt.spells[si].active = false;
                        if (depth == 0) {
                            if (sp.repeatable) nxt.firstCmd = "CAST " + std::to_string(sp.id) + " " + std::to_string(times);
                            else nxt.firstCmd = "CAST " + std::to_string(sp.id);
                        }
                        nxt.eval = evalNode(nxt, depth + 1);
                        uint64_t h = hashState(nxt);
                        if (visited.insert(h).second) {
                            if (nxt.eval > bestNode.eval) bestNode = nxt;
                            nextBeam.push_back(std::move(nxt));
                        }
                    }
                }

                // 4. REST transition
                if (anyInactive) {
                    Node nxt = cur;
                    for (auto& sp : nxt.spells) sp.active = true;
                    if (depth == 0) nxt.firstCmd = "REST";
                    nxt.eval = evalNode(nxt, depth + 1);
                    uint64_t h = hashState(nxt);
                    if (visited.insert(h).second) {
                        if (nxt.eval > bestNode.eval) bestNode = nxt;
                        nextBeam.push_back(std::move(nxt));
                    }
                }
            }

            if (nextBeam.empty()) break;
            std::sort(nextBeam.begin(), nextBeam.end(), [](const Node& a, const Node& b) {
                return a.eval > b.eval;
            });
            if ((int)nextBeam.size() > BEAM_W) nextBeam.resize(BEAM_W);
            beam = std::move(nextBeam);
        }

        return bestNode.firstCmd.empty() ? "REST" : bestNode.firstCmd;
    }
};

} // namespace fc2020

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    fc2020::CarbonAI ai;
    while (std::cin.good()) {
        std::string cmd = ai.thinkFromStream(std::cin);
        if (!std::cin) break;
        std::cout << cmd << std::endl;
    }
    return 0;
}
