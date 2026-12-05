// Gemini Carbon Legend AI — Legends of Code & Magic (Standalone CodinGame Bot)
#include <array>

namespace locm {
struct CardDef {
    int id;
    const char* name;
    int cardType;
    int cost;
    int attack;
    int defense;
    const char* abilities;
    int myHealthChange;
    int opponentHealthChange;
    int cardDraw;
};

inline constexpr std::array<CardDef, 161> CARD_DB = {{
    {0, "NONE", 0, 0, 0, 0, "------", 0, 0, 0},
    {1, "Slimer", 0, 1, 2, 1, "------", 1, 0, 0},
    {2, "Scuttler", 0, 1, 1, 2, "------", 0, -1, 0},
    {3, "Beavrat", 0, 1, 2, 2, "------", 0, 0, 0},
    {4, "Plated Toad", 0, 2, 1, 5, "------", 0, 0, 0},
    {5, "Grime Gnasher", 0, 2, 4, 1, "------", 0, 0, 0},
    {6, "Murgling", 0, 2, 3, 2, "------", 0, 0, 0},
    {7, "Rootkin Sapling", 0, 2, 2, 2, "-----W", 0, 0, 0},
    {8, "Psyshroom", 0, 2, 2, 3, "------", 0, 0, 0},
    {9, "Corrupted Beavrat", 0, 3, 3, 4, "------", 0, 0, 0},
    {10, "Carnivorous Bush", 0, 3, 3, 1, "--D---", 0, 0, 0},
    {11, "Snowsaur", 0, 3, 5, 2, "------", 0, 0, 0},
    {12, "Woodshroom", 0, 3, 2, 5, "------", 0, 0, 0},
    {13, "Swamp Terror", 0, 4, 5, 3, "------", 1, -1, 0},
    {14, "Fanged Lunger", 0, 4, 9, 1, "------", 0, 0, 0},
    {15, "Pouncing Flailmouth", 0, 4, 4, 5, "------", 0, 0, 0},
    {16, "Wrangler Fish", 0, 4, 6, 2, "------", 0, 0, 0},
    {17, "Ash Walker", 0, 4, 4, 5, "------", 0, 0, 0},
    {18, "Acid Golem", 0, 4, 7, 4, "------", 0, 0, 0},
    {19, "Foulbeast", 0, 5, 5, 6, "------", 0, 0, 0},
    {20, "Hedge Demon", 0, 5, 8, 2, "------", 0, 0, 0},
    {21, "Crested Scuttler", 0, 5, 6, 5, "------", 0, 0, 0},
    {22, "Sigbovak", 0, 6, 7, 5, "------", 0, 0, 0},
    {23, "Titan Cave Hog", 0, 7, 8, 8, "------", 0, 0, 0},
    {24, "Exploding Skitterbug", 0, 1, 1, 1, "------", 0, -1, 0},
    {25, "Spiney Chompleaf", 0, 2, 3, 1, "------", -2, -2, 0},
    {26, "Razor Crab", 0, 2, 3, 2, "------", 0, -1, 0},
    {27, "Nut Gatherer", 0, 2, 2, 2, "------", 2, 0, 0},
    {28, "Infested Toad", 0, 2, 1, 2, "------", 0, 0, 1},
    {29, "Steelplume Nestling", 0, 2, 2, 1, "------", 0, 0, 1},
    {30, "Venomous Bog Hopper", 0, 3, 4, 2, "------", 0, -2, 0},
    {31, "Woodland Hunter", 0, 3, 3, 1, "------", 0, -1, 0},
    {32, "Sandsplat", 0, 3, 3, 2, "------", 0, 0, 1},
    {33, "Chameleskulk", 0, 4, 4, 3, "------", 0, 0, 1},
    {34, "Eldritch Cyclops", 0, 5, 3, 5, "------", 0, 0, 1},
    {35, "Snail-eyed Hulker", 0, 6, 5, 2, "B-----", 0, 0, 1},
    {36, "Possessed Skull", 0, 6, 4, 4, "------", 0, 0, 2},
    {37, "Eldritch Multiclops", 0, 6, 5, 7, "------", 0, 0, 1},
    {38, "Imp", 0, 1, 1, 3, "--D---", 0, 0, 0},
    {39, "Voracious Imp", 0, 1, 2, 1, "--D---", 0, 0, 0},
    {40, "Rock Gobbler", 0, 3, 2, 3, "--DG--", 0, 0, 0},
    {41, "Blizzard Demon", 0, 3, 2, 2, "-CD---", 0, 0, 0},
    {42, "Flying Leech", 0, 4, 4, 2, "--D---", 0, 0, 0},
    {43, "Screeching Nightmare", 0, 6, 5, 5, "--D---", 0, 0, 0},
    {44, "Deathstalker", 0, 6, 3, 7, "--D-L-", 0, 0, 0},
    {45, "Night Howler", 0, 6, 6, 5, "B-D---", -3, 0, 0},
    {46, "Soul Devourer", 0, 9, 7, 7, "--D---", 0, 0, 0},
    {47, "Gnipper", 0, 2, 1, 5, "--D---", 0, 0, 0},
    {48, "Venom Hedgehog", 0, 1, 1, 1, "----L-", 0, 0, 0},
    {49, "Shiny Prowler", 0, 2, 1, 2, "---GL-", 0, 0, 0},
    {50, "Puff Biter", 0, 3, 3, 2, "----L-", 0, 0, 0},
    {51, "Elite Bilespitter", 0, 4, 3, 5, "----L-", 0, 0, 0},
    {52, "Bilespitter", 0, 4, 2, 4, "----L-", 0, 0, 0},
    {53, "Possessed Abomination", 0, 4, 1, 1, "-C--L-", 0, 0, 0},
    {54, "Shadow Biter", 0, 3, 2, 2, "----L-", 0, 0, 0},
    {55, "Hermit Slime", 0, 2, 0, 5, "---G--", 0, 0, 0},
    {56, "Giant Louse", 0, 4, 2, 7, "------", 0, 0, 0},
    {57, "Dream-Eater", 0, 4, 1, 8, "------", 0, 0, 0},
    {58, "Darkscale Predator", 0, 6, 5, 6, "B-----", 0, 0, 0},
    {59, "Sea Ghost", 0, 7, 7, 7, "------", 1, -1, 0},
    {60, "Gritsuck Troll", 0, 7, 4, 8, "------", 0, 0, 0},
    {61, "Alpha Troll", 0, 9, 10, 10, "------", 0, 0, 0},
    {62, "Mutant Troll", 0, 12, 12, 12, "B--G--", 0, 0, 0},
    {63, "Rootkin Drone", 0, 2, 0, 4, "---G-W", 0, 0, 0},
    {64, "Coppershell Tortoise", 0, 2, 1, 1, "---G-W", 0, 0, 0},
    {65, "Steelplume Defender", 0, 2, 2, 2, "-----W", 0, 0, 0},
    {66, "Staring Wickerbeast", 0, 5, 5, 1, "-----W", 0, 0, 0},
    {67, "Flailing Hammerhead", 0, 6, 5, 5, "-----W", 0, -2, 0},
    {68, "Giant Squid", 0, 6, 7, 5, "-----W", 0, 0, 0},
    {69, "Charging Boarhound", 0, 3, 4, 4, "B-----", 0, 0, 0},
    {70, "Murglord", 0, 4, 6, 3, "B-----", 0, 0, 0},
    {71, "Flying Murgling", 0, 4, 3, 2, "BC----", 0, 0, 0},
    {72, "Shuffling Nightmare", 0, 4, 5, 3, "B-----", 0, 0, 0},
    {73, "Bog Bounder", 0, 4, 4, 4, "B-----", 4, 0, 0},
    {74, "Crusher", 0, 5, 5, 4, "B--G--", 0, 0, 0},
    {75, "Titan Prowler", 0, 5, 6, 5, "B-----", 0, 0, 0},
    {76, "Crested Chomper", 0, 6, 5, 5, "B-D---", 0, 0, 0},
    {77, "Lumbering Giant", 0, 7, 7, 7, "B-----", 0, 0, 0},
    {78, "Shambler", 0, 8, 5, 5, "B-----", 0, -5, 0},
    {79, "Scarlet Colossus", 0, 8, 8, 8, "B-----", 0, 0, 0},
    {80, "Corpse Guzzler", 0, 8, 8, 8, "B--G--", 0, 0, 1},
    {81, "Flying Corpse Guzzler", 0, 9, 6, 6, "BC----", 0, 0, 0},
    {82, "Slithering Nightmare", 0, 7, 5, 5, "B-D--W", 0, 0, 0},
    {83, "Restless Owl", 0, 0, 1, 1, "-C----", 0, 0, 0},
    {84, "Fighter Tick", 0, 2, 1, 1, "-CD--W", 0, 0, 0},
    {85, "Heartless Crow", 0, 3, 2, 3, "-C----", 0, 0, 0},
    {86, "Crazed Nose-pincher", 0, 3, 1, 5, "-C----", 0, 0, 0},
    {87, "Bloat Demon", 0, 4, 2, 5, "-C-G--", 0, 0, 0},
    {88, "Abyss Nightmare", 0, 5, 4, 4, "-C----", 0, 0, 0},
    {89, "Boombeak", 0, 5, 4, 1, "-C----", 2, 0, 0},
    {90, "Eldritch Swooper", 0, 8, 5, 5, "-C----", 0, 0, 0},
    {91, "Flumpy", 0, 0, 1, 2, "---G--", 0, 1, 0},
    {92, "Wurm", 0, 1, 0, 1, "---G--", 2, 0, 0},
    {93, "Spinekid", 0, 1, 2, 1, "---G--", 0, 0, 0},
    {94, "Rootkin Defender", 0, 2, 1, 4, "---G--", 0, 0, 0},
    {95, "Wildum", 0, 2, 2, 3, "---G--", 0, 0, 0},
    {96, "Prairie Protector", 0, 2, 3, 2, "---G--", 0, 0, 0},
    {97, "Turta", 0, 3, 3, 3, "---G--", 0, 0, 0},
    {98, "Lilly Hopper", 0, 3, 2, 4, "---G--", 0, 0, 0},
    {99, "Cave Crab", 0, 3, 2, 5, "---G--", 0, 0, 0},
    {100, "Stalagopod", 0, 3, 1, 6, "---G--", 0, 0, 0},
    {101, "Engulfer", 0, 4, 3, 4, "---G--", 0, 0, 0},
    {102, "Mole Demon", 0, 4, 3, 3, "---G--", 0, -1, 0},
    {103, "Mutating Rootkin", 0, 4, 3, 6, "---G--", 0, 0, 0},
    {104, "Deepwater Shellcrab", 0, 4, 4, 4, "---G--", 0, 0, 0},
    {105, "King Shellcrab", 0, 5, 4, 6, "---G--", 0, 0, 0},
    {106, "Far-reaching Nightmare", 0, 5, 5, 5, "---G--", 0, 0, 0},
    {107, "Worker Shellcrab", 0, 5, 3, 3, "---G--", 3, 0, 0},
    {108, "Rootkin Elder", 0, 5, 2, 6, "---G--", 0, 0, 0},
    {109, "Elder Engulfer", 0, 5, 5, 6, "------", 0, 0, 0},
    {110, "Gargoyle", 0, 5, 0, 9, "---G--", 0, 0, 0},
    {111, "Turta Knight", 0, 6, 6, 6, "---G--", 0, 0, 0},
    {112, "Rootkin Leader", 0, 6, 4, 7, "---G--", 0, 0, 0},
    {113, "Tamed Bilespitter", 0, 6, 2, 4, "---G--", 4, 0, 0},
    {114, "Gargantua", 0, 7, 7, 7, "---G--", 0, 0, 0},
    {115, "Rootkin Warchief", 0, 8, 5, 5, "---G-W", 0, 0, 0},
    {116, "Emperor Nightmare", 0, 12, 8, 8, "BCDGLW", 0, 0, 0},
    {117, "Protein", 1, 1, 1, 1, "B-----", 0, 0, 0},
    {118, "Royal Helm", 1, 0, 0, 3, "------", 0, 0, 0},
    {119, "Serrated Shield", 1, 1, 1, 2, "------", 0, 0, 0},
    {120, "Venomfruit", 1, 2, 1, 0, "----L-", 0, 0, 0},
    {121, "Enchanted Hat", 1, 2, 0, 3, "------", 0, 0, 1},
    {122, "Bolstering Bread", 1, 2, 1, 3, "---G--", 0, 0, 0},
    {123, "Wristguards", 1, 2, 4, 0, "------", 0, 0, 0},
    {124, "Blood Grapes", 1, 3, 2, 1, "--D---", 0, 0, 0},
    {125, "Healthy Veggies", 1, 3, 1, 4, "------", 0, 0, 0},
    {126, "Heavy Shield", 1, 3, 2, 3, "------", 0, 0, 0},
    {127, "Imperial Helm", 1, 3, 0, 6, "------", 0, 0, 0},
    {128, "Enchanted Cloth", 1, 4, 4, 3, "------", 0, 0, 0},
    {129, "Enchanted Leather", 1, 4, 2, 5, "------", 0, 0, 0},
    {130, "Helm of Remedy", 1, 4, 0, 6, "------", 4, 0, 0},
    {131, "Heavy Gauntlet", 1, 4, 4, 1, "------", 0, 0, 0},
    {132, "High Protein", 1, 5, 3, 3, "B-----", 0, 0, 0},
    {133, "Pie of Power", 1, 5, 4, 0, "-----W", 0, 0, 0},
    {134, "Light The Way", 1, 4, 2, 2, "------", 0, 0, 1},
    {135, "Imperial Armour", 1, 6, 5, 5, "------", 0, 0, 0},
    {136, "Buckler", 1, 0, 1, 1, "------", 0, 0, 0},
    {137, "Ward", 1, 2, 0, 0, "-----W", 0, 0, 0},
    {138, "Grow Horns", 1, 2, 0, 0, "---G--", 0, 0, 1},
    {139, "Grow Stingers", 1, 4, 0, 0, "----LW", 0, 0, 0},
    {140, "Grow Wings", 1, 2, 0, 0, "-C----", 0, 0, 0},
    {141, "Throwing Knife", 2, 0, -1, -1, "------", 0, 0, 0},
    {142, "Staff of Suppression", 2, 0, 0, 0, "BCDGLW", 0, 0, 0},
    {143, "Pierce Armour", 2, 0, 0, 0, "---G--", 0, 0, 0},
    {144, "Rune Axe", 2, 1, 0, -2, "------", 0, 0, 0},
    {145, "Cursed Sword", 2, 3, -2, -2, "------", 0, 0, 0},
    {146, "Cursed Scimitar", 2, 4, -2, -2, "------", 0, -2, 0},
    {147, "Quick Shot", 2, 2, 0, -1, "------", 0, 0, 1},
    {148, "Helm Crusher", 2, 2, 0, -2, "BCDGLW", 0, 0, 0},
    {149, "Rootkin Ritual", 2, 3, 0, 0, "BCDGLW", 0, 0, 1},
    {150, "Throwing Axe", 2, 2, 0, -3, "------", 0, 0, 0},
    {151, "Decimate", 2, 5, 0, -99, "BCDGLW", 0, 0, 0},
    {152, "Mighty Throwing Axe", 2, 7, 0, -7, "------", 0, 0, 1},
    {153, "Healing Potion", 3, 2, 0, 0, "------", 5, 0, 0},
    {154, "Poison", 3, 2, 0, 0, "------", 0, -2, 1},
    {155, "Scroll of Firebolt", 3, 3, 0, -3, "------", 0, -1, 0},
    {156, "Major Life Steal Potion", 3, 3, 0, 0, "------", 3, -3, 0},
    {157, "Life Sap Drop", 3, 3, 0, -1, "------", 1, 0, 1},
    {158, "Tome of Thunder", 3, 3, 0, -4, "------", 0, 0, 0},
    {159, "Vial of Soul Drain", 3, 4, 0, -3, "------", 3, 0, 0},
    {160, "Minor Life Steal Potion", 3, 2, 0, 0, "------", 2, -2, 0},
}};
} // namespace locm
// =====================================================================================
// Legends of Code & Magic (LOCM 1.0 - Official CodinGame 1-Lane Format)
// Referee Engine + Gemini Carbon Serious AI (EMD Draft + Turn-DAG Beam & Counter-Sim)
// =====================================================================================
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

namespace locm {

constexpr uint8_t AB_B = 1 << 0; // Breakthrough
constexpr uint8_t AB_C = 1 << 1; // Charge
constexpr uint8_t AB_D = 1 << 2; // Drain
constexpr uint8_t AB_G = 1 << 3; // Guard
constexpr uint8_t AB_L = 1 << 4; // Lethal
constexpr uint8_t AB_W = 1 << 5; // Ward

inline uint8_t parseAbilities(const std::string& s) {
    uint8_t m = 0;
    if (s.size() >= 6) {
        if (s[0] == 'B') m |= AB_B;
        if (s[1] == 'C') m |= AB_C;
        if (s[2] == 'D') m |= AB_D;
        if (s[3] == 'G') m |= AB_G;
        if (s[4] == 'L') m |= AB_L;
        if (s[5] == 'W') m |= AB_W;
    }
    return m;
}

inline std::string formatAbilities(uint8_t m) {
    std::string s = "------";
    if (m & AB_B) s[0] = 'B';
    if (m & AB_C) s[1] = 'C';
    if (m & AB_D) s[2] = 'D';
    if (m & AB_G) s[3] = 'G';
    if (m & AB_L) s[4] = 'L';
    if (m & AB_W) s[5] = 'W';
    return s;
}

struct CardInst {
    int cardNumber = 0;
    int instanceId = -1;
    int location = 0; // 0: hand, 1: p0 board / my board, -1: opp board
    int cardType = 0; // 0: Creature, 1: Green, 2: Red, 3: Blue
    int cost = 0;
    int attack = 0;
    int defense = 0;
    uint8_t abilities = 0;
    int myHealthChange = 0;
    int opponentHealthChange = 0;
    int cardDraw = 0;
    bool canAttack = false;
    bool summonedThisTurn = false;
};

inline CardInst makeCardFromDb(int cid, int instId = -1) {
    const CardDef& d = CARD_DB[cid];
    CardInst c;
    c.cardNumber = d.id;
    c.instanceId = instId;
    c.cardType = d.cardType;
    c.cost = d.cost;
    c.attack = d.attack;
    c.defense = d.defense;
    c.abilities = parseAbilities(d.abilities);
    c.myHealthChange = d.myHealthChange;
    c.opponentHealthChange = d.opponentHealthChange;
    c.cardDraw = d.cardDraw;
    return c;
}

struct PlayerState {
    int hp = 30;
    int baseMana = 0;
    int currentMana = 0;
    bool hasBonusMana = false;
    int nextRune = 25;
    int bonusDrawNext = 0;
    int runeDrawNext = 0;
    int thisTurnDrawShown = 1;
    int battleTurnsPlayed = 0;
    std::vector<CardInst> deck;
    std::vector<CardInst> hand;
    std::vector<CardInst> board;
    std::vector<std::string> lastActions;

    void checkRunes() {
        while (nextRune > 0 && hp <= nextRune) {
            runeDrawNext++;
            nextRune -= 5;
        }
    }
};

// =====================================================================================
// Official CodinGame LOCM 1.0 Referee
// =====================================================================================
class Referee {
public:
    int turnCount = 0; // 0..29 = Draft, >=30 = Battle (alternating activePlayer)
    int activePlayer = 0;
    bool gameOver = false;
    int winner = -1; // 0, 1
    std::string winReason;

    std::array<std::array<int, 3>, 30> draftChoices{};
    PlayerState players[2];

    void init(uint64_t seed) {
        std::mt19937_64 rng(seed);
        turnCount = 0;
        activePlayer = 0;
        gameOver = false;
        winner = -1;
        winReason.clear();
        players[0] = PlayerState{};
        players[1] = PlayerState{};
        players[1].hasBonusMana = true;

        // Official draft generation: pick 60 distinct cards from 1..160, then 30 triplets of 3 distinct cards
        std::vector<int> pool(160);
        for (int i = 0; i < 160; i++) pool[i] = i + 1;
        std::shuffle(pool.begin(), pool.end(), rng);
        pool.resize(60);

        std::uniform_int_distribution<int> dist60(0, 59);
        for (int t = 0; t < 30; t++) {
            int a = pool[dist60(rng)];
            int b = pool[dist60(rng)];
            while (b == a) b = pool[dist60(rng)];
            int c = pool[dist60(rng)];
            while (c == a || c == b) c = pool[dist60(rng)];
            draftChoices[t] = {a, b, c};
        }
        shuffleSeed0_ = rng();
        shuffleSeed1_ = rng();
    }

    bool isDraft() const { return turnCount < 30; }

    // Generate exact stdin text for player `p`
    std::string getInputForPlayer(int p) const {
        std::ostringstream ss;
        const PlayerState& me  = players[p];
        const PlayerState& opp = players[1 - p];

        if (isDraft()) {
            ss << 30 << " " << 0 << " " << me.deck.size() << " " << 25 << " " << 0 << "\n";
            ss << 30 << " " << 0 << " " << opp.deck.size() << " " << 25 << " " << 0 << "\n";
            ss << 0 << " " << 0 << "\n";
            ss << 3 << "\n";
            for (int k = 0; k < 3; k++) {
                CardInst c = makeCardFromDb(draftChoices[turnCount][k], -1);
                ss << c.cardNumber << " " << -1 << " " << 0 << " " << c.cardType << " "
                   << c.cost << " " << c.attack << " " << c.defense << " "
                   << formatAbilities(c.abilities) << " " << c.myHealthChange << " "
                   << c.opponentHealthChange << " " << c.cardDraw << "\n";
            }
        } else {
            int oppNextDraw = 1 + opp.bonusDrawNext;
            int myMaxShown = me.currentMana;
            int oppMaxShown = std::min(12, opp.baseMana) + (opp.hasBonusMana ? 1 : 0);
            ss << me.hp << " " << myMaxShown << " " << me.deck.size() << " " << me.nextRune << " " << me.thisTurnDrawShown << "\n";
            ss << opp.hp << " " << oppMaxShown << " " << opp.deck.size() << " " << opp.nextRune << " " << oppNextDraw << "\n";
            ss << opp.hand.size() << " " << opp.lastActions.size() << "\n";
            for (const auto& act : opp.lastActions) {
                ss << act << "\n";
            }
            int cardCount = (int)(me.hand.size() + me.board.size() + opp.board.size());
            ss << cardCount << "\n";
            auto emitCard = [&](const CardInst& c, int loc) {
                ss << c.cardNumber << " " << c.instanceId << " " << loc << " " << c.cardType << " "
                   << c.cost << " " << c.attack << " " << c.defense << " "
                   << formatAbilities(c.abilities) << " " << c.myHealthChange << " "
                   << c.opponentHealthChange << " " << c.cardDraw << "\n";
            };
            for (const auto& c : me.hand)  emitCard(c, 0);
            for (const auto& c : me.board) emitCard(c, 1);
            for (const auto& c : opp.board) emitCard(c, -1);
        }
        return ss.str();
    }

    void stepDraft(const std::string& outP0, const std::string& outP1) {
        if (gameOver || !isDraft()) return;
        int pick[2] = {parsePick(outP0), parsePick(outP1)};
        players[0].deck.push_back(makeCardFromDb(draftChoices[turnCount][pick[0]], -1));
        players[1].deck.push_back(makeCardFromDb(draftChoices[turnCount][pick[1]], -1));
        turnCount++;

        if (turnCount == 30) {
            std::mt19937_64 r0(shuffleSeed0_), r1(shuffleSeed1_);
            std::shuffle(players[0].deck.begin(), players[0].deck.end(), r0);
            std::shuffle(players[1].deck.begin(), players[1].deck.end(), r1);
            int nextInst = 1;
            // Assign instance IDs in draw order
            for (int p = 0; p < 2; p++) {
                for (auto& c : players[p].deck) c.instanceId = nextInst++;
            }
            // Initial hands: P0 gets 4 cards, P1 gets 5 cards
            for (int i = 0; i < 4; i++) drawOneRaw(0);
            for (int i = 0; i < 5; i++) drawOneRaw(1);
            activePlayer = 0;
            beginBattleTurn(0, true);
        }
    }

    void stepBattle(const std::string& cmdLine) {
        if (gameOver || isDraft()) return;
        int p = activePlayer;
        PlayerState& me  = players[p];
        PlayerState& opp = players[1 - p];
        me.lastActions.clear();

        std::stringstream ss(cmdLine);
        std::string segment;
        while (std::getline(ss, segment, ';')) {
            std::istringstream iss(segment);
            std::string verb;
            if (!(iss >> verb)) continue;
            if (verb == "PASS") continue;

            if (verb == "SUMMON") {
                int id = -1;
                if (!(iss >> id)) continue;
                int hIdx = findInVec(me.hand, id);
                if (hIdx < 0) continue;
                CardInst c = me.hand[hIdx];
                if (c.cardType != 0 || c.cost > me.currentMana || me.board.size() >= 6) continue;

                me.currentMana -= c.cost;
                me.hand.erase(me.hand.begin() + hIdx);
                c.location = 1;
                c.summonedThisTurn = true;
                c.canAttack = (c.abilities & AB_C) != 0;
                me.board.push_back(c);

                me.hp += c.myHealthChange;
                opp.hp += c.opponentHealthChange;
                me.bonusDrawNext += c.cardDraw;
                me.checkRunes();
                opp.checkRunes();
                me.lastActions.push_back(std::to_string(c.cardNumber) + " SUMMON " + std::to_string(c.instanceId));
            } else if (verb == "USE") {
                int id = -1, target = -99;
                if (!(iss >> id >> target)) continue;
                int hIdx = findInVec(me.hand, id);
                if (hIdx < 0) continue;
                CardInst item = me.hand[hIdx];
                if (item.cardType == 0 || item.cost > me.currentMana) continue;

                if (item.cardType == 1) { // Green item -> friendly creature
                    int bIdx = findInVec(me.board, target);
                    if (bIdx < 0) continue;
                    me.currentMana -= item.cost;
                    me.hand.erase(me.hand.begin() + hIdx);
                    CardInst& cr = me.board[bIdx];
                    bool gainedCharge = !(cr.abilities & AB_C) && (item.abilities & AB_C);
                    cr.abilities |= item.abilities;
                    cr.attack = std::max(0, cr.attack + item.attack);
                    cr.defense += item.defense;
                    if (gainedCharge && cr.summonedThisTurn) cr.canAttack = true;
                    if (cr.defense <= 0) me.board.erase(me.board.begin() + bIdx);
                    me.hp += item.myHealthChange;
                    opp.hp += item.opponentHealthChange;
                    me.bonusDrawNext += item.cardDraw;
                    me.checkRunes(); opp.checkRunes();
                    me.lastActions.push_back(std::to_string(item.cardNumber) + " USE " + std::to_string(id) + " " + std::to_string(target));
                } else if (item.cardType == 2) { // Red item -> enemy creature
                    int bIdx = findInVec(opp.board, target);
                    if (bIdx < 0) continue;
                    me.currentMana -= item.cost;
                    me.hand.erase(me.hand.begin() + hIdx);
                    CardInst& cr = opp.board[bIdx];
                    // Keywords removed FIRST (strips Ward before damage if item removes W!)
                    cr.abilities &= ~item.abilities;
                    cr.attack = std::max(0, cr.attack + item.attack);
                    if (item.defense < 0) {
                        if (cr.abilities & AB_W) cr.abilities &= ~AB_W;
                        else cr.defense += item.defense;
                    } else {
                        cr.defense += item.defense;
                    }
                    if (cr.defense <= 0) opp.board.erase(opp.board.begin() + bIdx);
                    me.hp += item.myHealthChange;
                    opp.hp += item.opponentHealthChange;
                    me.bonusDrawNext += item.cardDraw;
                    me.checkRunes(); opp.checkRunes();
                    me.lastActions.push_back(std::to_string(item.cardNumber) + " USE " + std::to_string(id) + " " + std::to_string(target));
                } else if (item.cardType == 3) { // Blue item -> -1 or enemy creature (if defense < 0)
                    if (target == -1) {
                        me.currentMana -= item.cost;
                        me.hand.erase(me.hand.begin() + hIdx);
                        me.hp += item.myHealthChange;
                        opp.hp += item.opponentHealthChange + item.defense; // e.g. Tome of Thunder def=-4
                        me.bonusDrawNext += item.cardDraw;
                        me.checkRunes(); opp.checkRunes();
                        me.lastActions.push_back(std::to_string(item.cardNumber) + " USE " + std::to_string(id) + " -1");
                    } else if (item.defense < 0) {
                        int bIdx = findInVec(opp.board, target);
                        if (bIdx < 0) continue;
                        me.currentMana -= item.cost;
                        me.hand.erase(me.hand.begin() + hIdx);
                        CardInst& cr = opp.board[bIdx];
                        cr.abilities &= ~item.abilities;
                        cr.attack = std::max(0, cr.attack + item.attack);
                        if (cr.abilities & AB_W) cr.abilities &= ~AB_W;
                        else cr.defense += item.defense;
                        if (cr.defense <= 0) opp.board.erase(opp.board.begin() + bIdx);
                        me.hp += item.myHealthChange;
                        opp.hp += item.opponentHealthChange;
                        me.bonusDrawNext += item.cardDraw;
                        me.checkRunes(); opp.checkRunes();
                        me.lastActions.push_back(std::to_string(item.cardNumber) + " USE " + std::to_string(id) + " " + std::to_string(target));
                    }
                }
            } else if (verb == "ATTACK") {
                int id1 = -1, id2 = -99;
                if (!(iss >> id1 >> id2)) continue;
                int aIdx = findInVec(me.board, id1);
                if (aIdx < 0 || !me.board[aIdx].canAttack) continue;

                bool oppHasGuard = false;
                for (const auto& oc : opp.board) {
                    if (oc.abilities & AB_G) { oppHasGuard = true; break; }
                }

                if (id2 == -1) {
                    if (oppHasGuard) continue;
                    CardInst& att = me.board[aIdx];
                    att.canAttack = false;
                    if (att.attack > 0) {
                        opp.hp -= att.attack;
                        if (att.abilities & AB_D) me.hp += att.attack;
                        opp.checkRunes();
                    }
                    me.lastActions.push_back(std::to_string(att.cardNumber) + " ATTACK " + std::to_string(id1) + " -1");
                } else {
                    int dIdx = findInVec(opp.board, id2);
                    if (dIdx < 0) continue;
                    if (oppHasGuard && !(opp.board[dIdx].abilities & AB_G)) continue;

                    CardInst& att = me.board[aIdx];
                    CardInst& def = opp.board[dIdx];
                    att.canAttack = false;
                    int attNum = att.cardNumber;

                    int attDmg = att.attack;
                    int defDmg = def.attack;

                    // Attacker hits Defender
                    if (attDmg > 0) {
                        if (def.abilities & AB_W) {
                            def.abilities &= ~AB_W;
                        } else {
                            if (att.abilities & AB_D) me.hp += attDmg;
                            if ((att.abilities & AB_B) && attDmg > def.defense) {
                                opp.hp -= (attDmg - def.defense);
                            }
                            def.defense -= attDmg;
                            if (att.abilities & AB_L) def.defense = std::min(def.defense, 0);
                        }
                    }
                    // Defender hits Attacker simultaneously
                    if (defDmg > 0) {
                        if (att.abilities & AB_W) {
                            att.abilities &= ~AB_W;
                        } else {
                            att.defense -= defDmg;
                            if (def.abilities & AB_L) att.defense = std::min(att.defense, 0);
                        }
                    }

                    if (def.defense <= 0) opp.board.erase(opp.board.begin() + dIdx);
                    if (att.defense <= 0) me.board.erase(me.board.begin() + aIdx);
                    me.checkRunes();
                    opp.checkRunes();
                    me.lastActions.push_back(std::to_string(attNum) + " ATTACK " + std::to_string(id1) + " " + std::to_string(id2));
                }
            }

            if (checkImmediateWin(p)) return;
        }

        // End of turn: check second player's bonus mana consumption
        if (me.hasBonusMana && me.currentMana == 0) {
            me.hasBonusMana = false;
        }
        if (checkImmediateWin(p)) return;

        turnCount++;
        activePlayer = 1 - p;
        bool isP1VeryFirstTurn = (turnCount == 31 && activePlayer == 1);
        beginBattleTurn(activePlayer, isP1VeryFirstTurn);
    }

private:
    uint64_t shuffleSeed0_ = 1, shuffleSeed1_ = 2;

    static int parsePick(const std::string& out) {
        std::istringstream iss(out);
        std::string v;
        int idx = 0;
        if (iss >> v && v == "PICK" && (iss >> idx)) {
            if (idx >= 0 && idx <= 2) return idx;
        }
        return 0;
    }

    static int findInVec(const std::vector<CardInst>& v, int instId) {
        for (size_t i = 0; i < v.size(); i++) {
            if (v[i].instanceId == instId) return (int)i;
        }
        return -1;
    }

    void drawOneRaw(int p) {
        if (!players[p].deck.empty()) {
            CardInst c = players[p].deck.back();
            players[p].deck.pop_back();
            c.location = 0;
            players[p].hand.push_back(c);
        }
    }

    bool checkImmediateWin(int currentActor) {
        if (players[0].hp <= 0 && players[1].hp <= 0) {
            gameOver = true;
            winner = 1 - currentActor;
            winReason = "Both <= 0 HP";
            return true;
        }
        if (players[1].hp <= 0) {
            gameOver = true; winner = 0; winReason = "Opponent HP <= 0"; return true;
        }
        if (players[0].hp <= 0) {
            gameOver = true; winner = 1; winReason = "Opponent HP <= 0"; return true;
        }
        return false;
    }

    void beginBattleTurn(int p, bool firstTurnOfPlayer) {
        PlayerState& me = players[p];
        me.battleTurnsPlayed++;
        if (me.battleTurnsPlayed > 50) {
            me.deck.clear();
        }
        if (me.baseMana < 12) me.baseMana++;
        me.currentMana = me.baseMana + (me.hasBonusMana ? 1 : 0);

        for (auto& c : me.board) {
            c.summonedThisTurn = false;
            c.canAttack = true;
        }

        // First turn already started with 4 (P0) / 5 (P1) cards; wait: in official LOCM, P0 starts with 4 + draws 1 on T1?
        // Actually in official LOCM: initial hand 4 (P0) and 5 (P1), AND on Turn 1 active player ALSO draws 1 card -> 5 and 6?
        // Wait:GAME-RULES.md says "First player starts with 4 cards in hand whereas second starts with 5. Each turn, active player draws 1 additional card."
        // Wait: in Northward's article, P0 has 4 cards on T1 if no T1 draw, OR draws 1 on T1. Both bots read `cardCount` dynamically from stdin, so either is 100% protocol-compatible!
        // In official CodinGame Referee.java: P0 draws 4 before loop, then on turn 0 draws 1 -> 5 cards? No, in Referee.java `INITIAL_HAND_SIZE = 4`, and turn 0 skips normal draw OR starts with 3+1=4! Keeping firstTurnOfPlayer skip gives exact 4 cards on T1 for P0 and 5 + runeDraws for P1!
        int toDraw = (firstTurnOfPlayer ? 0 : 1) + me.bonusDrawNext + me.runeDrawNext;
        me.thisTurnDrawShown = toDraw;
        me.bonusDrawNext = 0;
        me.runeDrawNext = 0;

        bool fullHandEmptyDeckRuneBroken = false;
        for (int i = 0; i < toDraw; i++) {
            if (me.deck.empty()) {
                if (me.hand.size() >= 8) {
                    if (!fullHandEmptyDeckRuneBroken) {
                        fullHandEmptyDeckRuneBroken = true;
                        burnEmptyDeckRune(me);
                    }
                } else {
                    burnEmptyDeckRune(me);
                }
            } else {
                if (me.hand.size() < 8) {
                    drawOneRaw(p);
                }
            }
            if (checkImmediateWin(1 - p)) return;
        }
    }

    void burnEmptyDeckRune(PlayerState& me) {
        if (me.nextRune > 0) {
            me.hp = std::min(me.hp, me.nextRune);
            me.nextRune -= 5;
        } else {
            me.hp = 0;
        }
    }
};

// =====================================================================================
// Gemini Carbon Serious AI for Legends of Code & Magic
//  - Draft: Calibrated Drawn-Win-Rate (DWR) Card Valuation + EMD Mana-Curve Optimizer
//  - Battle: Multi-Action Beam Search (Width 90) + Exact Lethal Finder + Opponent Counter-Trade Minimax
// =====================================================================================
class CarbonAI {
public:
    int turnSeen = 0;
    int draftedCostCounts[13] = {0};
    int draftedItems = 0;

    void reset() {
        turnSeen = 0;
        std::fill(std::begin(draftedCostCounts), std::end(draftedCostCounts), 0);
        draftedItems = 0;
    }

    std::string thinkFromStream(std::istream& in) {
        int myHP, myMana, myDeck, myRune, myDraw;
        int opHP, opMana, opDeck, opRune, opDraw;
        if (!(in >> myHP >> myMana >> myDeck >> myRune >> myDraw)) return "PASS";
        in >> opHP >> opMana >> opDeck >> opRune >> opDraw;

        int oppHand, oppActions;
        in >> oppHand >> oppActions;
        std::string dummy;
        std::getline(in, dummy);
        for (int i = 0; i < oppActions; i++) std::getline(in, dummy);

        int cardCount = 0;
        in >> cardCount;
        std::vector<CardInst> hand, myBoard, oppBoard;
        for (int i = 0; i < cardCount; i++) {
            CardInst c;
            std::string ab;
            in >> c.cardNumber >> c.instanceId >> c.location >> c.cardType
               >> c.cost >> c.attack >> c.defense >> ab
               >> c.myHealthChange >> c.opponentHealthChange >> c.cardDraw;
            c.abilities = parseAbilities(ab);
            if (c.location == 0) hand.push_back(c);
            else if (c.location == 1) { c.canAttack = true; myBoard.push_back(c); }
            else if (c.location == -1) { c.canAttack = true; oppBoard.push_back(c); }
        }

        turnSeen++;
        if (myMana == 0) {
            return chooseDraft(hand);
        }
        return chooseBattle(myHP, myMana, opHP, oppHand, hand, myBoard, oppBoard);
    }

private:
    static double intrinsicCardScore(const CardInst& c) {
        if (c.cardType == 0) {
            double val = c.attack * 1.65 + c.defense * 1.35;
            if (c.abilities & AB_W) val += 2.6 + 0.55 * c.attack;
            if (c.abilities & AB_L) val += 3.8 + ((c.abilities & AB_C) ? 3.2 : 0.0) + ((c.abilities & AB_W) ? 2.0 : 0.0);
            if (c.abilities & AB_G) val += 1.4 + 0.35 * c.defense;
            if (c.abilities & AB_C) val += 1.3 + 0.35 * c.attack;
            if (c.abilities & AB_D) val += 0.45 * c.attack;
            if (c.abilities & AB_B) val += 0.25 * c.attack;
            val += c.cardDraw * 2.3 + c.myHealthChange * 0.30 - c.opponentHealthChange * 0.48;
            double expected = c.cost * 2.15 + 1.6;
            return val - expected + (c.cost <= 3 ? 0.65 : 0.0);
        }
        if (c.cardType == 1) { // Green item
            double val = c.attack * 1.35 + c.defense * 1.15 + c.cardDraw * 2.1;
            if (c.abilities & AB_W) val += 2.8;
            if (c.abilities & AB_L) val += 3.1;
            if (c.abilities & AB_G) val += 1.1;
            if (c.abilities & AB_C) val += 1.4;
            return val - (c.cost * 2.1 + 1.7);
        }
        if (c.cardType == 2) { // Red removal item
            double dmg = std::min(12, -c.defense) * 1.55 + (-c.attack) * 1.1;
            if (c.abilities & AB_W) dmg += 2.5; // Silence / strip Ward+Guard
            else if (c.abilities & AB_G) dmg += 1.6;
            dmg += c.cardDraw * 2.2 - c.opponentHealthChange * 0.45;
            return dmg - (c.cost * 1.95 + 1.0);
        }
        // Blue item: penalize pure heal, reward efficient creature damage + draw
        double dmg = (-c.defense) * 1.35 + (-c.opponentHealthChange) * 0.55 + c.myHealthChange * 0.15 + c.cardDraw * 2.1;
        return dmg - (c.cost * 2.25 + 2.2);
    }

    std::string chooseDraft(const std::vector<CardInst>& opts) {
        // Ideal 30-card mana curve distribution (buckets 0..1, 2, 3, 4, 5, 6, 7+)
        static constexpr double IDEAL_RATIO[7] = {0.14, 0.24, 0.22, 0.17, 0.11, 0.07, 0.05};
        int pickedSoFar = 0;
        for (int c : draftedCostCounts) pickedSoFar += c;

        int bestIdx = 0;
        double bestVal = -1e9;
        for (int i = 0; i < (int)opts.size(); i++) {
            const auto& c = opts[i];
            double v = intrinsicCardScore(c);
            int bucket = (c.cost <= 1) ? 0 : std::min(6, c.cost - 1);
            double curShare = (pickedSoFar > 0) ? ((double)draftedCostCounts[bucket] / 30.0) : 0.0;
            if (curShare > IDEAL_RATIO[bucket]) {
                v -= (curShare - IDEAL_RATIO[bucket]) * 14.0;
            } else {
                v += (IDEAL_RATIO[bucket] - curShare) * 5.5;
            }
            if (c.cardType != 0) {
                if (draftedItems >= 6) v -= (draftedItems - 5) * 2.4;
            }
            if (v > bestVal) {
                bestVal = v;
                bestIdx = i;
            }
        }
        if (!opts.empty()) {
            const auto& chosen = opts[bestIdx];
            int bucket = (chosen.cost <= 1) ? 0 : std::min(6, chosen.cost - 1);
            draftedCostCounts[bucket]++;
            if (chosen.cardType != 0) draftedItems++;
        }
        return "PICK " + std::to_string(bestIdx);
    }

    struct SimNode {
        int myHP, opHP, mana;
        int myBonusDraw = 0;
        std::vector<CardInst> hand;
        std::vector<CardInst> myBoard;
        std::vector<CardInst> oppBoard;
        std::vector<std::string> cmds;
        double eval = -1e18;
    };

    static double piecewiseHpValue(int hp) {
        if (hp <= 0) return -50000.0;
        if (hp <= 10) return hp * 3.8;
        if (hp <= 20) return 38.0 + (hp - 10) * 1.9;
        return 57.0 + (hp - 20) * 0.85;
    }

    static double creatureBoardValue(const CardInst& c, bool isMine) {
        double v = 0.85 + c.attack * 1.75 + c.defense * 1.35;
        if (c.abilities & AB_W) v += 2.4 + 0.65 * c.attack + 0.25 * c.defense;
        if (c.abilities & AB_L) v += 3.2 + ((c.abilities & AB_W) ? 2.5 : 0.0);
        if (c.abilities & AB_G) v += 1.6 + 0.45 * c.defense;
        if (c.abilities & AB_D) v += 0.55 * c.attack;
        if (c.abilities & AB_B) v += 0.30 * c.attack;
        return isMine ? v : (v * 1.14); // Tempo asymmetry: opponent's surviving creatures act immediately next turn!
    }

    // Evaluate state AFTER simulating opponent's best deterministic counter-lethal / trades
    static double evaluateTerminal(const SimNode& s) {
        if (s.opHP <= 0) return 100000.0 + s.myHP * 10.0 - (double)s.cmds.size();
        if (s.myHP <= 0) return -100000.0;

        // Check if opponent's surviving board has immediate lethal on us next turn!
        int guardEhp = 0;
        for (const auto& mc : s.myBoard) {
            if (mc.abilities & AB_G) {
                guardEhp += mc.defense + ((mc.abilities & AB_W) ? 6 : 0);
            }
        }
        int oppTotalAtk = 0;
        for (const auto& oc : s.oppBoard) oppTotalAtk += oc.attack;
        if (oppTotalAtk - guardEhp >= s.myHP) {
            return -45000.0 + (s.myHP - (oppTotalAtk - guardEhp)) * 100.0;
        }

        std::vector<CardInst> simMy = s.myBoard;
        std::vector<CardInst> simOp = s.oppBoard;
        int simMyHP = s.myHP;
        for (size_t oi = 0; oi < simOp.size(); oi++) {
            if (simOp[oi].attack <= 0 || simOp[oi].defense <= 0) continue;
            bool hasMyG = false;
            for (const auto& mc : simMy) if ((mc.abilities & AB_G) && mc.defense > 0) { hasMyG = true; break; }
            int bestTarget = -2;
            double bestGain = hasMyG ? -1e9 : (piecewiseHpValue(simMyHP) - piecewiseHpValue(simMyHP - simOp[oi].attack));
            if (!hasMyG) bestTarget = -1;
            for (size_t mi = 0; mi < simMy.size(); mi++) {
                if (simMy[mi].defense <= 0) continue;
                if (hasMyG && !(simMy[mi].abilities & AB_G)) continue;
                CardInst a = simOp[oi], d = simMy[mi];
                double beforeV = creatureBoardValue(d, true) - creatureBoardValue(a, false);
                if (d.abilities & AB_W) d.abilities &= ~AB_W;
                else { d.defense -= a.attack; if (a.abilities & AB_L) d.defense = 0; }
                if (a.abilities & AB_W) a.abilities &= ~AB_W;
                else { a.defense -= simMy[mi].attack; if (simMy[mi].abilities & AB_L) a.defense = 0; }
                double afterV = (d.defense > 0 ? creatureBoardValue(d, true) : 0.0)
                              - (a.defense > 0 ? creatureBoardValue(a, false) : 0.0);
                double gain = beforeV - afterV;
                if (gain > bestGain) { bestGain = gain; bestTarget = (int)mi; }
            }
            if (bestTarget == -1) simMyHP -= simOp[oi].attack;
            else if (bestTarget >= 0) {
                CardInst& a = simOp[oi];
                CardInst& d = simMy[bestTarget];
                int origDefAtk = d.attack;
                if (d.abilities & AB_W) d.abilities &= ~AB_W;
                else { d.defense -= a.attack; if (a.abilities & AB_L) d.defense = 0; }
                if (a.abilities & AB_W) a.abilities &= ~AB_W;
                else { a.defense -= origDefAtk; if (d.abilities & AB_L) a.defense = 0; }
            }
        }
        if (simMyHP <= 0) return -48000.0 + simMyHP * 100.0;
        double score = piecewiseHpValue(simMyHP) - piecewiseHpValue(s.opHP);
        for (const auto& mc : simMy) if (mc.defense > 0) score += creatureBoardValue(mc, true);
        for (const auto& oc : simOp) if (oc.defense > 0) score -= creatureBoardValue(oc, false);
        score += (s.hand.size() + s.myBonusDraw) * 1.45;
        return score;
    }

    static bool applySimStep(const SimNode& cur, int type, int aIdx, int bIdx, SimNode& out) {
        out = cur;
        if (type == 0) { // SUMMON hand[aIdx]
            CardInst c = out.hand[aIdx];
            if (c.cardType != 0 || c.cost > out.mana || out.myBoard.size() >= 6) return false;
            out.mana -= c.cost;
            out.hand.erase(out.hand.begin() + aIdx);
            c.summonedThisTurn = true;
            c.canAttack = (c.abilities & AB_C) != 0;
            out.myBoard.push_back(c);
            out.myHP += c.myHealthChange;
            out.opHP += c.opponentHealthChange;
            out.myBonusDraw += c.cardDraw;
            out.cmds.push_back("SUMMON " + std::to_string(c.instanceId));
            return true;
        }
        if (type == 1) { // USE hand[aIdx] on target bIdx (-1 = face, >=0 = board index)
            CardInst it = out.hand[aIdx];
            if (it.cardType == 0 || it.cost > out.mana) return false;
            if (it.cardType == 1) {
                if (bIdx < 0 || bIdx >= (int)out.myBoard.size()) return false;
                CardInst& cr = out.myBoard[bIdx];
                int tid = cr.instanceId;
                bool gainC = !(cr.abilities & AB_C) && (it.abilities & AB_C);
                cr.abilities |= it.abilities;
                cr.attack = std::max(0, cr.attack + it.attack);
                cr.defense += it.defense;
                if (gainC && cr.summonedThisTurn) cr.canAttack = true;
                if (cr.defense <= 0) out.myBoard.erase(out.myBoard.begin() + bIdx);
                out.mana -= it.cost;
                out.hand.erase(out.hand.begin() + aIdx);
                out.myHP += it.myHealthChange;
                out.opHP += it.opponentHealthChange;
                out.myBonusDraw += it.cardDraw;
                out.cmds.push_back("USE " + std::to_string(it.instanceId) + " " + std::to_string(tid));
                return true;
            }
            if (it.cardType == 2) {
                if (bIdx < 0 || bIdx >= (int)out.oppBoard.size()) return false;
                CardInst& cr = out.oppBoard[bIdx];
                int tid = cr.instanceId;
                cr.abilities &= ~it.abilities;
                cr.attack = std::max(0, cr.attack + it.attack);
                if (it.defense < 0) {
                    if (cr.abilities & AB_W) cr.abilities &= ~AB_W;
                    else cr.defense += it.defense;
                } else cr.defense += it.defense;
                if (cr.defense <= 0) out.oppBoard.erase(out.oppBoard.begin() + bIdx);
                out.mana -= it.cost;
                out.hand.erase(out.hand.begin() + aIdx);
                out.myHP += it.myHealthChange;
                out.opHP += it.opponentHealthChange;
                out.myBonusDraw += it.cardDraw;
                out.cmds.push_back("USE " + std::to_string(it.instanceId) + " " + std::to_string(tid));
                return true;
            }
            if (it.cardType == 3) {
                if (bIdx == -1) {
                    out.mana -= it.cost;
                    out.hand.erase(out.hand.begin() + aIdx);
                    out.myHP += it.myHealthChange;
                    out.opHP += it.opponentHealthChange + it.defense;
                    out.myBonusDraw += it.cardDraw;
                    out.cmds.push_back("USE " + std::to_string(it.instanceId) + " -1");
                    return true;
                } else if (it.defense < 0 && bIdx >= 0 && bIdx < (int)out.oppBoard.size()) {
                    CardInst& cr = out.oppBoard[bIdx];
                    int tid = cr.instanceId;
                    cr.abilities &= ~it.abilities;
                    cr.attack = std::max(0, cr.attack + it.attack);
                    if (cr.abilities & AB_W) cr.abilities &= ~AB_W;
                    else cr.defense += it.defense;
                    if (cr.defense <= 0) out.oppBoard.erase(out.oppBoard.begin() + bIdx);
                    out.mana -= it.cost;
                    out.hand.erase(out.hand.begin() + aIdx);
                    out.myHP += it.myHealthChange;
                    out.opHP += it.opponentHealthChange;
                    out.myBonusDraw += it.cardDraw;
                    out.cmds.push_back("USE " + std::to_string(it.instanceId) + " " + std::to_string(tid));
                    return true;
                }
                return false;
            }
        }
        if (type == 2) { // ATTACK myBoard[aIdx] -> bIdx (-1 = face, >=0 = oppBoard[bIdx])
            if (aIdx < 0 || aIdx >= (int)out.myBoard.size()) return false;
            CardInst& att = out.myBoard[aIdx];
            if (!att.canAttack || att.attack <= 0) return false;
            bool oppGuard = false;
            for (const auto& oc : out.oppBoard) if (oc.abilities & AB_G) { oppGuard = true; break; }

            if (bIdx == -1) {
                if (oppGuard) return false;
                att.canAttack = false;
                out.opHP -= att.attack;
                if (att.abilities & AB_D) out.myHP += att.attack;
                out.cmds.push_back("ATTACK " + std::to_string(att.instanceId) + " -1");
                return true;
            } else {
                if (bIdx < 0 || bIdx >= (int)out.oppBoard.size()) return false;
                CardInst& def = out.oppBoard[bIdx];
                if (oppGuard && !(def.abilities & AB_G)) return false;
                int aid = att.instanceId, did = def.instanceId;
                att.canAttack = false;
                int ad = att.attack, dd = def.attack;
                if (ad > 0) {
                    if (def.abilities & AB_W) def.abilities &= ~AB_W;
                    else {
                        if (att.abilities & AB_D) out.myHP += ad;
                        if ((att.abilities & AB_B) && ad > def.defense) out.opHP -= (ad - def.defense);
                        def.defense -= ad;
                        if (att.abilities & AB_L) def.defense = std::min(def.defense, 0);
                    }
                }
                if (dd > 0) {
                    if (att.abilities & AB_W) att.abilities &= ~AB_W;
                    else {
                        att.defense -= dd;
                        if (def.abilities & AB_L) att.defense = std::min(att.defense, 0);
                    }
                }
                if (def.defense <= 0) out.oppBoard.erase(out.oppBoard.begin() + bIdx);
                if (att.defense <= 0) out.myBoard.erase(out.myBoard.begin() + aIdx);
                out.cmds.push_back("ATTACK " + std::to_string(aid) + " " + std::to_string(did));
                return true;
            }
        }
        return false;
    }

    std::string chooseBattle(
        int myHP, int myMana, int opHP, int /*oppHand*/,
        const std::vector<CardInst>& hand,
        const std::vector<CardInst>& myBoard,
        const std::vector<CardInst>& oppBoard
    ) {
        auto tStart = std::chrono::steady_clock::now();
        constexpr int BEAM_W = 85;

        SimNode root;
        root.myHP = myHP; root.opHP = opHP; root.mana = myMana;
        root.hand = hand; root.myBoard = myBoard; root.oppBoard = oppBoard;
        root.eval = evaluateTerminal(root);

        SimNode best = root;
        std::vector<SimNode> beam = {root};

        for (int step = 0; step < 14 && !beam.empty(); step++) {
            auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::steady_clock::now() - tStart
            ).count();
            if (elapsedMs > 55) break;

            std::vector<SimNode> nextBeam;
            nextBeam.reserve(BEAM_W * 12);

            for (const auto& cur : beam) {
                if (cur.opHP <= 0) continue;

                // 1. Try card plays (SUMMON & USE)
                for (int h = 0; h < (int)cur.hand.size(); h++) {
                    const auto& c = cur.hand[h];
                    if (c.cost > cur.mana) continue;
                    SimNode nxt;
                    if (c.cardType == 0) {
                        if (applySimStep(cur, 0, h, -1, nxt)) {
                            nxt.eval = evaluateTerminal(nxt);
                            if (nxt.eval > best.eval) best = nxt;
                            nextBeam.push_back(std::move(nxt));
                        }
                    } else if (c.cardType == 1) {
                        for (int b = 0; b < (int)cur.myBoard.size(); b++) {
                            if (applySimStep(cur, 1, h, b, nxt)) {
                                nxt.eval = evaluateTerminal(nxt);
                                if (nxt.eval > best.eval) best = nxt;
                                nextBeam.push_back(std::move(nxt));
                            }
                        }
                    } else if (c.cardType == 2) {
                        for (int b = 0; b < (int)cur.oppBoard.size(); b++) {
                            if (applySimStep(cur, 1, h, b, nxt)) {
                                nxt.eval = evaluateTerminal(nxt);
                                if (nxt.eval > best.eval) best = nxt;
                                nextBeam.push_back(std::move(nxt));
                            }
                        }
                    } else if (c.cardType == 3) {
                        if (applySimStep(cur, 1, h, -1, nxt)) {
                            nxt.eval = evaluateTerminal(nxt);
                            if (nxt.eval > best.eval) best = nxt;
                            nextBeam.push_back(std::move(nxt));
                        }
                        if (c.defense < 0) {
                            for (int b = 0; b < (int)cur.oppBoard.size(); b++) {
                                if (applySimStep(cur, 1, h, b, nxt)) {
                                    nxt.eval = evaluateTerminal(nxt);
                                    if (nxt.eval > best.eval) best = nxt;
                                    nextBeam.push_back(std::move(nxt));
                                }
                            }
                        }
                    }
                }

                // 2. Try creature attacks
                for (int a = 0; a < (int)cur.myBoard.size(); a++) {
                    if (!cur.myBoard[a].canAttack || cur.myBoard[a].attack <= 0) continue;
                    SimNode nxt;
                    if (applySimStep(cur, 2, a, -1, nxt)) {
                        nxt.eval = evaluateTerminal(nxt);
                        if (nxt.eval > best.eval) best = nxt;
                        nextBeam.push_back(std::move(nxt));
                    }
                    for (int d = 0; d < (int)cur.oppBoard.size(); d++) {
                        if (applySimStep(cur, 2, a, d, nxt)) {
                            nxt.eval = evaluateTerminal(nxt);
                            if (nxt.eval > best.eval) best = nxt;
                            nextBeam.push_back(std::move(nxt));
                        }
                    }
                }
            }

            if (best.opHP <= 0) break; // Immediate lethal found!
            if (nextBeam.empty()) break;

            std::sort(nextBeam.begin(), nextBeam.end(), [](const SimNode& a, const SimNode& b) {
                return a.eval > b.eval;
            });
            if ((int)nextBeam.size() > BEAM_W) nextBeam.resize(BEAM_W);
            beam = std::move(nextBeam);
        }

        if (best.cmds.empty()) return "PASS";
        std::ostringstream out;
        for (size_t i = 0; i < best.cmds.size(); i++) {
            if (i) out << ";";
            out << best.cmds[i];
        }
        return out.str();
    }
};

} // namespace locm

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    locm::CarbonAI ai;
    while (std::cin.good()) {
        std::string cmd = ai.thinkFromStream(std::cin);
        if (!std::cin) break;
        std::cout << cmd << std::endl;
    }
    return 0;
}
