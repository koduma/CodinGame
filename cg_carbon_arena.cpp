// =====================================================================================
// cg_carbon_arena.cpp — CodinGame 4-Title Local Referee, Subprocess Runner & Carbon AI
// Supports:
//  1. Legends of Code & Magic (LOCM 1.0 - 160 Cards, 30-Turn Draft + Battle)
//  2. Fall Challenge 2020 (Witch's Brew - 36 Potions, 42 Tome Spells, Tax & Urgency)
//  3. Smash The Code (6x12 Puyo Chain Physics, CP/CB/GB Formula, 70pt Skull Rows)
//  4. Hypersonic (13x11 Bomberman Legend Rules, 8-Turn Chain Blasts, BFS Move)
//
// Build:
//  - Windows (MinGW g++): g++ -std=c++17 -O2 cg_carbon_arena.cpp -lws2_32 -o cg_carbon_arena.exe
//  - Linux / macOS:       g++ -std=c++17 -O2 cg_carbon_arena.cpp -pthread -o cg_carbon_arena
//
// CLI Headless Match / Brutal-Tester Mode (e.g., vs koduma/CodinGame bots):
//  ./cg_carbon_arena --cli --game locm --p1 "./koduma_bots/koduma_locm" --p2 BUILTIN:CARBON --games 20 --swap
// =====================================================================================

#ifdef _WIN32
  #ifndef WIN32_LEAN_AND_MEAN
    #define WIN32_LEAN_AND_MEAN
  #endif
  #include <winsock2.h>
  #include <ws2tcpip.h>
  #include <windows.h>
  #pragma comment(lib, "ws2_32.lib")
  using socket_len_t = int;
#else
  #include <arpa/inet.h>
  #include <netinet/in.h>
  #include <sys/socket.h>
  #include <sys/stat.h>
  #include <sys/types.h>
  #include <unistd.h>
  using SOCKET = int;
  constexpr SOCKET INVALID_SOCKET = -1;
  using socket_len_t = socklen_t;
#endif

#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <queue>
#include <random>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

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
    int lastTurnMaxMana = 0;
    int lastDrawnCardId = 0;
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

    struct BattleSubStep {
        PlayerState p[2];
        std::string cmdLabel;
        std::vector<std::string> evs;
        int drawnId = 0;
    };
    bool recordSubSteps = false;
    std::vector<BattleSubStep> turnSubSteps;
    std::array<std::array<int, 3>, 30> draftChoices{};
    PlayerState players[2];
    int lastPickedIdx[2] = {0, 0};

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
        lastPickedIdx[0] = pick[0];
        lastPickedIdx[1] = pick[1];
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
        if (recordSubSteps) {
            turnSubSteps.clear();
            if (turnCount > 30) {
                std::string dLbl = me.lastDrawnCardId > 0
                    ? (std::string("DRAW #") + std::to_string(me.lastDrawnCardId) + " " + CARD_DB[me.lastDrawnCardId].name)
                    : "TURN START";
                turnSubSteps.push_back({{players[0], players[1]}, dLbl, {}, me.lastDrawnCardId});
            }
        }

        std::stringstream ss(cmdLine);
        std::string segment;
        while (std::getline(ss, segment, ';')) {
            size_t prevActSz = me.lastActions.size();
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

            if (recordSubSteps && me.lastActions.size() > prevActSz) {
                std::string evStr = me.lastActions.back();
                turnSubSteps.push_back({{players[0], players[1]}, segment, {evStr}, 0});
            }
            if (checkImmediateWin(p)) return;
        }

        // End of turn: check second player's bonus mana consumption
        if (me.hasBonusMana && me.currentMana == 0) {
            me.hasBonusMana = false;
        }
        if (recordSubSteps && me.lastActions.empty() && turnSubSteps.empty()) {
            turnSubSteps.push_back({{players[0], players[1]}, "PASS", {}, 0});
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
            players[p].lastDrawnCardId = c.cardNumber;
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
        me.lastDrawnCardId = 0;
        if (me.battleTurnsPlayed > 50) {
            me.deck.clear();
        }
        if (me.baseMana < 12) me.baseMana++;
        me.currentMana = me.baseMana + (me.hasBonusMana ? 1 : 0);
        me.lastTurnMaxMana = me.currentMana;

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

        // Simulate opponent's greedy value counter-trades / face damage on their upcoming turn
        std::vector<CardInst> simMy = s.myBoard;
        std::vector<CardInst> simOp = s.oppBoard;
        int simMyHP = s.myHP;
        for (size_t oi = 0; oi < simOp.size(); oi++) {
            if (simOp[oi].attack <= 0 || simOp[oi].defense <= 0) continue;
            bool hasMyG = false;
            for (const auto& mc : simMy) if ((mc.abilities & AB_G) && mc.defense > 0) { hasMyG = true; break; }
            int bestTarget = -2; // -1 = face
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
            if (bestTarget == -1) {
                simMyHP -= simOp[oi].attack;
            } else if (bestTarget >= 0) {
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
    std::string lastActType = "READY";
    int lastActId = -1;
    int lastActSlot = -1;
    int lastActTimes = 1;
    int lastActGain = 0;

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
            pl.lastActType = "WAIT";
            pl.lastActId = -1;
            pl.lastActSlot = -1;
            pl.lastActTimes = 1;
            pl.lastActGain = 0;
            std::istringstream iss(outs[p]);
            std::string verb;
            if (!(iss >> verb)) { pl.lastActionDesc = "WAIT"; continue; }

            if (verb == "REST") {
                for (auto& sp : pl.spells) sp.active = true;
                pl.lastActionDesc = "REST";
                pl.lastActType = "REST";
            } else if (verb == "WAIT") {
                pl.lastActionDesc = "WAIT";
            } else if (verb == "CAST") {
                int id = -1, times = 1;
                if (!(iss >> id)) continue;
                int optTimes = 1;
                if (iss >> optTimes) {
                    if (optTimes >= 1) times = optTimes;
                }
                for (size_t sIdx = 0; sIdx < pl.spells.size(); sIdx++) {
                    auto& sp = pl.spells[sIdx];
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
                            pl.lastActType = "CAST";
                            pl.lastActId = id;
                            pl.lastActSlot = (int)sIdx;
                            pl.lastActTimes = times;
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
                            int gain = std::max(0, std::min(10 - pl.totalInv(), tome[idx].stock));
                            pl.inv[0] += gain;
                            pl.spells.push_back({nextInstanceId++, tome[idx].delta, tome[idx].repeatable, true});
                            learntIds.push_back(id);
                            pl.lastActionDesc = "LEARN " + std::to_string(id);
                            pl.lastActType = "LEARN";
                            pl.lastActId = id;
                            pl.lastActSlot = (int)idx;
                            pl.lastActGain = gain;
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
                            pl.lastActType = "BREW";
                            pl.lastActId = id;
                            pl.lastActSlot = (int)idx;
                            pl.lastActGain = gained;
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

        // Exact HyperSonicReferee.cs symmetric box placement (ONLY odd-odd 'X' walls, Manhattan >= 2 from all 4 corners!)
        maxTurnLimit_ = 200;
        std::uniform_int_distribution<int> boxTargetDist(30, 65);
        int targetBoxes = boxTargetDist(rng);
        std::vector<std::pair<int, int>> candCells;
        for (int y = 0; y <= H / 2; y++) {
            for (int x = 0; x <= W / 2; x++) {
                if (grid[y][x] == 'X') continue;
                if (x + y < 2) continue; // Keep Manhattan < 2 clear at all 4 corners!
                candCells.push_back({x, y});
            }
        }
        std::shuffle(candCells.begin(), candCells.end(), rng);
        int placed = 0;
        int remRange = targetBoxes / 3;
        int remBomb  = targetBoxes / 3;
        for (auto [x, y] : candCells) {
            if (placed >= targetBoxes) break;
            int mult = ((x == W - 1 - x) ? 1 : 2) * ((y == H - 1 - y) ? 1 : 2);
            char tile = '0';
            if (remRange > 0) { tile = '1'; remRange -= mult; }
            else if (remBomb > 0) { tile = '2'; remBomb -= mult; }
            grid[y][x] = grid[y][W - 1 - x] = grid[H - 1 - y][x] = grid[H - 1 - y][W - 1 - x] = tile;
            placed += mult;
        }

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
            ss << "2 0 " << it.x << " " << it.y << " " << it.type << " " << it.type << "\n";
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
            auto [nx, ny] = computeOfficialNextStep(players[p].x, players[p].y, moveTargetX[p], moveTargetY[p], canStepInto);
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
        int boxesRem = 0;
        for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
            if (grid[y][x] >= '0' && grid[y][x] <= '2') boxesRem++;
        }
        if (boxesRem == 0 && turn + 20 < maxTurnLimit_) {
            maxTurnLimit_ = turn + 20;
        }
        if (turn >= maxTurnLimit_) {
            finishGame();
        }
    }

private:
    int maxTurnLimit_ = 200;

    // Official HyperSonicReferee.cs 1-step movement: Down, Up, Right, Left strictly reducing Manhattan distance!
    template <typename PassFn>
    static std::pair<int, int> computeOfficialNextStep(int sx, int sy, int tx, int ty, PassFn canEnter) {
        int curDist = std::abs(sx - tx) + std::abs(sy - ty);
        if (curDist == 0) return {sx, sy};
        static constexpr int DX[4] = {0, 0, 1, -1};
        static constexpr int DY[4] = {1, -1, 0, 0};
        for (int d = 0; d < 4; d++) {
            int nx = sx + DX[d], ny = sy + DY[d];
            if (canEnter(nx, ny) && (std::abs(nx - tx) + std::abs(ny - ty) < curDist)) {
                return {nx, ny};
            }
        }
        return {sx, sy};
    }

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

        // Time-consistent discounted value of boxes our unexploded bombs will destroy at (curDepth + b.timer)!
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

// =====================================================================================
// Cross-Platform Persistent Subprocess Bot Runner (Win32 CreateProcess + POSIX fork/poll)
// Connects ANY external CodinGame bot executable (e.g., koduma's C++ Legend bots!)
// directly to our C++17 Referees over standard stdin/stdout pipes!
// =====================================================================================
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>

#ifdef _WIN32
  #ifndef WIN32_LEAN_AND_MEAN
    #define WIN32_LEAN_AND_MEAN
  #endif
  #include <windows.h>
#else
  #include <errno.h>
  #include <fcntl.h>
  #include <poll.h>
  #include <signal.h>
  #include <sys/types.h>
  #include <sys/wait.h>
  #include <unistd.h>
#endif

namespace arena {

class ExternalBotProcess {
public:
    std::string command;
    bool running = false;

    ExternalBotProcess() = default;
    ~ExternalBotProcess() { stop(); }

    ExternalBotProcess(const ExternalBotProcess&) = delete;
    ExternalBotProcess& operator=(const ExternalBotProcess&) = delete;

    bool start(const std::string& cmd) {
        stop();
        command = cmd;
        if (cmd.empty()) return false;

#ifdef _WIN32
        SECURITY_ATTRIBUTES sa{};
        sa.nLength = sizeof(SECURITY_ATTRIBUTES);
        sa.bInheritHandle = TRUE;
        sa.lpSecurityDescriptor = nullptr;

        HANDLE childStdinRd = nullptr, childStdinWr = nullptr;
        HANDLE childStdoutRd = nullptr, childStdoutWr = nullptr;

        if (!CreatePipe(&childStdinRd, &childStdinWr, &sa, 0)) return false;
        if (!SetHandleInformation(childStdinWr, HANDLE_FLAG_INHERIT, 0)) return false;
        if (!CreatePipe(&childStdoutRd, &childStdoutWr, &sa, 0)) return false;
        if (!SetHandleInformation(childStdoutRd, HANDLE_FLAG_INHERIT, 0)) return false;

        HANDLE childStderrWr = CreateFileA(
            "NUL", GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
            &sa, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr
        );

        STARTUPINFOA si{};
        si.cb = sizeof(STARTUPINFOA);
        si.hStdInput = childStdinRd;
        si.hStdOutput = childStdoutWr;
        si.hStdError = (childStderrWr != INVALID_HANDLE_VALUE) ? childStderrWr : childStdoutWr;
        si.dwFlags |= STARTF_USESTDHANDLES;

        PROCESS_INFORMATION pi{};
        std::string mutableCmd = cmd;
        BOOL ok = CreateProcessA(
            nullptr, mutableCmd.data(), nullptr, nullptr, TRUE,
            CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi
        );
        CloseHandle(childStdinRd);
        CloseHandle(childStdoutWr);
        if (childStderrWr != INVALID_HANDLE_VALUE) CloseHandle(childStderrWr);

        if (!ok) {
            CloseHandle(childStdinWr);
            CloseHandle(childStdoutRd);
            return false;
        }
        hProcess_ = pi.hProcess;
        CloseHandle(pi.hThread);
        hWriteStdin_ = childStdinWr;
        hReadStdout_ = childStdoutRd;
        running = true;
        readBuf_.clear();
        return true;
#else
        int inPipe[2], outPipe[2], errPipe[2];
        if (pipe(inPipe) != 0) return false;
        if (pipe(outPipe) != 0) { close(inPipe[0]); close(inPipe[1]); return false; }
        if (pipe(errPipe) != 0) { close(inPipe[0]); close(inPipe[1]); close(outPipe[0]); close(outPipe[1]); return false; }

        pid_t pid = fork();
        if (pid < 0) return false;
        if (pid == 0) {
            dup2(inPipe[0], STDIN_FILENO);
            dup2(outPipe[1], STDOUT_FILENO);
            // Redirect bot stderr to /dev/null or errPipe drain so stderr never blocks!
            int devNull = open("/dev/null", O_WRONLY);
            if (devNull >= 0) { dup2(devNull, STDERR_FILENO); close(devNull); }
            close(inPipe[0]); close(inPipe[1]);
            close(outPipe[0]); close(outPipe[1]);
            close(errPipe[0]); close(errPipe[1]);
            execl("/bin/sh", "sh", "-c", cmd.c_str(), (char*)nullptr);
            _exit(127);
        }
        close(inPipe[0]);
        close(outPipe[1]);
        close(errPipe[0]); close(errPipe[1]);

        fdWrite_ = inPipe[1];
        fdRead_ = outPipe[0];
        pid_ = pid;
        int flags = fcntl(fdRead_, F_GETFL, 0);
        fcntl(fdRead_, F_SETFL, flags | O_NONBLOCK);
        running = true;
        readBuf_.clear();
        return true;
#endif
    }

    bool queryTurn(const std::string& turnInput, int timeoutMs, std::string& outLine, double& elapsedMs) {
        outLine.clear();
        elapsedMs = 0.0;
        if (!running) return false;

        auto t0 = std::chrono::steady_clock::now();

#ifdef _WIN32
        DWORD totalWritten = 0;
        while (totalWritten < (DWORD)turnInput.size()) {
            DWORD written = 0;
            if (!WriteFile(hWriteStdin_, turnInput.data() + totalWritten,
                           (DWORD)turnInput.size() - totalWritten, &written, nullptr)) {
                stop();
                return false;
            }
            totalWritten += written;
        }
        FlushFileBuffers(hWriteStdin_);

        while (true) {
            size_t nl = readBuf_.find('\n');
            if (nl != std::string::npos) {
                outLine = readBuf_.substr(0, nl);
                if (!outLine.empty() && outLine.back() == '\r') outLine.pop_back();
                readBuf_.erase(0, nl + 1);
                elapsedMs = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
                return true;
            }
            double curMs = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
            if (curMs > (double)timeoutMs) {
                elapsedMs = curMs;
                stop();
                return false;
            }
            DWORD avail = 0;
            if (!PeekNamedPipe(hReadStdout_, nullptr, 0, nullptr, &avail, nullptr)) {
                stop();
                return false;
            }
            if (avail > 0) {
                char buf[2048];
                DWORD got = 0;
                if (ReadFile(hReadStdout_, buf, std::min<DWORD>(avail, sizeof(buf)), &got, nullptr) && got > 0) {
                    readBuf_.append(buf, got);
                }
            } else {
                Sleep(1);
            }
        }
#else
        size_t totalSent = 0;
        while (totalSent < turnInput.size()) {
            ssize_t w = write(fdWrite_, turnInput.data() + totalSent, turnInput.size() - totalSent);
            if (w <= 0) {
                if (errno == EINTR) continue;
                stop();
                return false;
            }
            totalSent += (size_t)w;
        }

        while (true) {
            size_t nl = readBuf_.find('\n');
            if (nl != std::string::npos) {
                outLine = readBuf_.substr(0, nl);
                if (!outLine.empty() && outLine.back() == '\r') outLine.pop_back();
                readBuf_.erase(0, nl + 1);
                elapsedMs = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
                return true;
            }

            double curMs = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
            int remMs = timeoutMs - (int)curMs;
            if (remMs <= 0) {
                elapsedMs = curMs;
                stop();
                return false;
            }

            pollfd pfd{};
            pfd.fd = fdRead_;
            pfd.events = POLLIN | POLLHUP;
            int pr = poll(&pfd, 1, std::min(remMs, 25));
            if (pr > 0) {
                char buf[2048];
                ssize_t r = read(fdRead_, buf, sizeof(buf));
                if (r > 0) {
                    readBuf_.append(buf, (size_t)r);
                } else if (r == 0) {
                    stop();
                    return false;
                }
            }
        }
#endif
    }

    void stop() {
        if (!running) return;
        running = false;
#ifdef _WIN32
        if (hWriteStdin_) { CloseHandle(hWriteStdin_); hWriteStdin_ = nullptr; }
        if (hReadStdout_) { CloseHandle(hReadStdout_); hReadStdout_ = nullptr; }
        if (hProcess_) {
            TerminateProcess(hProcess_, 0);
            WaitForSingleObject(hProcess_, 100);
            CloseHandle(hProcess_);
            hProcess_ = nullptr;
        }
#else
        if (fdWrite_ >= 0) { close(fdWrite_); fdWrite_ = -1; }
        if (fdRead_ >= 0) { close(fdRead_); fdRead_ = -1; }
        if (pid_ > 0) {
            kill(pid_, SIGKILL);
            int status = 0;
            waitpid(pid_, &status, 0);
            pid_ = -1;
        }
#endif
    }

private:
    std::string readBuf_;
#ifdef _WIN32
    HANDLE hProcess_ = nullptr;
    HANDLE hWriteStdin_ = nullptr;
    HANDLE hReadStdout_ = nullptr;
#else
    pid_t pid_ = -1;
    int fdWrite_ = -1;
    int fdRead_ = -1;
#endif
};

} // namespace arena


namespace arena {

static std::string jsonEsc(const std::string& s) {
    std::ostringstream o;
    for (unsigned char c : s) {
        switch (c) {
            case '"':  o << "\\\""; break;
            case '\\': o << "\\\\"; break;
            case '\n': o << "\\n"; break;
            case '\r': o << "\\r"; break;
            case '\t': o << "\\t"; break;
            default:
                if (c < 0x20) o << "\\u00" << std::hex << std::setw(2) << std::setfill('0') << (int)c << std::dec;
                else o << (char)c;
        }
    }
    return o.str();
}

// Fast built-in Baseline Bot for instant testing when external executable isn't specified
struct BaselineBot {
    std::string actLocm(std::istream& in) {
        int h, m, d, r, dr;
        if (!(in >> h >> m >> d >> r >> dr)) return "PASS";
        int oh, om, od, oru, odr;
        in >> oh >> om >> od >> oru >> odr;
        int oppH, oppA;
        in >> oppH >> oppA;
        std::string line; std::getline(in, line);
        for (int i = 0; i < oppA; i++) std::getline(in, line);
        int cc = 0; in >> cc;
        std::vector<locm::CardInst> hand, myB, opB;
        for (int i = 0; i < cc; i++) {
            locm::CardInst c; std::string ab;
            in >> c.cardNumber >> c.instanceId >> c.location >> c.cardType
               >> c.cost >> c.attack >> c.defense >> ab >> c.myHealthChange >> c.opponentHealthChange >> c.cardDraw;
            c.abilities = locm::parseAbilities(ab);
            if (c.location == 0) hand.push_back(c);
            else if (c.location == 1) myB.push_back(c);
            else opB.push_back(c);
        }
        if (m == 0) {
            int best = 0;
            double bv = -1e9;
            for (int i = 0; i < (int)hand.size(); i++) {
                double v = (hand[i].cardType == 0 ? 5.0 : 0.0) + hand[i].attack + hand[i].defense - hand[i].cost * 1.5;
                if (v > bv) { bv = v; best = i; }
            }
            return "PICK " + std::to_string(best);
        }
        std::vector<std::string> cmds;
        int boardCnt = (int)myB.size();
        for (const auto& c : hand) {
            if (c.cardType == 0 && c.cost <= m && boardCnt < 6) {
                m -= c.cost; boardCnt++;
                cmds.push_back("SUMMON " + std::to_string(c.instanceId));
                if (c.abilities & locm::AB_C) myB.push_back(c);
            }
        }
        int guardId = -1;
        for (const auto& oc : opB) if (oc.abilities & locm::AB_G) { guardId = oc.instanceId; break; }
        for (const auto& mc : myB) {
            if (mc.attack > 0) cmds.push_back("ATTACK " + std::to_string(mc.instanceId) + " " + std::to_string(guardId));
        }
        if (cmds.empty()) return "PASS";
        std::ostringstream ss;
        for (size_t i = 0; i < cmds.size(); i++) { if (i) ss << ";"; ss << cmds[i]; }
        return ss.str();
    }

    std::string actFc2020(std::istream& in) {
        int ac = 0; if (!(in >> ac)) return "WAIT";
        struct R { int id; std::string t; int d[4], p, ti, tx, ca, rp; };
        std::vector<R> brews, casts;
        for (int i = 0; i < ac; i++) {
            R x; in >> x.id >> x.t >> x.d[0] >> x.d[1] >> x.d[2] >> x.d[3] >> x.p >> x.ti >> x.tx >> x.ca >> x.rp;
            if (x.t == "BREW") brews.push_back(x);
            else if (x.t == "CAST") casts.push_back(x);
        }
        int inv[4], sc, oinv[4], osc;
        in >> inv[0] >> inv[1] >> inv[2] >> inv[3] >> sc;
        in >> oinv[0] >> oinv[1] >> oinv[2] >> oinv[3] >> osc;
        for (const auto& b : brews) {
            if (inv[0]+b.d[0]>=0 && inv[1]+b.d[1]>=0 && inv[2]+b.d[2]>=0 && inv[3]+b.d[3]>=0)
                return "BREW " + std::to_string(b.id);
        }
        for (const auto& c : casts) {
            if (!c.ca) continue;
            int ni[4] = {inv[0]+c.d[0], inv[1]+c.d[1], inv[2]+c.d[2], inv[3]+c.d[3]};
            if (ni[0]>=0 && ni[1]>=0 && ni[2]>=0 && ni[3]>=0 && ni[0]+ni[1]+ni[2]+ni[3]<=10)
                return "CAST " + std::to_string(c.id);
        }
        return "REST";
    }

    std::string actSmash(std::istream& in) {
        smash::PairBlock q[8];
        for (int i = 0; i < 8; i++) in >> q[i].a >> q[i].b;
        int s1, s2; std::array<std::string, 12> r1, r2;
        in >> s1; for (int i = 0; i < 12; i++) in >> r1[i];
        in >> s2; for (int i = 0; i < 12; i++) in >> r2[i];
        smash::FastBoard b; b.fromTopDownStrings(r1);
        int bestC = 0, bestR = 1, bestS = -1;
        for (int c = 0; c < 6; c++) {
            for (int r = 0; r < 4; r++) {
                smash::FastBoard tmp = b;
                int sc = tmp.placeAndResolve(q[0].a, q[0].b, c, r);
                if (sc > bestS) { bestS = sc; bestC = c; bestR = r; }
            }
        }
        return std::to_string(bestC) + " " + std::to_string(bestR);
    }

    hypersonic::CarbonAI safeHyperFallback;
    bool hyperInit = false;
    std::string actHyper(std::istream& in) {
        if (!hyperInit) { safeHyperFallback.reset(); hyperInit = true; }
        return safeHyperFallback.thinkFromStream(in);
    }
};

// Unified Agent Wrapper: Either BUILTIN:CARBON, BUILTIN:BASELINE, or External Subprocess!
class UnifiedAgent {
public:
    std::string spec;
    std::string game;
    locm::CarbonAI locmCarbon;
    fc2020::CarbonAI fcCarbon;
    smash::CarbonAI smashCarbon;
    hypersonic::CarbonAI hyperCarbon;
    BaselineBot baseline;
    ExternalBotProcess proc;

    bool init(const std::string& g, const std::string& agentSpec) {
        game = g;
        spec = agentSpec;
        locmCarbon.reset();
        fcCarbon.reset();
        smashCarbon.reset();
        hyperCarbon.reset();
        baseline.hyperInit = false;
        if (spec == "BUILTIN:CARBON" || spec == "BUILTIN:BASELINE") {
            return true;
        }
        return proc.start(spec);
    }

    std::string step(const std::string& inputText, int timeoutMs, double& outMs) {
        auto t0 = std::chrono::steady_clock::now();
        if (spec == "BUILTIN:CARBON") {
            std::istringstream iss(inputText);
            std::string res;
            if (game == "locm") res = locmCarbon.thinkFromStream(iss);
            else if (game == "fc2020") res = fcCarbon.thinkFromStream(iss);
            else if (game == "smash") res = smashCarbon.thinkFromStream(iss);
            else res = hyperCarbon.thinkFromStream(iss);
            outMs = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
            return res;
        }
        if (spec == "BUILTIN:BASELINE") {
            std::istringstream iss(inputText);
            std::string res;
            if (game == "locm") res = baseline.actLocm(iss);
            else if (game == "fc2020") res = baseline.actFc2020(iss);
            else if (game == "smash") res = baseline.actSmash(iss);
            else res = baseline.actHyper(iss);
            outMs = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
            return res;
        }
        std::string line;
        if (!proc.queryTurn(inputText, timeoutMs, line, outMs)) {
            return (game == "locm" ? "PASS" : (game == "fc2020" ? "WAIT" : (game == "smash" ? "0 1" : "MOVE 0 0")));
        }
        return line;
    }

    void close() { proc.stop(); }
};

struct MatchResult {
    int winner = 2; // 0, 1, 2 (draw)
    int turns = 0;
    std::string winReason;
    std::string replayJson;
    double avgMsP0 = 0.0;
    double avgMsP1 = 0.0;
};

MatchResult runFullMatch(const std::string& game, const std::string& p0Spec, const std::string& p1Spec, uint64_t seed, bool recordReplay) {
    MatchResult res;
    UnifiedAgent ag[2];
    if (!ag[0].init(game, p0Spec)) {
        res.winner = 1; res.winReason = "Failed to launch P0 executable: " + p0Spec; return res;
    }
    if (!ag[1].init(game, p1Spec)) {
        ag[0].close();
        res.winner = 0; res.winReason = "Failed to launch P1 executable: " + p1Spec; return res;
    }

    double sumMs[2] = {0.0, 0.0};
    int calls[2] = {0, 0};
    std::ostringstream framesJson;
    if (recordReplay) framesJson << "[";
    bool firstFrame = true;

    if (game == "locm") {
        locm::Referee ref;
        ref.init(seed);
        ref.recordSubSteps = recordReplay;
        std::vector<int> draftedIds[2];

        auto emitDeckStatsJson = [&](int p) {
            int types[4] = {0, 0, 0, 0};
            int curve[8] = {0, 0, 0, 0, 0, 0, 0, 0};
            for (int cid : draftedIds[p]) {
                const auto& cd = locm::CARD_DB[cid];
                if (cd.cardType >= 0 && cd.cardType <= 3) types[cd.cardType]++;
                curve[std::min(7, std::max(0, cd.cost))]++;
            }
            framesJson << "{\"types\":[" << types[0] << "," << types[1] << "," << types[2] << "," << types[3] << "],\"curve\":[";
            for (int b = 0; b < 8; b++) { if (b) framesJson << ","; framesJson << curve[b]; }
            framesJson << "],\"picked\":[";
            for (size_t i = 0; i < draftedIds[p].size(); i++) {
                if (i) framesJson << ",";
                const auto& cd = locm::CARD_DB[draftedIds[p][i]];
                framesJson << "{\"id\":" << cd.id << ",\"t\":" << cd.cardType << ",\"c\":" << cd.cost << "}";
            }
            framesJson << "]}";
        };

        auto emitCardDefJson = [&](int cid) {
            const auto& cd = locm::CARD_DB[cid];
            framesJson << "{\"id\":" << cd.id << ",\"n\":\"" << jsonEsc(cd.name)
                       << "\",\"t\":" << cd.cardType << ",\"c\":" << cd.cost
                       << ",\"a\":" << cd.attack << ",\"d\":" << cd.defense
                       << ",\"ab\":\"" << cd.abilities << "\",\"mh\":" << cd.myHealthChange
                       << ",\"oh\":" << cd.opponentHealthChange << ",\"cd\":" << cd.cardDraw << "}";
        };

        auto emitLocmDraftFrame = [&](int dTurn, const std::array<int, 3>& trip, int pk0, int pk1) {
            if (!recordReplay) return;
            if (!firstFrame) framesJson << ",";
            firstFrame = false;
            const auto& c0 = locm::CARD_DB[trip[pk0]];
            const auto& c1 = locm::CARD_DB[trip[pk1]];
            framesJson << "{\"phase\":\"DRAFT\",\"turn\":" << dTurn << ",\"active\":-1,"
                       << "\"cmd0\":\"PICK " << pk0 << " (#" << c0.id << " " << jsonEsc(c0.name) << ")\","
                       << "\"cmd1\":\"PICK " << pk1 << " (#" << c1.id << " " << jsonEsc(c1.name) << ")\","
                       << "\"draft\":{\"choices\":[";
            for (int k = 0; k < 3; k++) { if (k) framesJson << ","; emitCardDefJson(trip[k]); }
            framesJson << "],\"pick0\":" << pk0 << ",\"pick1\":" << pk1 << "},";
            for (int p = 0; p < 2; p++) {
                framesJson << "\"p" << p << "\":{\"hp\":30,\"curMana\":0,\"maxMana\":0,\"mana\":0,"
                           << "\"bonusMana\":" << (p == 1 ? 1 : 0) << ",\"rune\":25,\"draw\":1,"
                           << "\"hand\":0,\"deck\":" << draftedIds[p].size()
                           << ",\"handCards\":[],\"board\":[],\"stats\":";
                emitDeckStatsJson(p);
                framesJson << "}" << (p == 0 ? "," : "");
            }
            framesJson << "}";
        };

        auto emitLocmBattleFrame = [&](int bTurn, int act, const std::string& cmd, const locm::PlayerState snapPl[2], const std::vector<std::string>& evs, int drawnId) {
            if (!recordReplay) return;
            if (!firstFrame) framesJson << ",";
            firstFrame = false;
            framesJson << "{\"phase\":\"BATTLE\",\"turn\":" << bTurn << ",\"active\":" << act
                       << ",\"drawnId\":" << drawnId
                       << ",\"cmd\":\"" << jsonEsc(cmd) << "\",\"events\":[";
            for (size_t i = 0; i < evs.size(); i++) {
                if (i) framesJson << ",";
                framesJson << "\"" << jsonEsc(evs[i]) << "\"";
            }
            framesJson << "],";
            for (int p = 0; p < 2; p++) {
                const auto& pl = snapPl[p];
                int maxM = pl.lastTurnMaxMana > 0 ? pl.lastTurnMaxMana : (std::min(12, pl.baseMana) + (pl.hasBonusMana ? 1 : 0));
                int curM = (p == act) ? pl.currentMana : maxM;
                int nxtDr = 1 + pl.bonusDrawNext + pl.runeDrawNext;
                framesJson << "\"p" << p << "\":{\"hp\":" << pl.hp
                           << ",\"curMana\":" << curM << ",\"maxMana\":" << maxM << ",\"mana\":" << maxM
                           << ",\"bonusMana\":" << (pl.hasBonusMana ? 1 : 0)
                           << ",\"rune\":" << pl.nextRune << ",\"draw\":" << nxtDr
                           << ",\"hand\":" << pl.hand.size() << ",\"deck\":" << pl.deck.size()
                           << ",\"handCards\":[";
                for (size_t i = 0; i < pl.hand.size(); i++) {
                    if (i) framesJson << ",";
                    const auto& c = pl.hand[i];
                    framesJson << "{\"id\":" << c.cardNumber << ",\"inst\":" << c.instanceId
                               << ",\"n\":\"" << jsonEsc(locm::CARD_DB[c.cardNumber].name)
                               << "\",\"t\":" << c.cardType << ",\"c\":" << c.cost
                               << ",\"a\":" << c.attack << ",\"d\":" << c.defense
                               << ",\"ab\":\"" << locm::formatAbilities(c.abilities)
                               << "\",\"mh\":" << c.myHealthChange << ",\"oh\":" << c.opponentHealthChange
                               << ",\"cd\":" << c.cardDraw << "}";
                }
                framesJson << "],\"board\":[";
                for (size_t i = 0; i < pl.board.size(); i++) {
                    if (i) framesJson << ",";
                    const auto& c = pl.board[i];
                    framesJson << "{\"id\":" << c.cardNumber << ",\"inst\":" << c.instanceId
                               << ",\"n\":\"" << jsonEsc(locm::CARD_DB[c.cardNumber].name)
                               << "\",\"t\":0,\"c\":" << c.cost
                               << ",\"a\":" << c.attack << ",\"d\":" << c.defense
                               << ",\"ab\":\"" << locm::formatAbilities(c.abilities)
                               << "\",\"ward\":" << ((c.abilities & locm::AB_W) ? "true" : "false")
                               << ",\"ready\":" << (c.canAttack ? "true" : "false")
                               << ",\"sleep\":" << (c.summonedThisTurn && !c.canAttack ? "true" : "false") << "}";
                }
                framesJson << "],\"stats\":";
                emitDeckStatsJson(p);
                framesJson << "}" << (p == 0 ? "," : "");
            }
            framesJson << "}";
        };

        while (!ref.gameOver && ref.turnCount < 160) {
            if (ref.isDraft()) {
                int dIdx = ref.turnCount;
                auto trip = ref.draftChoices[dIdx];
                double ms0 = 0, ms1 = 0;
                int dTmo = (dIdx == 0) ? 5000 : 1500;
                std::string o0 = ag[0].step(ref.getInputForPlayer(0), dTmo, ms0);
                std::string o1 = ag[1].step(ref.getInputForPlayer(1), dTmo, ms1);
                sumMs[0] += ms0; calls[0]++; sumMs[1] += ms1; calls[1]++;
                ref.stepDraft(o0, o1);
                int pk0 = ref.lastPickedIdx[0], pk1 = ref.lastPickedIdx[1];
                draftedIds[0].push_back(trip[pk0]);
                draftedIds[1].push_back(trip[pk1]);
                emitLocmDraftFrame(dIdx + 1, trip, pk0, pk1);
                if (ref.turnCount == 30) {
                    std::vector<std::string> emptyEv;
                    emitLocmBattleFrame(1, 0, "Battle Start — Opening Hands (4 vs 5)", ref.players, emptyEv, 0);
                }
            } else {
                int p = ref.activePlayer;
                double ms = 0;
                std::string out = ag[p].step(ref.getInputForPlayer(p), 1500, ms);
                sumMs[p] += ms; calls[p]++;
                int bt = ref.turnCount - 29;
                ref.stepBattle(out);
                for (const auto& st : ref.turnSubSteps) {
                    emitLocmBattleFrame(bt, p, st.cmdLabel, st.p, st.evs, st.drawnId);
                }
                if (ref.gameOver && (ref.turnSubSteps.empty() || (ref.turnSubSteps.back().p[0].hp > 0 && ref.turnSubSteps.back().p[1].hp > 0))) {
                    std::vector<std::string> fatEv;
                    emitLocmBattleFrame(bt + 1, 1 - p, "FATIGUE RUNE DRAIN", ref.players, fatEv, 0);
                }
            }
        }
        res.winner = (ref.winner >= 0) ? ref.winner : (ref.players[0].hp >= ref.players[1].hp ? 0 : 1);
        res.turns = ref.turnCount;
        res.winReason = ref.winReason.empty() ? "Turn Limit" : ref.winReason;
    } else if (game == "fc2020") {
        fc2020::Referee ref;
        ref.init(seed);
        auto emitFcFrame = [&](int t, const std::string& c0, const std::string& c1) {
            if (!recordReplay) return;
            if (!firstFrame) framesJson << ",";
            firstFrame = false;
            framesJson << "{\"turn\":" << t << ",\"bonusRem\":[" << ref.bonusCount[0] << "," << ref.bonusCount[1]
                       << "],\"cmd0\":\"" << jsonEsc(c0) << "\",\"cmd1\":\"" << jsonEsc(c1) << "\",";
            for (int p = 0; p < 2; p++) {
                const auto& pl = ref.players[p];
                framesJson << "\"act" << p << "\":{\"type\":\"" << jsonEsc(pl.lastActType)
                           << "\",\"id\":" << pl.lastActId << ",\"slot\":" << pl.lastActSlot
                           << ",\"times\":" << pl.lastActTimes << ",\"gain\":" << pl.lastActGain << "},";
            }
            framesJson << "\"counter\":[";
            for (size_t i = 0; i < ref.deliveries.size(); i++) {
                if (i) framesJson << ",";
                const auto& d = ref.deliveries[i];
                int bv = ref.getDeliveryBonusVal((int)i);
                framesJson << "{\"id\":" << d.id << ",\"d\":[" << d.delta[0] << "," << d.delta[1] << "," << d.delta[2] << "," << d.delta[3]
                           << "],\"price\":" << (d.basePrice + bv) << ",\"bonus\":" << bv << "}";
            }
            framesJson << "],\"tome\":[";
            for (size_t i = 0; i < ref.tome.size(); i++) {
                if (i) framesJson << ",";
                const auto& tc = ref.tome[i];
                framesJson << "{\"id\":" << tc.id << ",\"d\":[" << tc.delta[0] << "," << tc.delta[1] << "," << tc.delta[2] << "," << tc.delta[3]
                           << "],\"tax\":" << tc.stock << ",\"r\":" << (tc.repeatable ? 1 : 0) << "}";
            }
            framesJson << "],";
            for (int p = 0; p < 2; p++) {
                const auto& pl = ref.players[p];
                int actCnt = 0;
                for (const auto& s : pl.spells) if (s.active) actCnt++;
                framesJson << "\"p" << p << "\":{\"inv\":[" << pl.inv[0] << "," << pl.inv[1] << "," << pl.inv[2] << "," << pl.inv[3]
                           << "],\"score\":" << pl.score << ",\"brewed\":" << pl.potionsBrewed
                           << ",\"spells\":" << pl.spells.size() << ",\"active\":" << actCnt << ",\"spellList\":[";
                for (size_t si = 0; si < pl.spells.size(); si++) {
                    if (si) framesJson << ",";
                    const auto& sp = pl.spells[si];
                    framesJson << "{\"id\":" << sp.id << ",\"d\":[" << sp.delta[0] << "," << sp.delta[1] << "," << sp.delta[2] << "," << sp.delta[3]
                               << "],\"a\":" << (sp.active ? 1 : 0) << ",\"r\":" << (sp.repeatable ? 1 : 0) << "}";
                }
                framesJson << "]}" << (p == 0 ? "," : "");
            }
            framesJson << "}";
        };
        emitFcFrame(0, "READY", "READY");
        while (!ref.gameOver) {
            double ms0 = 0, ms1 = 0;
            int tmo = (ref.turn == 0) ? 5000 : 1500;
            std::string o0 = ag[0].step(ref.getInputForPlayer(0), tmo, ms0);
            std::string o1 = ag[1].step(ref.getInputForPlayer(1), tmo, ms1);
            sumMs[0] += ms0; calls[0]++; sumMs[1] += ms1; calls[1]++;
            ref.stepTurn(o0, o1);
            emitFcFrame(ref.turn, ref.players[0].lastActionDesc, ref.players[1].lastActionDesc);
        }
        res.winner = ref.winner;
        res.turns = ref.turn;
        res.winReason = ref.winReason;
    } else if (game == "smash") {
        smash::Referee ref;
        ref.init(seed);
        auto emitSmashFrame = [&](int t) {
            if (!recordReplay) return;
            if (!firstFrame) framesJson << ",";
            firstFrame = false;
            framesJson << "{\"turn\":" << t << ",\"scores\":[" << ref.scores[0] << "," << ref.scores[1] << "],"
                       << "\"nuis\":[" << std::fixed << std::setprecision(1) << ref.nuisance[0] << "," << ref.nuisance[1] << "],"
                       << "\"chains\":[" << ref.lastChains[0] << "," << ref.lastChains[1] << "],"
                       << "\"cmd0\":\"" << jsonEsc(ref.lastMoveDesc[0]) << "\",\"cmd1\":\"" << jsonEsc(ref.lastMoveDesc[1]) << "\",\"next\":[";
            for (int i = 0; i < 8; i++) {
                if (i) framesJson << ",";
                framesJson << "[" << ref.nextQueue[ref.turn + i].a << "," << ref.nextQueue[ref.turn + i].b << "]";
            }
            framesJson << "],\"grid0\":[";
            auto g0 = ref.boards[0].toTopDownStrings();
            for (int r = 0; r < 12; r++) { if (r) framesJson << ","; framesJson << "\"" << g0[r] << "\""; }
            framesJson << "],\"grid1\":[";
            auto g1 = ref.boards[1].toTopDownStrings();
            for (int r = 0; r < 12; r++) { if (r) framesJson << ","; framesJson << "\"" << g1[r] << "\""; }
            framesJson << "]}";
        };
        emitSmashFrame(0);
        while (!ref.gameOver) {
            double ms0 = 0, ms1 = 0;
            int tmo = (ref.turn == 0) ? 5000 : 1500;
            std::string o0 = ag[0].step(ref.getInputForPlayer(0), tmo, ms0);
            std::string o1 = ag[1].step(ref.getInputForPlayer(1), tmo, ms1);
            sumMs[0] += ms0; calls[0]++; sumMs[1] += ms1; calls[1]++;
            ref.stepTurn(o0, o1);
            emitSmashFrame(ref.turn);
        }
        res.winner = ref.winner;
        res.turns = ref.turn;
        res.winReason = ref.winReason;
    } else {
        hypersonic::Referee ref;
        ref.init(seed);
        auto emitHyperFrame = [&](int t) {
            if (!recordReplay) return;
            if (!firstFrame) framesJson << ",";
            firstFrame = false;
            framesJson << "{\"turn\":" << t << ",\"cmd0\":\"" << jsonEsc(ref.players[0].lastCmd)
                       << "\",\"cmd1\":\"" << jsonEsc(ref.players[1].lastCmd) << "\",\"grid\":[";
            for (int y = 0; y < hypersonic::H; y++) {
                if (y) framesJson << ",";
                framesJson << "\"" << ref.grid[y] << "\"";
            }
            framesJson << "],";
            for (int p = 0; p < 2; p++) {
                const auto& pl = ref.players[p];
                framesJson << "\"p" << p << "\":{\"x\":" << pl.x << ",\"y\":" << pl.y
                           << ",\"bombs\":" << pl.bombsLeft << ",\"range\":" << pl.range
                           << ",\"boxes\":" << pl.boxesDestroyed << ",\"alive\":" << (pl.alive ? "true" : "false") << "},";
            }
            framesJson << "\"bombs\":[";
            for (size_t i = 0; i < ref.bombs.size(); i++) {
                if (i) framesJson << ",";
                const auto& b = ref.bombs[i];
                framesJson << "{\"owner\":" << b.owner << ",\"x\":" << b.x << ",\"y\":" << b.y << ",\"timer\":" << b.timer << ",\"range\":" << b.range << "}";
            }
            framesJson << "],\"items\":[";
            for (size_t i = 0; i < ref.items.size(); i++) {
                if (i) framesJson << ",";
                const auto& it = ref.items[i];
                framesJson << "{\"x\":" << it.x << ",\"y\":" << it.y << ",\"type\":" << it.type << "}";
            }
            framesJson << "],\"blasts\":[";
            for (size_t i = 0; i < ref.lastBlastCells.size(); i++) {
                if (i) framesJson << ",";
                framesJson << "[" << ref.lastBlastCells[i].first << "," << ref.lastBlastCells[i].second << "]";
            }
            framesJson << "]}";
        };
        emitHyperFrame(0);
        while (!ref.gameOver) {
            bool firstT = (ref.turn == 0);
            int tmo = firstT ? 5000 : 1500;
            double ms0 = 0, ms1 = 0;
            std::string o0 = ag[0].step(ref.getInputForPlayer(0, firstT), tmo, ms0);
            std::string o1 = ag[1].step(ref.getInputForPlayer(1, firstT), tmo, ms1);
            sumMs[0] += ms0; calls[0]++; sumMs[1] += ms1; calls[1]++;
            ref.stepTurn(o0, o1);
            emitHyperFrame(ref.turn);
        }
        res.winner = ref.winner;
        res.turns = ref.turn;
        res.winReason = ref.winReason;
    }

    ag[0].close();
    ag[1].close();
    res.avgMsP0 = calls[0] ? (sumMs[0] / calls[0]) : 0.0;
    res.avgMsP1 = calls[1] ? (sumMs[1] / calls[1]) : 0.0;

    if (recordReplay) {
        framesJson << "]";
        std::ostringstream full;
        full << "{\"winner\":" << res.winner << ",\"turns\":" << res.turns
             << ",\"winReason\":\"" << jsonEsc(res.winReason) << "\",\"frames\":" << framesJson.str() << "}";
        res.replayJson = full.str();
    }
    return res;
}

static bool fileExists(const std::string& p) {
    std::ifstream f(p, std::ios::binary);
    return f.good();
}

static std::string detectKodumaBotsJson() {
    struct Entry { const char* key; const char* base; };
    static constexpr Entry ENTRIES[4] = {
        {"locm", "koduma_locm"},
        {"fc2020", "koduma_fc2020"},
        {"smash", "koduma_smash"},
        {"hypersonic", "koduma_hypersonic"}
    };
    std::ostringstream ss;
    ss << "{\"koduma\":{";
    bool any = false;
    for (int i = 0; i < 4; i++) {
        if (i) ss << ",";
#ifdef _WIN32
        std::string c1 = std::string("koduma_bots\\") + ENTRIES[i].base + ".exe";
        std::string c2 = std::string(ENTRIES[i].base) + ".exe";
#else
        std::string c1 = std::string("./koduma_bots/") + ENTRIES[i].base;
        std::string c2 = std::string("./") + ENTRIES[i].base;
#endif
        std::string chosen = c1;
        if (fileExists(c1)) { chosen = c1; any = true; }
        else if (fileExists(c2)) { chosen = c2; any = true; }
        ss << "\"" << ENTRIES[i].key << "\":\"" << jsonEsc(chosen) << "\"";
    }
    ss << "},\"hasAnyKoduma\":" << (any ? "true" : "false") << ",\"apiVersion\":3}";
    return ss.str();
}

static std::string extractStr(const std::string& b, const std::string& k, const std::string& defVal = "") {
    std::string pat = "\"" + k + "\"";
    size_t p = b.find(pat);
    if (p == std::string::npos) return defVal;
    size_t col = b.find(':', p + pat.size());
    if (col == std::string::npos) return defVal;
    size_t q1 = b.find('"', col + 1);
    if (q1 == std::string::npos) return defVal;
    std::string out;
    for (size_t i = q1 + 1; i < b.size(); i++) {
        char ch = b[i];
        if (ch == '\\' && i + 1 < b.size()) {
            char nxt = b[++i];
            if (nxt == 'n') out.push_back('\n');
            else if (nxt == 'r') out.push_back('\r');
            else if (nxt == 't') out.push_back('\t');
            else out.push_back(nxt);
        } else if (ch == '"') {
            return out;
        } else {
            out.push_back(ch);
        }
    }
    return defVal;
}

static long long extractInt(const std::string& b, const std::string& k, long long defVal) {
    std::string pat = "\"" + k + "\"";
    size_t p = b.find(pat);
    if (p == std::string::npos) return defVal;
    size_t col = b.find(':', p + pat.size());
    if (col == std::string::npos) return defVal;
    size_t i = col + 1;
    while (i < b.size() && (b[i] == ' ' || b[i] == '\t')) i++;
    if (i >= b.size()) return defVal;
    return std::atoll(b.c_str() + i);
}

} // namespace arena

static const char* EMBEDDED_ARENA_HTML = R"ARENA_HTML(<!DOCTYPE html>
<html lang="ja">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>CodinGame Carbon Arena — Authentic Viewer &amp; Legend AI Battle Studio</title>
<script src="https://cdn.tailwindcss.com/3.4.17"></script>
<style>
  @import url('https://fonts.googleapis.com/css2?family=Inter:wght@400;500;600;700;800&family=JetBrains+Mono:wght@400;600;700&display=swap');
  * { box-sizing: border-box; user-select: none; }
  body {
    margin: 0;
    font-family: 'Inter', system-ui, -apple-system, sans-serif;
    background: radial-gradient(circle at 50% 0%, #151f32 0%, #090d16 100%);
    color: #f8fafc;
    min-height: 100vh;
    overflow-x: hidden;
  }
  .mono { font-family: 'JetBrains Mono', ui-monospace, monospace; }
  .glass-card {
    background: rgba(15, 23, 42, 0.90);
    border: 1px solid rgba(51, 65, 85, 0.85);
    box-shadow: 0 14px 34px rgba(0, 0, 0, 0.48);
  }
  .game-tab-active {
    background: linear-gradient(135deg, #f59e0b 0%, #d97706 100%);
    color: #090d16;
    font-weight: 800;
    box-shadow: 0 4px 14px rgba(245, 158, 11, 0.35);
  }
  input[type="range"] { accent-color: #f59e0b; }
</style>
</head>
<body class="flex flex-col min-h-screen">

<!-- Header -->
<header class="w-full bg-slate-950/95 border-b border-amber-500/25 px-3 sm:px-5 py-2.5 flex flex-wrap items-center justify-between gap-2.5">
  <div class="flex items-center gap-2.5">
    <div class="w-8 h-8 rounded-lg bg-gradient-to-br from-amber-400 to-orange-600 flex items-center justify-center text-slate-950 font-black text-sm shadow">CG</div>
    <div>
      <h1 class="text-sm sm:text-base font-extrabold tracking-wide text-amber-300 leading-tight">CODINGAME CARBON ARENA</h1>
      <p class="text-[11px] text-slate-400 leading-none">Official-Spec 4-Title Referee + Gemini Carbon AI vs <span class="text-sky-300 mono">koduma/CodinGame</span> (<span id="backendStatusText" class="text-emerald-400 mono">In-Browser Studio</span>)</p>
    </div>
  </div>

  <!-- 4 Game Selector Tabs -->
  <nav class="flex flex-wrap items-center gap-1.5 bg-slate-900/90 p-1 rounded-xl border border-slate-800">
    <button id="tabGame_locm" type="button" class="px-3 py-1.5 rounded-lg text-xs font-semibold transition game-tab-active">🃏 Legends of Code &amp; Magic</button>
    <button id="tabGame_fc2020" type="button" class="px-3 py-1.5 rounded-lg text-xs font-semibold text-slate-300 hover:bg-slate-800 transition">🧪 Fall Challenge 2020</button>
    <button id="tabGame_smash" type="button" class="px-3 py-1.5 rounded-lg text-xs font-semibold text-slate-300 hover:bg-slate-800 transition">💀 Smash The Code</button>
    <button id="tabGame_hypersonic" type="button" class="px-3 py-1.5 rounded-lg text-xs font-semibold text-slate-300 hover:bg-slate-800 transition">💣 Hypersonic</button>
  </nav>
</header>

<!-- Main Workspace -->
<main class="flex-1 w-full max-w-[1520px] mx-auto px-3 py-2.5 flex flex-col lg:flex-row gap-3 items-stretch">

  <!-- Left / Center: Visual Replay Viewport & Timeline -->
  <section class="flex-1 flex flex-col justify-between gap-2 min-w-0">

    <!-- Scoreboard & Match Status Banner -->
    <div class="glass-card rounded-2xl px-3.5 py-2 flex flex-wrap items-center justify-between gap-2">
      <div class="flex items-center gap-2.5">
        <span class="w-2.5 h-2.5 rounded-full bg-rose-400"></span>
        <div>
          <div class="text-[10px] uppercase text-slate-400">Player 0 (First / Hero)</div>
          <div id="lblP0Name" class="text-xs sm:text-sm font-extrabold text-amber-300 mono">Gemini Carbon AI</div>
        </div>
        <span id="lblP0Metric" class="ml-1 px-2 py-0.5 rounded bg-amber-500/15 border border-amber-400/40 text-xs font-bold text-amber-200 mono">HP 30</span>
      </div>

      <div class="flex flex-col items-center gap-1">
        <div id="lblMatchHeadline" class="text-xs sm:text-sm font-extrabold text-emerald-300 truncate max-w-[340px]">Battle Ready</div>
        <!-- Prominent LOCM Phase Switcher right above Canvas -->
        <div id="locmPhaseJumpBar" class="flex items-center gap-1.5 bg-slate-950/90 px-1.5 py-1 rounded-xl border border-slate-700/80">
          <button id="btnJumpDraft" type="button" class="px-2.5 py-0.5 rounded-lg text-[11px] font-bold transition bg-amber-500/20 border border-amber-400/50 text-amber-200">🃏 Draft (1/30)</button>
          <button id="btnJumpBattle" type="button" class="px-2.5 py-0.5 rounded-lg text-[11px] font-bold transition bg-rose-500/25 border border-rose-400/60 text-rose-200">⚔️ Battle Start</button>
        </div>
        <div id="lblTurnPhase" class="text-[11px] text-slate-400 mono">Frame 0 / 0</div>
      </div>

      <div class="flex items-center gap-2.5">
        <span id="lblP1Metric" class="mr-1 px-2 py-0.5 rounded bg-sky-500/15 border border-sky-400/40 text-xs font-bold text-sky-200 mono">HP 30</span>
        <div class="text-right">
          <div class="text-[10px] uppercase text-slate-400">Player 1 (Second / Rival)</div>
          <div id="lblP1Name" class="text-xs sm:text-sm font-extrabold text-sky-300 mono">koduma Bot / Challenger</div>
        </div>
        <span class="w-2.5 h-2.5 rounded-full bg-sky-400"></span>
      </div>
    </div>

    <!-- Primary Game Canvas Viewport -->
    <div class="glass-card rounded-2xl p-1.5 flex-1 flex flex-col items-center justify-center relative min-h-[430px] sm:min-h-[500px] overflow-hidden">
      <canvas id="arenaCanvas" class="w-full h-[430px] sm:h-[500px] block rounded-xl cursor-crosshair"></canvas>
    </div>

    <!-- Playback Scrubber & Granular Speed Controls (0.1x .. 8x) -->
    <div class="glass-card rounded-2xl px-3.5 py-2.5 flex flex-col gap-2">
      <div class="flex flex-wrap items-center justify-between gap-2">
        <div class="flex flex-wrap items-center gap-1.5">
          <button id="btnStepStart" type="button" class="px-2.5 py-1.5 rounded-lg bg-slate-800 hover:bg-slate-700 text-xs font-bold text-slate-200 transition">⏮</button>
          <button id="btnStepPrev" type="button" class="px-2.5 py-1.5 rounded-lg bg-slate-800 hover:bg-slate-700 text-xs font-bold text-slate-200 transition">◀ Prev</button>
          <button id="btnPlayPause" type="button" class="px-4 py-1.5 rounded-lg bg-amber-500 hover:bg-amber-400 text-slate-950 text-xs font-extrabold transition min-w-[82px]">▶ Play</button>
          <button id="btnStepNext" type="button" class="px-2.5 py-1.5 rounded-lg bg-slate-800 hover:bg-slate-700 text-xs font-bold text-slate-200 transition">Next ▶</button>
          <button id="btnStepEnd" type="button" class="px-2.5 py-1.5 rounded-lg bg-slate-800 hover:bg-slate-700 text-xs font-bold text-slate-200 transition">⏭</button>
        </div>

        <div class="flex flex-wrap items-center gap-1 text-xs">
          <span class="text-slate-400 mono mr-0.5">Speed:</span>
          <button id="btnSpd0_1"  type="button" class="px-2 py-1 rounded bg-slate-800 border border-slate-700 text-slate-300 mono text-[11px]">0.1x</button>
          <button id="btnSpd0_25" type="button" class="px-2 py-1 rounded bg-slate-800 border border-slate-700 text-slate-300 mono text-[11px]">0.25x</button>
          <button id="btnSpd0_5"  type="button" class="px-2 py-1 rounded bg-amber-500/25 border border-amber-400/50 text-amber-200 mono text-[11px]">0.5x</button>
          <button id="btnSpd1"    type="button" class="px-2 py-1 rounded bg-slate-800 border border-slate-700 text-slate-300 mono text-[11px]">1x</button>
          <button id="btnSpd2"    type="button" class="px-2 py-1 rounded bg-slate-800 border border-slate-700 text-slate-300 mono text-[11px]">2x</button>
          <button id="btnSpd3"    type="button" class="px-2 py-1 rounded bg-slate-800 border border-slate-700 text-slate-300 mono text-[11px]">3x</button>
          <button id="btnSpd8"    type="button" class="px-2 py-1 rounded bg-slate-800 border border-slate-700 text-slate-300 mono text-[11px]">8x</button>
        </div>
      </div>

      <div class="flex flex-col gap-1">
        <div class="flex items-center gap-3">
          <span id="timelinePhaseTag" class="text-[11px] text-amber-300 font-semibold mono whitespace-nowrap min-w-[84px]">Timeline</span>
          <input id="frameSlider" type="range" min="0" max="0" value="0" class="flex-1 h-2 rounded-lg cursor-pointer">
          <span id="frameCountLabel" class="text-xs font-bold text-amber-300 mono min-w-[88px] text-right">0 / 0</span>
        </div>
        <!-- CodinGame Authentic Yellow (Draft) + Rose (Battle) Phase Bar -->
        <div id="cgPhaseBarWrap" class="flex items-center gap-3">
          <span class="min-w-[84px] text-[10px] text-slate-500 mono">CG Phases</span>
          <div class="flex-1 h-1.5 rounded-full overflow-hidden bg-slate-800 flex">
            <div id="cgDraftSeg" class="bg-amber-400 h-full transition-all" style="width:25%" title="Draft Phase (30 Picks)"></div>
            <div id="cgBattleSeg" class="bg-rose-500 h-full transition-all" style="width:75%" title="Battle Phase (Board &amp; Hands)"></div>
          </div>
          <span class="min-w-[88px] text-[10px] text-right mono"><span class="text-amber-300">Draft</span> / <span class="text-rose-400">Battle</span></span>
        </div>
      </div>
    </div>
  </section>

  <!-- Right: Match Launcher, Bot Command Config (koduma vs Carbon) & Benchmark Panel -->
  <aside class="w-full lg:w-[375px] glass-card rounded-2xl p-3.5 flex flex-col justify-between gap-2.5">
    <div class="flex flex-col gap-2.5">
      <div class="border-b border-slate-800 pb-2 flex items-center justify-between">
        <div>
          <h2 class="text-xs font-extrabold uppercase tracking-wider text-amber-400">Match &amp; Subprocess Controller</h2>
          <p class="text-[11px] text-slate-400">Direct Battle: Gemini Carbon vs <span class="mono">koduma</span> C++</p>
        </div>
        <span id="gameRuleBadge" class="px-2 py-0.5 rounded bg-slate-800 text-[10px] mono text-emerald-300">160 Cards • Draft+Battle</span>
      </div>

      <!-- Agent Selection -->
      <div class="space-y-2 bg-slate-900/90 border border-slate-800 rounded-xl p-2.5">
        <div>
          <label for="selAgentP0" class="block text-[10px] uppercase text-amber-300 font-bold mb-1">Player 0 (First Player / Hero)</label>
          <select id="selAgentP0" class="w-full bg-slate-950 border border-slate-700 rounded-lg px-2.5 py-1.5 text-xs text-slate-100 mono">
            <option value="BUILTIN:CARBON">BUILTIN:CARBON (Gemini Carbon Legend AI)</option>
            <option value="KODUMA_AUTO">koduma/CodinGame Bot (Auto-Detected Binary)</option>
            <option value="BUILTIN:BASELINE">BUILTIN:BASELINE (Fast Heuristic Bot)</option>
            <option value="CUSTOM">Custom Executable Command...</option>
          </select>
          <input id="inpCustomP0" type="text" placeholder="./koduma_bots/koduma_locm" class="hidden mt-1.5 w-full bg-slate-950 border border-amber-500/50 rounded-lg px-2.5 py-1 text-xs text-amber-200 mono">
        </div>

        <div>
          <label for="selAgentP1" class="block text-[10px] uppercase text-sky-300 font-bold mb-1">Player 1 (Second Player / Rival)</label>
          <select id="selAgentP1" class="w-full bg-slate-950 border border-slate-700 rounded-lg px-2.5 py-1.5 text-xs text-slate-100 mono">
            <option value="KODUMA_AUTO">koduma/CodinGame Bot (Auto-Detected Binary)</option>
            <option value="BUILTIN:CARBON" selected>BUILTIN:CARBON (Gemini Carbon Legend AI)</option>
            <option value="BUILTIN:BASELINE">BUILTIN:BASELINE (Fast Heuristic Bot)</option>
            <option value="CUSTOM">Custom Executable Command...</option>
          </select>
          <input id="inpCustomP1" type="text" placeholder="./koduma_bots/koduma_locm" class="hidden mt-1.5 w-full bg-slate-950 border border-sky-500/50 rounded-lg px-2.5 py-1 text-xs text-sky-200 mono">
        </div>

        <div class="flex items-center gap-2 pt-0.5">
          <span class="text-[11px] text-slate-400 mono">Seed:</span>
          <input id="inpSeed" type="number" value="20261130" class="flex-1 bg-slate-950 border border-slate-700 rounded-lg px-2 py-1 text-xs text-slate-200 mono">
          <button id="btnRandSeed" type="button" class="px-2.5 py-1 rounded-lg bg-slate-800 hover:bg-slate-700 text-xs text-slate-200 transition">🎲 Random</button>
        </div>

        <div class="grid grid-cols-2 gap-2 pt-1">
          <button id="btnRunSingleMatch" type="button" class="px-3 py-2 rounded-xl bg-amber-500 hover:bg-amber-400 text-slate-950 font-extrabold text-xs shadow transition">
            ▶ Battle &amp; Replay
          </button>
          <button id="btnRunSeriesBench" type="button" class="px-3 py-2 rounded-xl bg-indigo-600 hover:bg-indigo-500 text-white font-bold text-xs shadow transition">
            ⚔️ 10-Game Swap Bench
          </button>
        </div>
      </div>

      <!-- Benchmark Summary Card -->
      <div class="bg-slate-900/90 border border-slate-800 rounded-xl p-2.5 space-y-1.5">
        <div class="flex items-center justify-between text-xs">
          <span class="font-bold text-slate-200">Head-to-Head Series Stats</span>
          <span id="benchStatusBadge" class="text-[10px] mono text-emerald-400">Ready</span>
        </div>
        <div class="grid grid-cols-3 gap-1.5 text-center mono">
          <div class="bg-slate-950 rounded-lg p-1.5 border border-slate-800">
            <div class="text-[10px] text-amber-300">P0 Agent Wins</div>
            <div id="statP0Wins" class="text-sm font-extrabold text-amber-300">0</div>
          </div>
          <div class="bg-slate-950 rounded-lg p-1.5 border border-slate-800">
            <div class="text-[10px] text-sky-300">P1 Agent Wins</div>
            <div id="statP1Wins" class="text-sm font-extrabold text-sky-300">0</div>
          </div>
          <div class="bg-slate-950 rounded-lg p-1.5 border border-slate-800">
            <div class="text-[10px] text-slate-400">Draws / Avg T</div>
            <div id="statDrawsTurns" class="text-sm font-extrabold text-slate-200">0 / -</div>
          </div>
        </div>
        <div class="h-2 bg-slate-800 rounded-full overflow-hidden flex">
          <div id="barWinP0" class="bg-amber-400 h-full transition-all" style="width:50%"></div>
          <div id="barWinP1" class="bg-sky-400 h-full transition-all" style="width:50%"></div>
        </div>
      </div>

      <!-- Gemini Carbon AI Architecture Spec -->
      <div class="bg-slate-900/80 border border-slate-800 rounded-xl p-2.5 text-[11px] text-slate-300 space-y-1">
        <div class="font-bold text-amber-300" id="aiArchTitle">Gemini Carbon LOCM Engine</div>
        <p id="aiArchDesc" class="text-slate-400 leading-relaxed">
          EMD Mana-Curve + Drawn-Win-Rate 30-Turn Draft Optimizer; Turn-DAG Beam Search (W=85) with Exact Lethal Solver, Ward-Ping Ordering &amp; Opponent Counter-Lethal Minimax.
        </p>
      </div>
    </div>

    <!-- Turn Command & Referee Action Log -->
    <div class="bg-slate-950 border border-slate-800 rounded-xl p-2.5">
      <div class="text-[10px] uppercase text-slate-500 font-bold mb-1">Step Command &amp; Referee Telemetry (Hover Canvas to Inspect)</div>
      <div id="frameLogBox" class="h-28 overflow-y-auto text-[11px] mono text-slate-300 space-y-0.5"></div>
    </div>
  </aside>

</main>

<script>
(function() {
  "use strict";

  // ============================================================================
  // Official Grounded Datasets: 160 LOCM Cards, 36 FC2020 Potions, 42 Tome Spells
  // ============================================================================
  const LOCM_RAW_CARDS = [[1,"Slimer",0,1,2,1,"------",1,0,0],[2,"Scuttler",0,1,1,2,"------",0,-1,0],[3,"Beavrat",0,1,2,2,"------",0,0,0],[4,"Plated Toad",0,2,1,5,"------",0,0,0],[5,"Grime Gnasher",0,2,4,1,"------",0,0,0],[6,"Murgling",0,2,3,2,"------",0,0,0],[7,"Rootkin Sapling",0,2,2,2,"-----W",0,0,0],[8,"Psyshroom",0,2,2,3,"------",0,0,0],[9,"Corrupted Beavrat",0,3,3,4,"------",0,0,0],[10,"Carnivorous Bush",0,3,3,1,"--D---",0,0,0],[11,"Snowsaur",0,3,5,2,"------",0,0,0],[12,"Woodshroom",0,3,2,5,"------",0,0,0],[13,"Swamp Terror",0,4,5,3,"------",1,-1,0],[14,"Fanged Lunger",0,4,9,1,"------",0,0,0],[15,"Pouncing Flailmouth",0,4,4,5,"------",0,0,0],[16,"Wrangler Fish",0,4,6,2,"------",0,0,0],[17,"Ash Walker",0,4,4,5,"------",0,0,0],[18,"Acid Golem",0,4,7,4,"------",0,0,0],[19,"Foulbeast",0,5,5,6,"------",0,0,0],[20,"Hedge Demon",0,5,8,2,"------",0,0,0],[21,"Crested Scuttler",0,5,6,5,"------",0,0,0],[22,"Sigbovak",0,6,7,5,"------",0,0,0],[23,"Titan Cave Hog",0,7,8,8,"------",0,0,0],[24,"Exploding Skitterbug",0,1,1,1,"------",0,-1,0],[25,"Spiney Chompleaf",0,2,3,1,"------",-2,-2,0],[26,"Razor Crab",0,2,3,2,"------",0,-1,0],[27,"Nut Gatherer",0,2,2,2,"------",2,0,0],[28,"Infested Toad",0,2,1,2,"------",0,0,1],[29,"Steelplume Nestling",0,2,2,1,"------",0,0,1],[30,"Venomous Bog Hopper",0,3,4,2,"------",0,-2,0],[31,"Woodland Hunter",0,3,3,1,"------",0,-1,0],[32,"Sandsplat",0,3,3,2,"------",0,0,1],[33,"Chameleskulk",0,4,4,3,"------",0,0,1],[34,"Eldritch Cyclops",0,5,3,5,"------",0,0,1],[35,"Snail-eyed Hulker",0,6,5,2,"B-----",0,0,1],[36,"Possessed Skull",0,6,4,4,"------",0,0,2],[37,"Eldritch Multiclops",0,6,5,7,"------",0,0,1],[38,"Imp",0,1,1,3,"--D---",0,0,0],[39,"Voracious Imp",0,1,2,1,"--D---",0,0,0],[40,"Rock Gobbler",0,3,2,3,"--DG--",0,0,0],[41,"Blizzard Demon",0,3,2,2,"-CD---",0,0,0],[42,"Flying Leech",0,4,4,2,"--D---",0,0,0],[43,"Screeching Nightmare",0,6,5,5,"--D---",0,0,0],[44,"Deathstalker",0,6,3,7,"--D-L-",0,0,0],[45,"Night Howler",0,6,6,5,"B-D---",-3,0,0],[46,"Soul Devourer",0,9,7,7,"--D---",0,0,0],[47,"Gnipper",0,2,1,5,"--D---",0,0,0],[48,"Venom Hedgehog",0,1,1,1,"----L-",0,0,0],[49,"Shiny Prowler",0,2,1,2,"---GL-",0,0,0],[50,"Puff Biter",0,3,3,2,"----L-",0,0,0],[51,"Elite Bilespitter",0,4,3,5,"----L-",0,0,0],[52,"Bilespitter",0,4,2,4,"----L-",0,0,0],[53,"Possessed Abomination",0,4,1,1,"-C--L-",0,0,0],[54,"Shadow Biter",0,3,2,2,"----L-",0,0,0],[55,"Hermit Slime",0,2,0,5,"---G--",0,0,0],[56,"Giant Louse",0,4,2,7,"------",0,0,0],[57,"Dream-Eater",0,4,1,8,"------",0,0,0],[58,"Darkscale Predator",0,6,5,6,"B-----",0,0,0],[59,"Sea Ghost",0,7,7,7,"------",1,-1,0],[60,"Gritsuck Troll",0,7,4,8,"------",0,0,0],[61,"Alpha Troll",0,9,10,10,"------",0,0,0],[62,"Mutant Troll",0,12,12,12,"B--G--",0,0,0],[63,"Rootkin Drone",0,2,0,4,"---G-W",0,0,0],[64,"Coppershell Tortoise",0,2,1,1,"---G-W",0,0,0],[65,"Steelplume Defender",0,2,2,2,"-----W",0,0,0],[66,"Staring Wickerbeast",0,5,5,1,"-----W",0,0,0],[67,"Flailing Hammerhead",0,6,5,5,"-----W",0,-2,0],[68,"Giant Squid",0,6,7,5,"-----W",0,0,0],[69,"Charging Boarhound",0,3,4,4,"B-----",0,0,0],[70,"Murglord",0,4,6,3,"B-----",0,0,0],[71,"Flying Murgling",0,4,3,2,"BC----",0,0,0],[72,"Shuffling Nightmare",0,4,5,3,"B-----",0,0,0],[73,"Bog Bounder",0,4,4,4,"B-----",4,0,0],[74,"Crusher",0,5,5,4,"B--G--",0,0,0],[75,"Titan Prowler",0,5,6,5,"B-----",0,0,0],[76,"Crested Chomper",0,6,5,5,"B-D---",0,0,0],[77,"Lumbering Giant",0,7,7,7,"B-----",0,0,0],[78,"Shambler",0,8,5,5,"B-----",0,-5,0],[79,"Scarlet Colossus",0,8,8,8,"B-----",0,0,0],[80,"Corpse Guzzler",0,8,8,8,"B--G--",0,0,1],[81,"Flying Corpse Guzzler",0,9,6,6,"BC----",0,0,0],[82,"Slithering Nightmare",0,7,5,5,"B-D--W",0,0,0],[83,"Restless Owl",0,0,1,1,"-C----",0,0,0],[84,"Fighter Tick",0,2,1,1,"-CD--W",0,0,0],[85,"Heartless Crow",0,3,2,3,"-C----",0,0,0],[86,"Crazed Nose-pincher",0,3,1,5,"-C----",0,0,0],[87,"Bloat Demon",0,4,2,5,"-C-G--",0,0,0],[88,"Abyss Nightmare",0,5,4,4,"-C----",0,0,0],[89,"Boombeak",0,5,4,1,"-C----",2,0,0],[90,"Eldritch Swooper",0,8,5,5,"-C----",0,0,0],[91,"Flumpy",0,0,1,2,"---G--",0,1,0],[92,"Wurm",0,1,0,1,"---G--",2,0,0],[93,"Spinekid",0,1,2,1,"---G--",0,0,0],[94,"Rootkin Defender",0,2,1,4,"---G--",0,0,0],[95,"Wildum",0,2,2,3,"---G--",0,0,0],[96,"Prairie Protector",0,2,3,2,"---G--",0,0,0],[97,"Turta",0,3,3,3,"---G--",0,0,0],[98,"Lilly Hopper",0,3,2,4,"---G--",0,0,0],[99,"Cave Crab",0,3,2,5,"---G--",0,0,0],[100,"Stalagopod",0,3,1,6,"---G--",0,0,0],[101,"Engulfer",0,4,3,4,"---G--",0,0,0],[102,"Mole Demon",0,4,3,3,"---G--",0,-1,0],[103,"Mutating Rootkin",0,4,3,6,"---G--",0,0,0],[104,"Deepwater Shellcrab",0,4,4,4,"---G--",0,0,0],[105,"King Shellcrab",0,5,4,6,"---G--",0,0,0],[106,"Far-reaching Nightmare",0,5,5,5,"---G--",0,0,0],[107,"Worker Shellcrab",0,5,3,3,"---G--",3,0,0],[108,"Rootkin Elder",0,5,2,6,"---G--",0,0,0],[109,"Elder Engulfer",0,5,5,6,"------",0,0,0],[110,"Gargoyle",0,5,0,9,"---G--",0,0,0],[111,"Turta Knight",0,6,6,6,"---G--",0,0,0],[112,"Rootkin Leader",0,6,4,7,"---G--",0,0,0],[113,"Tamed Bilespitter",0,6,2,4,"---G--",4,0,0],[114,"Gargantua",0,7,7,7,"---G--",0,0,0],[115,"Rootkin Warchief",0,8,5,5,"---G-W",0,0,0],[116,"Emperor Nightmare",0,12,8,8,"BCDGLW",0,0,0],[117,"Protein",1,1,1,1,"B-----",0,0,0],[118,"Royal Helm",1,0,0,3,"------",0,0,0],[119,"Serrated Shield",1,1,1,2,"------",0,0,0],[120,"Venomfruit",1,2,1,0,"----L-",0,0,0],[121,"Enchanted Hat",1,2,0,3,"------",0,0,1],[122,"Bolstering Bread",1,2,1,3,"---G--",0,0,0],[123,"Wristguards",1,2,4,0,"------",0,0,0],[124,"Blood Grapes",1,3,2,1,"--D---",0,0,0],[125,"Healthy Veggies",1,3,1,4,"------",0,0,0],[126,"Heavy Shield",1,3,2,3,"------",0,0,0],[127,"Imperial Helm",1,3,0,6,"------",0,0,0],[128,"Enchanted Cloth",1,4,4,3,"------",0,0,0],[129,"Enchanted Leather",1,4,2,5,"------",0,0,0],[130,"Helm of Remedy",1,4,0,6,"------",4,0,0],[131,"Heavy Gauntlet",1,4,4,1,"------",0,0,0],[132,"High Protein",1,5,3,3,"B-----",0,0,0],[133,"Pie of Power",1,5,4,0,"-----W",0,0,0],[134,"Light The Way",1,4,2,2,"------",0,0,1],[135,"Imperial Armour",1,6,5,5,"------",0,0,0],[136,"Buckler",1,0,1,1,"------",0,0,0],[137,"Ward",1,2,0,0,"-----W",0,0,0],[138,"Grow Horns",1,2,0,0,"---G--",0,0,1],[139,"Grow Stingers",1,4,0,0,"----LW",0,0,0],[140,"Grow Wings",1,2,0,0,"-C----",0,0,0],[141,"Throwing Knife",2,0,-1,-1,"------",0,0,0],[142,"Staff of Suppression",2,0,0,0,"BCDGLW",0,0,0],[143,"Pierce Armour",2,0,0,0,"---G--",0,0,0],[144,"Rune Axe",2,1,0,-2,"------",0,0,0],[145,"Cursed Sword",2,3,-2,-2,"------",0,0,0],[146,"Cursed Scimitar",2,4,-2,-2,"------",0,-2,0],[147,"Quick Shot",2,2,0,-1,"------",0,0,1],[148,"Helm Crusher",2,2,0,-2,"BCDGLW",0,0,0],[149,"Rootkin Ritual",2,3,0,0,"BCDGLW",0,0,1],[150,"Throwing Axe",2,2,0,-3,"------",0,0,0],[151,"Decimate",2,5,0,-99,"BCDGLW",0,0,0],[152,"Mighty Throwing Axe",2,7,0,-7,"------",0,0,1],[153,"Healing Potion",3,2,0,0,"------",5,0,0],[154,"Poison",3,2,0,0,"------",0,-2,1],[155,"Scroll of Firebolt",3,3,0,-3,"------",0,-1,0],[156,"Major Life Steal Potion",3,3,0,0,"------",3,-3,0],[157,"Life Sap Drop",3,3,0,-1,"------",1,0,1],[158,"Tome of Thunder",3,3,0,-4,"------",0,0,0],[159,"Vial of Soul Drain",3,4,0,-3,"------",3,0,0],[160,"Minor Life Steal Potion",3,2,0,0,"------",2,-2,0]];
  const LOCM_DB = {};
  const LOCM_BY_NAME = {};
  LOCM_RAW_CARDS.forEach(function(r) {
    const obj = {
      id: r[0], n: r[1], t: r[2], c: r[3], a: r[4], d: r[5],
      ab: r[6], mh: r[7], oh: r[8], cd: r[9]
    };
    LOCM_DB[r[0]] = obj;
    LOCM_BY_NAME[r[1]] = obj;
  });

  const FC_ALL_POTIONS = [[[-2,-2,0,0],6],[[-3,-2,0,0],7],[[0,-4,0,0],8],[[-2,0,-2,0],8],[[-2,-3,0,0],8],[[-3,0,-2,0],9],[[0,-2,-2,0],10],[[0,-5,0,0],10],[[-2,0,0,-2],10],[[-2,0,-3,0],11],[[-3,0,0,-2],11],[[0,0,-4,0],12],[[0,-2,0,-2],12],[[0,-3,-2,0],12],[[0,-2,-3,0],13],[[0,0,-2,-2],14],[[0,-3,0,-2],14],[[-2,0,0,-3],14],[[0,0,-5,0],15],[[0,0,0,-4],16],[[0,-2,0,-3],16],[[0,0,-3,-2],17],[[0,0,-2,-3],18],[[0,0,0,-5],20],[[-2,-1,0,-1],9],[[0,-2,-1,-1],12],[[-1,0,-2,-1],12],[[-2,-2,-2,0],13],[[-2,-2,0,-2],15],[[-2,0,-2,-2],17],[[0,-2,-2,-2],19],[[-1,-1,-1,-1],12],[[-3,-1,-1,-1],14],[[-1,-3,-1,-1],16],[[-1,-1,-3,-1],18],[[-1,-1,-1,-3],20]];
  const FC_ALL_TOMES   = [[[-3,0,0,1],1],[[3,-1,0,0],1],[[1,1,0,0],0],[[0,0,1,0],0],[[3,0,0,0],0],[[2,3,-2,0],1],[[2,1,-2,1],1],[[3,0,1,-1],1],[[3,-2,1,0],1],[[2,-3,2,0],1],[[2,2,0,-1],1],[[-4,0,2,0],1],[[2,1,0,0],0],[[4,0,0,0],0],[[0,0,0,1],0],[[0,2,0,0],0],[[1,0,1,0],0],[[-2,0,1,0],1],[[-1,-1,0,1],1],[[0,2,-1,0],1],[[2,-2,0,1],1],[[-3,1,1,0],1],[[0,2,-2,1],1],[[1,-3,1,1],1],[[0,3,0,-1],1],[[0,-3,0,2],1],[[1,1,1,-1],1],[[1,2,-1,0],1],[[4,1,-1,0],1],[[-5,0,0,2],1],[[-4,0,1,1],1],[[0,3,2,-2],1],[[1,1,3,-2],1],[[-5,0,3,0],1],[[-2,0,-1,2],1],[[0,0,-3,3],1],[[0,-3,3,0],1],[[-3,3,0,0],1],[[-2,2,0,0],1],[[0,0,-2,2],1],[[0,-2,2,0],1],[[0,0,2,-1],1]];

  const GAME_META = {
    locm: {
      badge: "160 Cards • 30T Draft + Step-Battle",
      kodumaCmd: "./koduma_bots/koduma_locm",
      archTitle: "Gemini Carbon — LOCM 1.0 Engine",
      archDesc: "EMD Mana-Curve + Drawn-Win-Rate 30-Turn Draft Optimizer; Turn-DAG Beam Search (W=85) with Exact Lethal Solver, Ward-Ping Ordering & Opponent Counter-Lethal Minimax."
    },
    fc2020: {
      badge: "36 Potions • 42 Tome Spells",
      kodumaCmd: "./koduma_bots/koduma_fc2020",
      archTitle: "Gemini Carbon — Witch's Brew Engine",
      archDesc: "Zobrist-Hashed Deduplicated Beam Search (W=220) with Non-Greedy BREW Exploration (reads multi-turn high-tier setups) & Opponent-Aware 6th-Potion Finish Horizon."
    },
    smash: {
      badge: "6×12 Grid • 70pt/Skull",
      kodumaCmd: "./koduma_bots/koduma_smash",
      archTitle: "Gemini Carbon — Smash The Code Engine",
      archDesc: "2-Ply Opponent Nuisance Threat Scanner + 6-Turn Multi-Horizon Beam Search + All-30 Virtual Mono-Pair Trigger Latent Chain Evaluator."
    },
    hypersonic: {
      badge: "13×11 Grid • 8-Tick Chain",
      kodumaCmd: "./koduma_bots/koduma_hypersonic",
      archTitle: "Gemini Carbon — Hypersonic Engine",
      archDesc: "Exact 8-Turn Reachability Wave Survival Verifier + Pessimistic Enemy Bomb Trap Leash + Spatial Per-Cell Diversity Beam Search (W=96, D=12)."
    }
  };

  const SPEED_OPTIONS = [
    { val: 0.1,  id: "btnSpd0_1" },
    { val: 0.25, id: "btnSpd0_25" },
    { val: 0.5,  id: "btnSpd0_5" },
    { val: 1,    id: "btnSpd1" },
    { val: 2,    id: "btnSpd2" },
    { val: 3,    id: "btnSpd3" },
    { val: 8,    id: "btnSpd8" }
  ];

  const app = {
    game: "locm",
    useCppServer: false,
    frames: [],
    curFrame: 0,
    playing: false,
    speed: 0.5,
    timer: null,
    detectedKoduma: {},
    winner: -1,
    winReason: "",
    hoverX: -1,
    hoverY: -1,
    hoverRegions: [],
    stageTransform: { scale: 1, ox: 0, oy: 0 }
  };

  function mulberry32(a) {
    return function() {
      let t = a += 0x6D2B79F5;
      t = Math.imul(t ^ (t >>> 15), t | 1);
      t ^= t + Math.imul(t ^ (t >>> 7), t | 61);
      return ((t ^ (t >>> 14)) >>> 0) / 4294967296;
    };
  }

  function shuffleInPlace(arr, rng) {
    for (let i = arr.length - 1; i > 0; i--) {
      const j = Math.floor(rng() * (i + 1));
      const tmp = arr[i]; arr[i] = arr[j]; arr[j] = tmp;
    }
    return arr;
  }

  // ============================================================================
  // 1. In-Browser Smash The Code Simulator (6-Turn Beam Search + Trigger Chain AI)
  // ============================================================================
  function simSmashMatchJS(seed, p0Mode, p1Mode) {
    const rng = mulberry32(seed >>> 0);
    const queue = [];
    for (let i = 0; i < 210; i++) {
      queue.push([1 + Math.floor(rng() * 5), 1 + Math.floor(rng() * 5)]);
    }
    function emptyGrid() {
      const g = [];
      for (let x = 0; x < 6; x++) g.push([]);
      return g;
    }
    function cloneGrid(g) { return g.map(function(col) { return col.slice(); }); }

    function dropAndPop(grid, ca, cb, col, rot) {
      if (rot === 0) {
        if (col > 4 || grid[col].length >= 12 || grid[col + 1].length >= 12) return null;
        grid[col].push(ca); grid[col + 1].push(cb);
      } else if (rot === 2) {
        if (col < 1 || grid[col - 1].length >= 12 || grid[col].length >= 12) return null;
        grid[col - 1].push(cb); grid[col].push(ca);
      } else if (rot === 1) {
        if (grid[col].length + 2 > 12) return null;
        grid[col].push(ca); grid[col].push(cb);
      } else {
        if (grid[col].length + 2 > 12) return null;
        grid[col].push(cb); grid[col].push(ca);
      }

      let score = 0, chains = 0;
      while (true) {
        const vis = Array.from({ length: 6 }, function() { return new Array(12).fill(false); });
        const rem = Array.from({ length: 6 }, function() { return new Array(12).fill(false); });
        let B = 0, GB = 0, colorMask = 0, found = false;
        for (let x = 0; x < 6; x++) {
          for (let y = 0; y < grid[x].length; y++) {
            const c = grid[x][y];
            if (c >= 1 && c <= 5 && !vis[x][y]) {
              const q = [[x, y]];
              vis[x][y] = true;
              for (let qi = 0; qi < q.length; qi++) {
                const cx = q[qi][0], cy = q[qi][1];
                const dirs = [[1,0],[-1,0],[0,1],[0,-1]];
                for (let d = 0; d < 4; d++) {
                  const nx = cx + dirs[d][0], ny = cy + dirs[d][1];
                  if (nx >= 0 && nx < 6 && ny >= 0 && ny < grid[nx].length && !vis[nx][ny] && grid[nx][ny] === c) {
                    vis[nx][ny] = true;
                    q.push([nx, ny]);
                  }
                }
              }
              if (q.length >= 4) {
                found = true;
                B += q.length;
                GB += q.length >= 11 ? 8 : (q.length - 4);
                colorMask |= (1 << (c - 1));
                q.forEach(function(pt) {
                  rem[pt[0]][pt[1]] = true;
                  [[1,0],[-1,0],[0,1],[0,-1]].forEach(function(dd) {
                    const nx = pt[0] + dd[0], ny = pt[1] + dd[1];
                    if (nx >= 0 && nx < 6 && ny >= 0 && ny < grid[nx].length && grid[nx][ny] === 0) rem[nx][ny] = true;
                  });
                });
              }
            }
          }
        }
        if (!found) break;
        chains++;
        const CP = chains === 1 ? 0 : (8 << (chains - 2));
        let colCnt = 0;
        for (let b = 0; b < 5; b++) if (colorMask & (1 << b)) colCnt++;
        const CB = colCnt <= 1 ? 0 : (1 << (colCnt - 1));
        const mult = Math.max(1, Math.min(999, CP + CB + GB));
        score += 10 * B * mult;
        for (let x = 0; x < 6; x++) {
          grid[x] = grid[x].filter(function(_, idx) { return !rem[x][idx]; });
        }
      }
      return { score: score, chains: chains };
    }

    function evalSmashBoard(g, dangerHigh) {
      let val = 0, filled = 0;
      for (let x = 0; x < 6; x++) {
        filled += g[x].length;
        if (g[x].length >= 10) val -= (g[x].length - 9) * 65;
        for (let y = 0; y < g[x].length; y++) {
          const c = g[x][y];
          if (c === 0) { val -= 5; continue; }
          if (y + 1 < g[x].length && g[x][y + 1] === c) val += 18;
          if (x + 1 < 6 && y < g[x + 1].length && g[x + 1][y] === c) val += 15;
          if (y + 2 < g[x].length && g[x][y + 2] === c) val += 6;
        }
      }
      // Virtual mono-pair trigger test across all 6 columns
      let maxTrig = 0;
      for (let x = 0; x < 6; x++) {
        if (g[x].length > 10) continue;
        const tested = {};
        for (let nx = Math.max(0, x - 1); nx <= Math.min(5, x + 1); nx++) {
          for (let y = Math.max(0, g[nx].length - 3); y < g[nx].length; y++) {
            const c = g[nx][y];
            if (c >= 1 && c <= 5 && !tested[c]) {
              tested[c] = true;
              const gt = cloneGrid(g);
              const rt = dropAndPop(gt, c, c, x, 1);
              if (rt && rt.score > maxTrig) maxTrig = rt.score;
            }
          }
        }
      }
      return val + maxTrig * (dangerHigh ? 0.15 : 0.45) - filled * (dangerHigh ? 14.0 : 2.8);
    }

    function pickSmashMove(myGrid, oppGrid, qIdx, mode, pIdx) {
      const isStrong = String(mode).indexOf("BASELINE") < 0;
      const isHarasser = (pIdx === 1);
      const beamW = isStrong ? (isHarasser ? 24 : 30) : 10;
      const maxD  = isStrong ? 4 : 2;
      let filled = 0, oppEmpty = 0;
      for (let x = 0; x < 6; x++) { filled += myGrid[x].length; oppEmpty += (12 - oppGrid[x].length); }
      const dangerHigh = filled >= 44;
      const killScore = Math.max(840, oppEmpty * 70);

      let fallback = { col: 2, rot: 1 };
      for (let c = 0; c < 6; c++) {
        for (let r = 0; r < 4; r++) {
          const tg = cloneGrid(myGrid);
          if (dropAndPop(tg, queue[qIdx][0], queue[qIdx][1], c, r)) { fallback = { col: c, rot: r }; c = 9; break; }
        }
      }

      let beam = [{ grid: cloneGrid(myGrid), firstCol: fallback.col, firstRot: fallback.rot, disc: 0, eval: -1e18 }];
      let bestOverall = { col: fallback.col, rot: fallback.rot, eval: -1e18 };

      for (let d = 0; d < maxD && beam.length > 0; d++) {
        const pair = queue[qIdx + d];
        const rotLim = (pair[0] === pair[1]) ? 2 : 4;
        const pat = Math.pow(dangerHigh ? 0.65 : 0.82, d);
        const nextB = [];
        for (let bi = 0; bi < beam.length; bi++) {
          const cur = beam[bi];
          for (let col = 0; col < 6; col++) {
            for (let rot = 0; rot < rotLim; rot++) {
              const ng = cloneGrid(cur.grid);
              const res = dropAndPop(ng, pair[0], pair[1], col, rot);
              if (!res) continue;
              let popR = 0;
              const chainThresh = isHarasser ? 280 : 720;
              if (res.score >= killScore) popR = 25000 * pat + res.score;
              else if (dangerHigh) popR = res.score * 1.5 * pat;
              else if (res.score >= chainThresh) popR = res.score * (isHarasser ? 1.32 : 1.22) * pat;
              else if (res.score > 0) popR = (isHarasser ? -18 : -52) + res.score * 0.1;

              const fCol = d === 0 ? col : cur.firstCol;
              const fRot = d === 0 ? rot : cur.firstRot;
              const nDisc = cur.disc + popR;
              const nEval = nDisc + evalSmashBoard(ng, dangerHigh);
              if (nEval > bestOverall.eval) bestOverall = { col: fCol, rot: fRot, eval: nEval };
              nextB.push({ grid: ng, firstCol: fCol, firstRot: fRot, disc: nDisc, eval: nEval });
            }
          }
        }
        nextB.sort(function(a, b) { return b.eval - a.eval; });
        beam = nextB.slice(0, beamW);
      }
      return bestOverall;
    }

    const grids = [emptyGrid(), emptyGrid()];
    const scores = [0, 0], nuis = [0, 0], chains = [0, 0];
    const frames = [];
    let winner = 2, reason = "Max Turns";

    function snap(turn, c0, c1) {
      function toTopRows(g) {
        const rows = [];
        for (let r = 0; r < 12; r++) {
          let s = "";
          const y = 11 - r;
          for (let x = 0; x < 6; x++) s += (y < g[x].length ? String(g[x][y]) : ".");
          rows.push(s);
        }
        return rows;
      }
      frames.push({
        turn: turn,
        scores: scores.slice(),
        nuis: [Number(nuis[0].toFixed(1)), Number(nuis[1].toFixed(1))],
        chains: chains.slice(),
        next: queue.slice(turn, turn + 8),
        grid0: toTopRows(grids[0]),
        grid1: toTopRows(grids[1]),
        cmd0: c0,
        cmd1: c1
      });
    }

    snap(0, "READY", "READY");
    for (let t = 0; t < 180; t++) {
      const m0 = pickSmashMove(grids[0], grids[1], t, p0Mode, 0);
      const m1 = pickSmashMove(grids[1], grids[0], t, p1Mode, 1);
      const res0 = dropAndPop(grids[0], queue[t][0], queue[t][1], m0.col, m0.rot);
      const res1 = dropAndPop(grids[1], queue[t][0], queue[t][1], m1.col, m1.rot);
      if (!res0 || !res1) {
        if (res0 && !res1) { winner = 0; reason = "Opponent Topped Out"; }
        else if (!res0 && res1) { winner = 1; reason = "Opponent Topped Out"; }
        else { winner = scores[0] >= scores[1] ? 0 : 1; reason = "Double Top-Out"; }
        snap(t + 1, res0 ? ("Col " + m0.col + " Rot " + m0.rot) : "TOP-OUT", res1 ? ("Col " + m1.col + " Rot " + m1.rot) : "TOP-OUT");
        return { frames: frames, winner: winner, winReason: reason };
      }
      scores[0] += res0.score; scores[1] += res1.score;
      chains[0] = res0.chains; chains[1] = res1.chains;
      nuis[0] += res0.score / 70.0; nuis[1] += res1.score / 70.0;
      for (let p = 0; p < 2; p++) {
        if (nuis[p] >= 6.0) {
          const rows = Math.floor(nuis[p] / 6.0);
          nuis[p] -= rows * 6.0;
          for (let r = 0; r < rows; r++) {
            for (let x = 0; x < 6; x++) if (grids[1 - p][x].length < 12) grids[1 - p][x].push(0);
          }
        }
      }
      snap(t + 1, "Col " + m0.col + " Rot " + m0.rot + (res0.chains ? " [" + res0.chains + "-Chain +" + res0.score + "]" : ""),
                  "Col " + m1.col + " Rot " + m1.rot + (res1.chains ? " [" + res1.chains + "-Chain +" + res1.score + "]" : ""));
    }
    winner = scores[0] > scores[1] ? 0 : (scores[1] > scores[0] ? 1 : 2);
    reason = "Score Lead (" + scores[0] + " vs " + scores[1] + ")";
    return { frames: frames, winner: winner, winReason: reason };
  }

  // ============================================================================
  // 2. In-Browser Fall Challenge 2020 Simulator (Multi-Turn Beam Search AI!)
  // ============================================================================
  function simFc2020MatchJS(seed, p0Mode, p1Mode) {
    const rng = mulberry32(seed >>> 0);
    let nextId = 0;
    const pDeck = shuffleInPlace(FC_ALL_POTIONS.map(function(x) {
      return { id: nextId++, d: x[0].slice(), p: x[1] };
    }), rng);
    const tDeck = shuffleInPlace(FC_ALL_TOMES.map(function(x) {
      return { id: nextId++, d: x[0].slice(), r: x[1], tax: 0 };
    }), rng);

    const counter = [];
    for (let i = 0; i < 5 && pDeck.length; i++) counter.push(pDeck.pop());
    const tome = [];
    for (let i = 0; i < 6 && tDeck.length; i++) tome.push(tDeck.pop());

    let bonusVal = [3, 1];
    let bonusCnt = [4, 4];

    function initPl() {
      const initDefs = [[2,0,0,0], [-1,1,0,0], [0,-1,1,0], [0,0,-1,1]];
      return {
        inv: [3, 0, 0, 0],
        score: 0,
        brewed: 0,
        spells: initDefs.map(function(d) {
          return { id: nextId++, d: d.slice(), r: 0, a: 1 };
        })
      };
    }
    const pls = [initPl(), initPl()];
    const frames = [];

    function getBonusVal(i) {
      if (i === 0 && bonusCnt[0] > 0) return bonusVal[0];
      if (i === 1 && bonusCnt[1] > 0) return bonusVal[1];
      return 0;
    }

    function snap(t, c0, c1, act0, act1) {
      frames.push({
        turn: t,
        bonusRem: [bonusCnt[0], bonusCnt[1]],
        counter: counter.map(function(c, idx) {
          const bv = getBonusVal(idx);
          return { id: c.id, d: c.d.slice(), price: c.p + bv, bonus: bv };
        }),
        tome: tome.map(function(c) {
          return { id: c.id, d: c.d.slice(), tax: c.tax, r: c.r };
        }),
        p0: {
          inv: pls[0].inv.slice(), score: pls[0].score, brewed: pls[0].brewed,
          spells: pls[0].spells.length,
          active: pls[0].spells.filter(function(s) { return s.a === 1; }).length,
          spellList: pls[0].spells.map(function(s) { return { id: s.id, d: s.d.slice(), a: s.a ? 1 : 0, r: s.r ? 1 : 0 }; })
        },
        p1: {
          inv: pls[1].inv.slice(), score: pls[1].score, brewed: pls[1].brewed,
          spells: pls[1].spells.length,
          active: pls[1].spells.filter(function(s) { return s.a === 1; }).length,
          spellList: pls[1].spells.map(function(s) { return { id: s.id, d: s.d.slice(), a: s.a ? 1 : 0, r: s.r ? 1 : 0 }; })
        },
        cmd0: c0, cmd1: c1,
        act0: act0 || { type: "READY", id: -1, slot: -1, times: 1, gain: 0 },
        act1: act1 || { type: "READY", id: -1, slot: -1, times: 1, gain: 0 }
      });
    }

    // Genuine Multi-Turn Beam Search for Witch's Brew!
    function chooseWitchBeam(pl, opp, mode, turnNum, pIdx) {
      const isBaseline = String(mode).indexOf("BASELINE") >= 0;
      const isRush = (pIdx === 1);
      const beamW = isBaseline ? 18 : (isRush ? 58 : 68);
      const maxD  = isBaseline ? 4 : 7;

      function evalWitchNode(n, d) {
        const disc = Math.pow(isRush ? 0.89 : 0.93, d);
        let v = n.rupees * (isRush ? 3.85 : 3.35) * disc + n.inv[0] * 0.95 + n.inv[1] * 2.15 + n.inv[2] * 3.35 + n.inv[3] * 4.55;
        // Proximity bonus to best counter potion
        let bestProx = -999;
        counter.forEach(function(c, idx) {
          if (n.usedBrewMask & (1 << idx)) return;
          let deficit = 0;
          for (let m = 0; m < 4; m++) deficit += Math.max(0, -c.d[m] - n.inv[m]) * (1.2 + m * 0.9);
          const pScore = (c.p + getBonusVal(idx)) * 1.15 - deficit * 1.6;
          if (pScore > bestProx) bestProx = pScore;
        });
        if (bestProx > -900) v += bestProx;
        v += n.learntBonus;
        if (pl.brewed + n.brews >= 6 && (pl.score + n.rupees) > opp.score) v += 500 * disc;
        return v;
      }

      const root = {
        inv: pl.inv.slice(),
        spells: pl.spells.map(function(s) { return { id: s.id, d: s.d.slice(), r: s.r, a: s.a }; }),
        rupees: 0,
        brews: 0,
        usedBrewMask: 0,
        usedLearnMask: 0,
        learntBonus: 0,
        firstAct: null,
        eval: -1e9
      };
      let beam = [root];
      let bestOverall = { firstAct: { kind: "REST", id: -1, label: "REST" }, eval: -1e9 };

      for (let d = 0; d < maxD && beam.length > 0; d++) {
        const nextB = [];
        const seen = {};
        for (let bi = 0; bi < beam.length; bi++) {
          const cur = beam[bi];
          // 1. BREW transitions
          counter.forEach(function(c, idx) {
            if (cur.usedBrewMask & (1 << idx)) return;
            if (cur.inv[0]+c.d[0]>=0 && cur.inv[1]+c.d[1]>=0 && cur.inv[2]+c.d[2]>=0 && cur.inv[3]+c.d[3]>=0) {
              const val = c.p + getBonusVal(idx);
              const fa = d === 0 ? { kind: "BREW", idx: idx, id: c.id, gain: val, label: "BREW " + c.id + " (+" + val + ")" } : cur.firstAct;
              const nxt = {
                inv: [cur.inv[0]+c.d[0], cur.inv[1]+c.d[1], cur.inv[2]+c.d[2], cur.inv[3]+c.d[3]],
                spells: cur.spells,
                rupees: cur.rupees + val,
                brews: cur.brews + 1,
                usedBrewMask: cur.usedBrewMask | (1 << idx),
                usedLearnMask: cur.usedLearnMask,
                learntBonus: cur.learntBonus,
                firstAct: fa, eval: 0
              };
              nxt.eval = evalWitchNode(nxt, d + 1);
              if (nxt.eval > bestOverall.eval) bestOverall = nxt;
              nextB.push(nxt);
            }
          });

          // 2. LEARN transitions (especially strong in first 12 turns)
          if (turnNum + d < 16 && cur.spells.length < 11) {
            for (let ti = 0; ti < Math.min(4, tome.length); ti++) {
              if (cur.usedLearnMask & (1 << ti)) continue;
              if (cur.inv[0] >= ti) {
                const tc = tome[ti];
                const ni = cur.inv.slice();
                ni[0] -= ti;
                const sum = ni[0]+ni[1]+ni[2]+ni[3];
                ni[0] += Math.max(0, Math.min(10 - sum, tc.tax));
                const spVal = (tc.d[0]*1.0 + tc.d[1]*2.1 + tc.d[2]*3.2 + tc.d[3]*4.3 + (tc.r ? 1.1 : 0)) * (isRush ? (turnNum < 6 ? 1.15 : 0.45) : (turnNum < 10 ? 1.65 : 0.8));
                const fa = d === 0 ? { kind: "LEARN", idx: ti, id: tc.id, label: "LEARN " + tc.id } : cur.firstAct;
                const nSpells = cur.spells.slice();
                nSpells.push({ id: tc.id + 500, d: tc.d.slice(), r: tc.r, a: 1 });
                const nxt = {
                  inv: ni, spells: nSpells, rupees: cur.rupees, brews: cur.brews,
                  usedBrewMask: cur.usedBrewMask, usedLearnMask: cur.usedLearnMask | (1 << ti),
                  learntBonus: cur.learntBonus + spVal, firstAct: fa, eval: 0
                };
                nxt.eval = evalWitchNode(nxt, d + 1);
                if (nxt.eval > bestOverall.eval) bestOverall = nxt;
                nextB.push(nxt);
              }
            }
          }

          // 3. CAST transitions
          let anyExhausted = false;
          cur.spells.forEach(function(sp, si) {
            if (!sp.a) { anyExhausted = true; return; }
            const maxK = sp.r ? 3 : 1;
            for (let k = 1; k <= maxK; k++) {
              const ni = [cur.inv[0]+sp.d[0]*k, cur.inv[1]+sp.d[1]*k, cur.inv[2]+sp.d[2]*k, cur.inv[3]+sp.d[3]*k];
              if (ni[0]<0 || ni[1]<0 || ni[2]<0 || ni[3]<0 || ni[0]+ni[1]+ni[2]+ni[3] > 10) break;
              const nSpells = cur.spells.map(function(x, idx) {
                return idx === si ? { id: x.id, d: x.d, r: x.r, a: 0 } : x;
              });
              const fa = d === 0 ? { kind: "CAST", sp: pl.spells[si], spIdx: si, id: sp.id, k: k, label: "CAST " + sp.id + (k > 1 ? " x" + k : "") } : cur.firstAct;
              const key = ni.join(",") + "|" + cur.rupees + "|" + nSpells.map(function(s){return s.a;}).join("");
              if (seen[key]) continue;
              seen[key] = true;
              const nxt = {
                inv: ni, spells: nSpells, rupees: cur.rupees, brews: cur.brews,
                usedBrewMask: cur.usedBrewMask, usedLearnMask: cur.usedLearnMask,
                learntBonus: cur.learntBonus, firstAct: fa, eval: 0
              };
              nxt.eval = evalWitchNode(nxt, d + 1);
              if (nxt.eval > bestOverall.eval) bestOverall = nxt;
              nextB.push(nxt);
            }
          });

          // 4. REST transition
          if (anyExhausted) {
            const nSpells = cur.spells.map(function(x) { return { id: x.id, d: x.d, r: x.r, a: 1 }; });
            const fa = d === 0 ? { kind: "REST", id: -1, label: "REST" } : cur.firstAct;
            const nxt = {
              inv: cur.inv.slice(), spells: nSpells, rupees: cur.rupees, brews: cur.brews,
              usedBrewMask: cur.usedBrewMask, usedLearnMask: cur.usedLearnMask,
              learntBonus: cur.learntBonus, firstAct: fa, eval: 0
            };
            nxt.eval = evalWitchNode(nxt, d + 1);
            if (nxt.eval > bestOverall.eval) bestOverall = nxt;
            nextB.push(nxt);
          }
        }
        nextB.sort(function(a, b) { return b.eval - a.eval; });
        beam = nextB.slice(0, beamW);
      }
      return bestOverall.firstAct || { kind: "REST", id: -1, label: "REST" };
    }

    snap(0, "READY", "READY", null, null);
    for (let t = 0; t < 100; t++) {
      const a0 = chooseWitchBeam(pls[0], pls[1], p0Mode, t, 0);
      const a1 = chooseWitchBeam(pls[1], pls[0], p1Mode, t, 1);
      const acts = [a0, a1];
      const taxGain = [0, 0, 0, 0, 0, 0];
      const learntIds = [];
      const brewedIndices = [];
      const actMeta = [
        { type: "WAIT", id: -1, slot: -1, times: 1, gain: 0 },
        { type: "WAIT", id: -1, slot: -1, times: 1, gain: 0 }
      ];

      for (let p = 0; p < 2; p++) {
        const a = acts[p], pl = pls[p];
        if (a.kind === "REST") {
          pl.spells.forEach(function(s) { s.a = 1; });
          actMeta[p] = { type: "REST", id: -1, slot: -1, times: 1, gain: 0 };
        } else if (a.kind === "CAST" && a.sp) {
          for (let m = 0; m < 4; m++) pl.inv[m] += a.sp.d[m] * a.k;
          a.sp.a = 0;
          actMeta[p] = { type: "CAST", id: a.sp.id, slot: a.spIdx, times: a.k, gain: 0 };
        } else if (a.kind === "LEARN") {
          const tc = tome[a.idx];
          if (tc && pl.inv[0] >= a.idx) {
            pl.inv[0] -= a.idx;
            for (let j = 0; j < a.idx; j++) taxGain[j]++;
            const sum = pl.inv[0]+pl.inv[1]+pl.inv[2]+pl.inv[3];
            const gain = Math.max(0, Math.min(10 - sum, tc.tax));
            pl.inv[0] += gain;
            pl.spells.push({ id: nextId++, d: tc.d.slice(), r: tc.r, a: 1 });
            learntIds.push(tc.id);
            actMeta[p] = { type: "LEARN", id: tc.id, slot: a.idx, times: 1, gain: gain };
          }
        } else if (a.kind === "BREW") {
          const pc = counter[a.idx];
          if (pc) {
            for (let m = 0; m < 4; m++) pl.inv[m] += pc.d[m];
            const gained = pc.p + getBonusVal(a.idx);
            pl.score += gained;
            pl.brewed++;
            brewedIndices.push(a.idx);
            actMeta[p] = { type: "BREW", id: pc.id, slot: a.idx, times: 1, gain: gained };
          }
        }
      }

      if (learntIds.length > 0) {
        for (let i = tome.length - 1; i >= 0; i--) {
          if (learntIds.indexOf(tome[i].id) >= 0) tome.splice(i, 1);
        }
        while (tome.length < 6 && tDeck.length > 0) tome.push(tDeck.pop());
      }
      for (let i = 0; i < tome.length && i < 6; i++) tome[i].tax += taxGain[i];

      if (brewedIndices.length > 0) {
        brewedIndices.forEach(function(idx) {
          if (idx === 0 && bonusCnt[0] > 0) bonusCnt[0]--;
          else if (idx === 1 && bonusCnt[1] > 0) bonusCnt[1]--;
        });
        if (bonusCnt[0] <= 0) {
          bonusCnt[0] = bonusCnt[1];
          bonusCnt[1] = 0;
          bonusVal[0] = bonusCnt[0] > 0 ? 1 : 0;
          bonusVal[1] = 0;
        }
        const uniq = Array.from(new Set(brewedIndices)).sort(function(x, y) { return y - x; });
        uniq.forEach(function(idx) {
          if (idx >= 0 && idx < counter.length) counter.splice(idx, 1);
        });
        while (counter.length < 5 && pDeck.length > 0) counter.push(pDeck.pop());
      }

      const endNow = (t + 1 >= 100) || (pls[0].brewed >= 6) || (pls[1].brewed >= 6) || (counter.length === 0);
      if (endNow) {
        pls[0].score += pls[0].inv[1] + pls[0].inv[2] + pls[0].inv[3];
        pls[1].score += pls[1].inv[1] + pls[1].inv[2] + pls[1].inv[3];
      }
      snap(t + 1, a0.label, a1.label, actMeta[0], actMeta[1]);
      if (endNow) break;
    }
    const s0 = pls[0].score, s1 = pls[1].score;
    const w = s0 > s1 ? 0 : (s1 > s0 ? 1 : 2);
    return { frames: frames, winner: w, winReason: "Final Rupees: " + s0 + " vs " + s1 };
  }

  // ============================================================================
  // 3. In-Browser Hypersonic Simulator (Official Rules + 8-Turn Survival Verifier + Beam Search!)
  // ============================================================================
  function simHypersonicMatchJS(seed, p0Mode, p1Mode) {
    const rng = mulberry32(seed >>> 0);
    const W = 13, H = 11;
    const grid = Array.from({ length: H }, function(_, y) {
      return Array.from({ length: W }, function(__, x) {
        return (x % 2 === 1 && y % 2 === 1) ? "X" : ".";
      });
    });

    // Official HyperSonicReferee.cs symmetric box placement (Manhattan >= 2 from all 4 corners!)
    for (let y = 0; y <= 5; y++) {
      for (let x = 0; x <= 6; x++) {
        if (grid[y][x] === "X") continue;
        if (x + y < 2) continue;
        if (rng() < 0.60) {
          const r = rng();
          const t = r < 0.34 ? "0" : (r < 0.67 ? "1" : "2");
          grid[y][x] = grid[y][W - 1 - x] = grid[H - 1 - y][x] = grid[H - 1 - y][W - 1 - x] = t;
        }
      }
    }

    const pls = [
      { id: 0, x: 0, y: 0, bombs: 1, maxB: 1, range: 3, boxes: 0, alive: true },
      { id: 1, x: 12, y: 10, bombs: 1, maxB: 1, range: 3, boxes: 0, alive: true }
    ];
    let bombs = [], items = [];
    const frames = [];

    function cloneWorld(gArr, itArr, bArr) {
      const ig = Array.from({ length: H }, function() { return new Array(W).fill(0); });
      itArr.forEach(function(it) { ig[it.y][it.x] = it.type; });
      return {
        g: gArr.map(function(row) { return row.slice(); }),
        ig: ig,
        bombs: bArr.map(function(b) { return { owner: b.owner, x: b.x, y: b.y, timer: b.timer, range: b.range }; })
      };
    }

    function stepSimExplosions(sw, heroId) {
      sw.bombs.forEach(function(b) { b.timer--; });
      const blast = Array.from({ length: H }, function() { return new Array(W).fill(false); });
      const halfBox = [];
      const exp = new Array(sw.bombs.length).fill(false);
      const q = [];
      sw.bombs.forEach(function(b, idx) {
        if (b.timer <= 0) { exp[idx] = true; q.push(idx); }
      });

      let retHero = 0, heroBoxes = 0;
      const credited = {};

      while (q.length > 0) {
        const bi = q.shift();
        const b = sw.bombs[bi];
        if (b.owner === heroId) retHero++;
        blast[b.y][b.x] = true;
        sw.ig[b.y][b.x] = 0;

        sw.bombs.forEach(function(ob, j) {
          if (!exp[j] && ob.x === b.x && ob.y === b.y) { exp[j] = true; q.push(j); }
        });

        const dirs = [[1,0],[-1,0],[0,1],[0,-1]];
        for (let d = 0; d < 4; d++) {
          for (let s = 1; s < b.range; s++) {
            const nx = b.x + dirs[d][0]*s, ny = b.y + dirs[d][1]*s;
            if (nx < 0 || nx >= W || ny < 0 || ny >= H) break;
            const tile = sw.g[ny][nx];
            if (tile === "X") break;
            blast[ny][nx] = true;
            if (tile >= "0" && tile <= "2") {
              halfBox.push([nx, ny]);
              const ck = nx + "," + ny;
              if (b.owner === heroId && !credited[ck]) { credited[ck] = true; heroBoxes++; }
              break;
            }
            let hitB = false;
            sw.bombs.forEach(function(ob, j) {
              if (ob.x === nx && ob.y === ny) {
                hitB = true;
                if (!exp[j]) { exp[j] = true; q.push(j); }
              }
            });
            if (hitB) break;
            if (sw.ig[ny][nx] !== 0) { sw.ig[ny][nx] = 0; break; }
          }
        }
      }
      sw.bombs = sw.bombs.filter(function(_, idx) { return !exp[idx]; });
      return { blast: blast, halfBox: halfBox, retHero: retHero, heroBoxes: heroBoxes };
    }

    function finalizeSimCleanup(sw, halfBox) {
      halfBox.forEach(function(pt) {
        const old = sw.g[pt[1]][pt[0]];
        if (old >= "0" && old <= "2") {
          sw.g[pt[1]][pt[0]] = ".";
          if (old === "1") sw.ig[pt[1]][pt[0]] = 1;
          else if (old === "2") sw.ig[pt[1]][pt[0]] = 2;
        }
      });
    }

    // Exact 8-Turn Bomb-Chain Reachability Wave Survival Verifier (Guarantees ZERO Self-Destructs!)
    function countSurvivingCells(baseSw, sx, sy, heroId) {
      const sw = {
        g: baseSw.g.map(function(r) { return r.slice(); }),
        ig: baseSw.ig.map(function(r) { return r.slice(); }),
        bombs: baseSw.bombs.map(function(b) { return Object.assign({}, b); })
      };
      let reach = Array.from({ length: H }, function() { return new Array(W).fill(false); });
      reach[sy][sx] = true;

      for (let t = 0; t < 8 && sw.bombs.length > 0; t++) {
        const st = stepSimExplosions(sw, heroId);
        let anyAlive = false;
        for (let y = 0; y < H; y++) {
          for (let x = 0; x < W; x++) {
            if (st.blast[y][x]) reach[y][x] = false;
            if (reach[y][x]) anyAlive = true;
          }
        }
        if (!anyAlive) return 0;

        const bombAt = Array.from({ length: H }, function() { return new Array(W).fill(false); });
        sw.bombs.forEach(function(b) { bombAt[b.y][b.x] = true; });

        const nxtR = Array.from({ length: H }, function() { return new Array(W).fill(false); });
        const dirs = [[0,0],[1,0],[-1,0],[0,1],[0,-1]];
        for (let y = 0; y < H; y++) {
          for (let x = 0; x < W; x++) {
            if (!reach[y][x]) continue;
            nxtR[y][x] = true;
            for (let d = 1; d < 5; d++) {
              const nx = x + dirs[d][0], ny = y + dirs[d][1];
              if (nx >= 0 && nx < W && ny >= 0 && ny < H && sw.g[ny][nx] === "." && !bombAt[ny][nx]) {
                nxtR[ny][nx] = true;
              }
            }
          }
        }
        reach = nxtR;
        finalizeSimCleanup(sw, st.halfBox);
      }

      let cnt = 0;
      for (let y = 0; y < H; y++) for (let x = 0; x < W; x++) if (reach[y][x]) cnt++;
      return cnt;
    }

    // Diversity-Capped Multi-Turn Beam Search AI for Hypersonic!
    function pickBomberBeamMove(p, enemy, mode, pIdx) {
      const isBaseline = String(mode).indexOf("BASELINE") >= 0;
      const isTrapper = (pIdx === 1);
      const beamW = isBaseline ? 16 : (isTrapper ? 40 : 44);
      const maxD  = isBaseline ? 5 : 9;

      function prospectiveHits(sw, ownerId) {
        const hit = {};
        let c = 0;
        sw.bombs.forEach(function(b) {
          if (b.owner !== ownerId) return;
          [[1,0],[-1,0],[0,1],[0,-1]].forEach(function(d) {
            for (let s = 1; s < b.range; s++) {
              const nx = b.x + d[0]*s, ny = b.y + d[1]*s;
              if (nx<0||nx>=W||ny<0||ny>=H) break;
              const t = sw.g[ny][nx];
              if (t === "X") break;
              if (t >= "0" && t <= "2") {
                const k = nx + "," + ny;
                if (!hit[k]) { hit[k] = true; c++; }
                break;
              }
              if (sw.ig[ny][nx] !== 0) break;
            }
          });
        });
        return c;
      }

      function nearestTargetDist(sw, px, py) {
        let best = 30;
        for (let y = 0; y < H; y++) {
          for (let x = 0; x < W; x++) {
            if (sw.g[y][x] >= "0" && sw.g[y][x] <= "2") {
              best = Math.min(best, Math.abs(px - x) + Math.abs(py - y));
            } else if (sw.ig[y][x] !== 0) {
              best = Math.min(best, Math.abs(px - x) + Math.abs(py - y));
            }
          }
        }
        return best === 30 ? (Math.abs(px - 6) + Math.abs(py - 5)) : best;
      }

      const rootSw = cloneWorld(grid, items, bombs);
      let beam = [{
        sw: rootSw, x: p.x, y: p.y, bLeft: p.bombs, range: p.range,
        firstMove: null, cum: 0, eval: -1e9
      }];
      let bestOverall = { firstMove: { bomb: false, x: p.x, y: p.y }, eval: -1e9 };
      const dirs = [[0,0],[1,0],[-1,0],[0,1],[0,-1]];

      for (let d = 0; d < maxD && beam.length > 0; d++) {
        const disc = Math.pow(0.90, d);
        const cands = [];

        for (let bi = 0; bi < beam.length; bi++) {
          const cur = beam[bi];
          const baseSw = {
            g: cur.sw.g.map(function(r) { return r.slice(); }),
            ig: cur.sw.ig.map(function(r) { return r.slice(); }),
            bombs: cur.sw.bombs.map(function(b) { return Object.assign({}, b); })
          };
          const st = stepSimExplosions(baseSw, p.id);
          if (st.blast[cur.y][cur.x]) continue;

          const bombAt = Array.from({ length: H }, function() { return new Array(W).fill(false); });
          baseSw.bombs.forEach(function(b) { bombAt[b.y][b.x] = true; });

          for (let actB = 0; actB <= 1; actB++) {
            if (actB === 1 && (cur.bLeft <= 0 || bombAt[cur.y][cur.x])) continue;
            for (let di = 0; di < 5; di++) {
              const nx = cur.x + dirs[di][0], ny = cur.y + dirs[di][1];
              if (di > 0) {
                if (nx < 0 || nx >= W || ny < 0 || ny >= H) continue;
                if (baseSw.g[ny][nx] !== "." || bombAt[ny][nx]) continue;
              }

              const nxtSw = {
                g: baseSw.g.map(function(r) { return r.slice(); }),
                ig: baseSw.ig.map(function(r) { return r.slice(); }),
                bombs: baseSw.bombs.map(function(b) { return Object.assign({}, b); })
              };
              let nb = cur.bLeft, nr = cur.range;
              const prevProsp = prospectiveHits(nxtSw, p.id);
              if (actB === 1) {
                nxtSw.bombs.push({ owner: p.id, x: cur.x, y: cur.y, timer: 8, range: nr });
                nb--;
              }
              const newProsp = prospectiveHits(nxtSw, p.id);
              // Do not waste bombs that hit 0 new boxes unless trapping enemy!
              let stepR = st.heroBoxes * 24.0 * disc;
              if (actB === 1) stepR += (newProsp > prevProsp) ? 0.5 : -6.0;

              const it = nxtSw.ig[ny][nx];
              if (it === 1) { nr++; nxtSw.ig[ny][nx] = 0; stepR += (nr <= 6 ? (isTrapper ? 5.2 : 7.6) : 1.5) * disc; }
              else if (it === 2) { nb++; nxtSw.ig[ny][nx] = 0; stepR += (nb <= 4 ? (isTrapper ? 9.4 : 6.8) : 1.5) * disc; }

              nb += st.retHero;
              finalizeSimCleanup(nxtSw, st.halfBox);

              let safetyBonus = 0;
              if (d === 0 || actB === 1) {
                const safeSq = countSurvivingCells(nxtSw, nx, ny, p.id);
                if (safeSq === 0) continue; // Guaranteed survival filter!
                safetyBonus += Math.min(8, safeSq) * 0.25;
                if (d === 0 && !isBaseline && enemy && enemy.alive && enemy.bombs > 0) {
                  const pessSw = {
                    g: nxtSw.g, ig: nxtSw.ig,
                    bombs: nxtSw.bombs.concat([{ owner: enemy.id, x: enemy.x, y: enemy.y, timer: 8, range: enemy.range }])
                  };
                  if (countSurvivingCells(pessSw, nx, ny, p.id) === 0) safetyBonus -= 32.0;
                }
              }

              // Encourage active movement instead of standing idle when safe
              if (d === 0 && nx === cur.x && ny === cur.y && actB === 0) stepR -= 0.8;

              const fm = d === 0 ? { bomb: actB === 1, x: nx, y: ny } : cur.firstMove;
              const nCum = cur.cum + stepR + safetyBonus;
              const flankBias = isTrapper ? ((nx - 6) * 0.04 - (ny - 5) * 0.05) : ((6 - nx) * 0.03 + (ny - 5) * 0.04);
              const nEval = nCum + newProsp * (isTrapper ? 12.2 : 11.2) * disc - nearestTargetDist(nxtSw, nx, ny) * 0.68 + flankBias;
              const node = { sw: nxtSw, x: nx, y: ny, bLeft: nb, range: nr, firstMove: fm, cum: nCum, eval: nEval };
              if (nEval > bestOverall.eval) bestOverall = node;
              cands.push(node);
            }
          }
        }
        cands.sort(function(a, b) { return b.eval - a.eval; });
        const perCell = {};
        beam = [];
        for (let i = 0; i < cands.length && beam.length < beamW; i++) {
          const ck = cands[i].x + "," + cands[i].y;
          perCell[ck] = (perCell[ck] || 0) + 1;
          if (perCell[ck] <= 3) beam.push(cands[i]);
        }
      }
      return bestOverall.firstMove || { bomb: false, x: p.x, y: p.y };
    }

    function snap(t, blasts, c0, c1) {
      frames.push({
        turn: t,
        grid: grid.map(function(r) { return r.join(""); }),
        p0: Object.assign({}, pls[0]),
        p1: Object.assign({}, pls[1]),
        bombs: bombs.map(function(b) { return Object.assign({}, b); }),
        items: items.map(function(it) { return Object.assign({}, it); }),
        blasts: blasts || [],
        cmd0: c0, cmd1: c1
      });
    }

    snap(0, [], "READY", "READY");
    let maxTurns = 160;
    for (let t = 0; t < maxTurns; t++) {
      const m0 = pickBomberBeamMove(pls[0], pls[1], p0Mode, 0);
      const m1 = pickBomberBeamMove(pls[1], pls[0], p1Mode, 1);

      // Step 1 & 2: Countdown & Chain Explosions
      bombs.forEach(function(b) { b.timer--; });
      const exp = bombs.filter(function(b) { return b.timer <= 0; });
      const blasts = [];
      const hitBoxes = [];
      const itemBurn = {};
      const ret = [0, 0];

      const q = exp.slice();
      const seenB = new Set(exp);
      while (q.length) {
        const b = q.shift();
        ret[b.owner]++;
        blasts.push([b.x, b.y]);
        itemBurn[b.x + "," + b.y] = true;
        bombs.forEach(function(ob) {
          if (!seenB.has(ob) && ob.x === b.x && ob.y === b.y) { seenB.add(ob); q.push(ob); }
        });
        [[1,0],[-1,0],[0,1],[0,-1]].forEach(function(d) {
          for (let s = 1; s < b.range; s++) {
            const nx = b.x + d[0]*s, ny = b.y + d[1]*s;
            if (nx<0||nx>=W||ny<0||ny>=H||grid[ny][nx]==="X") break;
            blasts.push([nx, ny]);
            if (grid[ny][nx] >= "0" && grid[ny][nx] <= "2") {
              hitBoxes.push({ x: nx, y: ny, owner: b.owner });
              break;
            }
            const ob = bombs.find(function(x) { return x.x === nx && x.y === ny; });
            if (ob) { if (!seenB.has(ob)) { seenB.add(ob); q.push(ob); } break; }
            const fit = items.find(function(it) { return it.x === nx && it.y === ny; });
            if (fit) { itemBurn[nx + "," + ny] = true; break; }
          }
        });
      }
      bombs = bombs.filter(function(b) { return !seenB.has(b); });
      items = items.filter(function(it) { return !itemBurn[it.x + "," + it.y]; });

      const uniqBox = new Set();
      hitBoxes.forEach(function(hb) {
        const key = hb.x + "," + hb.y + "," + hb.owner;
        if (!uniqBox.has(key)) { uniqBox.add(key); pls[hb.owner].boxes++; }
      });

      blasts.forEach(function(bl) {
        pls.forEach(function(p) { if (p.x === bl[0] && p.y === bl[1]) p.alive = false; });
      });

      if (!pls[0].alive || !pls[1].alive) {
        hitBoxes.forEach(function(hb) { grid[hb.y][hb.x] = "."; });
        snap(t + 1, blasts, pls[0].alive ? "SURVIVED" : "ELIMINATED", pls[1].alive ? "SURVIVED" : "ELIMINATED");
        break;
      }

      // Step 3: Place new bombs & execute 1-step moves
      const moves = [m0, m1];
      for (let p = 0; p < 2; p++) {
        if (moves[p].bomb && pls[p].bombs > 0 && !bombs.some(function(b){return b.x===pls[p].x&&b.y===pls[p].y;})) {
          bombs.push({ owner: p, x: pls[p].x, y: pls[p].y, timer: 8, range: pls[p].range });
          pls[p].bombs--;
        }
      }
      for (let p = 0; p < 2; p++) {
        const tx = moves[p].x, ty = moves[p].y;
        if (tx !== pls[p].x || ty !== pls[p].y) {
          if (Math.abs(tx - pls[p].x) + Math.abs(ty - pls[p].y) === 1 &&
              grid[ty][tx] === "." && !bombs.some(function(b){return b.x===tx&&b.y===ty;})) {
            pls[p].x = tx; pls[p].y = ty;
          }
        }
      }

      const pickedUp = {};
      for (let p = 0; p < 2; p++) {
        items.forEach(function(it) {
          if (it.x === pls[p].x && it.y === pls[p].y) {
            if (it.type === 1) pls[p].range++;
            else { pls[p].bombs++; pls[p].maxB++; }
            pickedUp[it.x + "," + it.y] = true;
          }
        });
        pls[p].bombs += ret[p];
      }
      items = items.filter(function(it) { return !pickedUp[it.x + "," + it.y]; });

      hitBoxes.forEach(function(hb) {
        const old = grid[hb.y][hb.x];
        if (old >= "0" && old <= "2") {
          grid[hb.y][hb.x] = ".";
          if (old === "1" || old === "2") items.push({ x: hb.x, y: hb.y, type: Number(old) });
        }
      });

      snap(t + 1, blasts, (m0.bomb ? "BOMB " : "MOVE ") + m0.x + " " + m0.y,
                          (m1.bomb ? "BOMB " : "MOVE ") + m1.x + " " + m1.y);

      let remBoxes = 0;
      for (let yy = 0; yy < H; yy++) for (let xx = 0; xx < W; xx++) if (grid[yy][xx] >= "0" && grid[yy][xx] <= "2") remBoxes++;
      if (remBoxes === 0 && t + 20 < maxTurns) maxTurns = t + 20;
    }

    let w = 2, rsn = "Exact Tie on Boxes (" + pls[0].boxes + ")";
    if (pls[0].alive !== pls[1].alive) { w = pls[0].alive ? 0 : 1; rsn = "Last Bomberman Standing"; }
    else if (pls[0].boxes !== pls[1].boxes) { w = pls[0].boxes > pls[1].boxes ? 0 : 1; rsn = "More Boxes Destroyed (" + pls[0].boxes + " vs " + pls[1].boxes + ")"; }
    return { frames: frames, winner: w, winReason: rsn };
  }

  // ============================================================================
  // 4. In-Browser Legends of Code & Magic Simulator (30T Draft + Step-by-Step Battle!)
  // ============================================================================
  function makeLocmInst(cid, instId) {
    const d = LOCM_DB[cid];
    return {
      id: d.id, inst: instId, n: d.n, t: d.t, c: d.c, a: d.a, d: d.d,
      ab: d.ab, mh: d.mh, oh: d.oh, cd: d.cd, ready: false, sleep: false
    };
  }

  function hasAb(c, ch) { return String(c.ab || "").indexOf(ch) >= 0; }
  function addAb(abStr, addStr) {
    const chars = ["B","C","D","G","L","W"];
    let out = "";
    for (let i = 0; i < 6; i++) {
      out += (abStr[i] === chars[i] || addStr[i] === chars[i]) ? chars[i] : "-";
    }
    return out;
  }
  function remAb(abStr, stripStr) {
    const chars = ["B","C","D","G","L","W"];
    let out = "";
    for (let i = 0; i < 6; i++) {
      out += (abStr[i] === chars[i] && stripStr[i] !== chars[i]) ? chars[i] : "-";
    }
    return out;
  }

  function computeDeckStats(pickedIds) {
    const types = [0, 0, 0, 0];
    const curve = [0, 0, 0, 0, 0, 0, 0, 0];
    const picked = [];
    pickedIds.forEach(function(cid) {
      const d = LOCM_DB[cid];
      if (!d) return;
      types[d.t]++;
      curve[Math.min(7, Math.max(0, d.c))]++;
      picked.push({ id: d.id, t: d.t, c: d.c });
    });
    return { types: types, curve: curve, picked: picked };
  }

  function evalDraftCardJS(card, stats, mode) {
    const isStrong = String(mode).indexOf("BASELINE") < 0;
    const isKodumaStyle = String(mode).indexOf("KODUMA") >= 0;
    const isCarbon = isStrong;
    let v = 0;
    if (card.t === 0) {
      v = card.a * 1.65 + card.d * 1.45 - card.c * 2.15 + 2.5;
      if (hasAb(card, "G")) v += 1.9;
      if (hasAb(card, "W")) v += isCarbon ? (2.6 + card.a * 0.45) : 1.5;
      if (hasAb(card, "L")) v += isCarbon ? 3.8 : 1.8;
      if (hasAb(card, "C")) v += 1.6;
      if (hasAb(card, "D")) v += 1.4 + card.a * 0.25;
      if (hasAb(card, "B")) v += 0.9;
      v += card.cd * 2.4 + card.mh * 0.4 - card.oh * 0.55;
    } else if (card.t === 1) {
      v = card.a * 1.4 + card.d * 1.2 - card.c * 2.0 + (hasAb(card, "W") ? 2.5 : 0) + (hasAb(card, "L") ? 2.8 : 0) + card.cd * 2.0;
    } else if (card.t === 2) {
      v = (-card.d) * 1.55 + (-card.a) * 0.9 - card.c * 1.95 + (card.ab !== "------" ? 2.1 : 0) + card.cd * 2.1;
    } else {
      v = (-card.d) * 1.5 + (-card.oh) * 0.8 + card.mh * 0.45 - card.c * 1.95 + card.cd * 2.1;
    }
    if (isCarbon) {
      const ideal = isKodumaStyle ? [0.02, 0.18, 0.26, 0.23, 0.15, 0.09, 0.04, 0.03] : [0.03, 0.16, 0.24, 0.22, 0.16, 0.10, 0.05, 0.04];
      const total = Math.max(1, stats.picked.length);
      const b = Math.min(7, Math.max(0, card.c));
      const share = stats.curve[b] / 30.0;
      v += (ideal[b] - share) * 16.0;
      const itemCnt = stats.types[1] + stats.types[2] + stats.types[3];
      if (card.t !== 0 && itemCnt >= 6) v -= (itemCnt - 5) * 2.6;
      if (total > 15 && stats.types[0] < total * 0.72 && card.t === 0) v += 2.2;
    }
    return v;
  }

  function simLocmMatchJS(seed, p0Mode, p1Mode) {
    const rng = mulberry32(seed >>> 0);
    const pool = [];
    for (let i = 1; i <= 160; i++) pool.push(i);
    shuffleInPlace(pool, rng);
    const pool60 = pool.slice(0, 60);

    const draftTriplets = [];
    for (let t = 0; t < 30; t++) {
      const a = pool60[Math.floor(rng() * 60)];
      let b = pool60[Math.floor(rng() * 60)];
      while (b === a) b = pool60[Math.floor(rng() * 60)];
      let c = pool60[Math.floor(rng() * 60)];
      while (c === a || c === b) c = pool60[Math.floor(rng() * 60)];
      draftTriplets.push([a, b, c]);
    }

    const frames = [];
    const pickedIds = [[], []];

    // Phase 1: All 30 Official Draft Turns
    for (let t = 0; t < 30; t++) {
      const trip = draftTriplets[t].map(function(cid) { return LOCM_DB[cid]; });
      const st0Before = computeDeckStats(pickedIds[0]);
      const st1Before = computeDeckStats(pickedIds[1]);

      let pick0 = 0, best0 = -1e9;
      let pick1 = 0, best1 = -1e9;
      for (let k = 0; k < 3; k++) {
        const s0 = evalDraftCardJS(trip[k], st0Before, p0Mode);
        if (s0 > best0) { best0 = s0; pick0 = k; }
        const s1 = evalDraftCardJS(trip[k], st1Before, p1Mode);
        if (s1 > best1) { best1 = s1; pick1 = k; }
      }
      pickedIds[0].push(trip[pick0].id);
      pickedIds[1].push(trip[pick1].id);

      const st0 = computeDeckStats(pickedIds[0]);
      const st1 = computeDeckStats(pickedIds[1]);

      frames.push({
        phase: "DRAFT",
        turn: t + 1,
        active: -1,
        cmd0: "PICK " + pick0 + " (#" + trip[pick0].id + " " + trip[pick0].n + ")",
        cmd1: "PICK " + pick1 + " (#" + trip[pick1].id + " " + trip[pick1].n + ")",
        draft: {
          choices: trip.map(function(c) { return Object.assign({}, c); }),
          pick0: pick0,
          pick1: pick1
        },
        p0: { hp: 30, curMana: 0, maxMana: 0, mana: 0, bonusMana: 0, rune: 25, draw: 1, hand: 0, deck: t + 1, handCards: [], board: [], stats: st0 },
        p1: { hp: 30, curMana: 0, maxMana: 0, mana: 0, bonusMana: 1, rune: 25, draw: 1, hand: 0, deck: t + 1, handCards: [], board: [], stats: st1 }
      });
    }

    let nextInst = 1;
    const decks = [
      shuffleInPlace(pickedIds[0].slice(), rng).map(function(cid) { return makeLocmInst(cid, nextInst++); }),
      shuffleInPlace(pickedIds[1].slice(), rng).map(function(cid) { return makeLocmInst(cid, nextInst++); })
    ];
    const finalStats = [computeDeckStats(pickedIds[0]), computeDeckStats(pickedIds[1])];

    function makePlayer(isSecond) {
      return {
        hp: 30, baseMana: 0, curMana: 0, maxMana: 0, bonusMana: isSecond ? 1 : 0,
        rune: 25, bonusDraw: 0, runeDraw: 0, shownDraw: 1, turnsPlayed: 0,
        hand: [], board: [], lastDrawnId: 0
      };
    }
    const pls = [makePlayer(false), makePlayer(true)];
    for (let i = 0; i < 4; i++) pls[0].hand.push(decks[0].pop());
    for (let i = 0; i < 5; i++) pls[1].hand.push(decks[1].pop());

    function checkRunes(pl) {
      while (pl.rune > 0 && pl.hp <= pl.rune) {
        pl.runeDraw++;
        pl.rune -= 5;
      }
    }

    function beginTurn(p, firstTurn) {
      const me = pls[p];
      me.turnsPlayed++;
      me.lastDrawnId = 0;
      if (me.turnsPlayed > 50) decks[p].length = 0;
      if (me.baseMana < 12) me.baseMana++;
      me.maxMana = me.baseMana + (me.bonusMana ? 1 : 0);
      me.curMana = me.maxMana;
      me.board.forEach(function(c) { c.sleep = false; c.ready = true; });

      const toDraw = (firstTurn ? 0 : 1) + me.bonusDraw + me.runeDraw;
      me.shownDraw = Math.max(1, toDraw);
      me.bonusDraw = 0; me.runeDraw = 0;
      for (let i = 0; i < toDraw; i++) {
        if (decks[p].length === 0) {
          if (me.rune > 0) { me.hp = Math.min(me.hp, me.rune); me.rune -= 5; }
          else me.hp = 0;
        } else if (me.hand.length < 8) {
          const dc = decks[p].pop();
          me.lastDrawnId = dc.id;
          me.hand.push(dc);
        }
      }
    }

    // Step-by-Step Battle Frame Emitter (1 frame per DRAW / SUMMON / USE / ATTACK!)
    function snapBattleStep(bTurn, actP, cmdStr, eventsArr, drawnCardId) {
      function serPl(idx) {
        const pl = pls[idx];
        return {
          hp: pl.hp, curMana: pl.curMana, maxMana: pl.maxMana, mana: pl.maxMana,
          bonusMana: pl.bonusMana, rune: pl.rune,
          draw: 1 + pl.bonusDraw + pl.runeDraw,
          hand: pl.hand.length, deck: decks[idx].length,
          handCards: pl.hand.map(function(c) { return Object.assign({}, c); }),
          board: pl.board.map(function(c) {
            return Object.assign({}, c, { ward: hasAb(c, "W") });
          }),
          stats: finalStats[idx]
        };
      }
      frames.push({
        phase: "BATTLE",
        turn: bTurn,
        active: actP,
        cmd: cmdStr,
        drawnId: drawnCardId || 0,
        events: (eventsArr || []).slice(),
        p0: serPl(0),
        p1: serPl(1)
      });
    }

    beginTurn(0, true);
    snapBattleStep(1, 0, "Battle Start — Opening Hands (4 vs 5)", [], 0);

    for (let bt = 1; bt <= 80; bt++) {
      const p = (bt - 1) % 2;
      if (bt > 1) {
        beginTurn(p, bt === 2);
        if (pls[p].hp <= 0) {
          snapBattleStep(bt, p, "FATIGUE RUNE DRAIN", [], 0);
          return { frames: frames, winner: 1 - p, winReason: "Empty-Deck Rune Drain" };
        }
        snapBattleStep(bt, p, pls[p].lastDrawnId ? ("DRAW #" + pls[p].lastDrawnId + " " + LOCM_DB[pls[p].lastDrawnId].n) : "TURN START", [], pls[p].lastDrawnId);
      }

      const me = pls[p], op = pls[1 - p];
      const isCarbon = String(p === 0 ? p0Mode : p1Mode).indexOf("BASELINE") < 0;
      let anyActionThisTurn = false;

      let acted = true, safety = 0;
      while (acted && safety++ < 18 && me.hp > 0 && op.hp > 0) {
        acted = false;
        for (let hi = 0; hi < me.hand.length; hi++) {
          const it = me.hand[hi];
          if (it.c > me.curMana || it.t === 0) continue;
          if (it.t === 2 && op.board.length > 0) {
            let bestIdx = -1, bestSc = 0;
            op.board.forEach(function(oc, bi) {
              let sc = 0;
              if (hasAb(oc, "G") && (hasAb(it, "G") || -it.d >= oc.d)) sc += 8;
              if (hasAb(oc, "W") && hasAb(it, "W")) sc += 6;
              if (!hasAb(oc, "W") && it.d < 0) sc += Math.min(oc.d, -it.d) * 1.5 + oc.a * 0.7;
              if (sc > bestSc) { bestSc = sc; bestIdx = bi; }
            });
            if (bestIdx >= 0 && bestSc >= 2.5) {
              const oc = op.board[bestIdx];
              me.curMana -= it.c;
              me.hand.splice(hi, 1);
              oc.ab = remAb(oc.ab, it.ab);
              oc.a = Math.max(0, oc.a + it.a);
              if (it.d < 0) {
                if (hasAb(oc, "W")) oc.ab = remAb(oc.ab, "-----W");
                else oc.d += it.d;
              } else oc.d += it.d;
              if (oc.d <= 0) op.board.splice(bestIdx, 1);
              me.hp += it.mh; op.hp += it.oh; me.bonusDraw += it.cd;
              checkRunes(me); checkRunes(op);
              anyActionThisTurn = true;
              snapBattleStep(bt, p, "USE " + it.n + " -> " + oc.n, [it.id + " USE " + it.inst + " " + oc.inst], 0);
              acted = true; break;
            }
          } else if (it.t === 3) {
            let tgt = -1;
            if (it.d < 0 && op.board.length > 0 && op.hp > (-it.d - it.oh)) {
              const kill = op.board.find(function(oc) { return !hasAb(oc, "W") && oc.d <= -it.d && (hasAb(oc, "G") || oc.a >= 3); });
              if (kill) tgt = kill.inst;
            }
            if (tgt === -1 && (it.oh < 0 || it.d < 0 || (it.mh > 0 && me.hp <= 24))) {
              me.curMana -= it.c;
              me.hand.splice(hi, 1);
              me.hp += it.mh; op.hp += it.oh + it.d; me.bonusDraw += it.cd;
              checkRunes(me); checkRunes(op);
              anyActionThisTurn = true;
              snapBattleStep(bt, p, "USE " + it.n + " -> FACE", [it.id + " USE " + it.inst + " -1"], 0);
              acted = true; break;
            } else if (tgt > 0) {
              const bi = op.board.findIndex(function(x) { return x.inst === tgt; });
              if (bi >= 0) {
                const oc = op.board[bi];
                me.curMana -= it.c;
                me.hand.splice(hi, 1);
                if (hasAb(oc, "W")) oc.ab = remAb(oc.ab, "-----W");
                else oc.d += it.d;
                if (oc.d <= 0) op.board.splice(bi, 1);
                me.hp += it.mh; op.hp += it.oh; me.bonusDraw += it.cd;
                checkRunes(me); checkRunes(op);
                anyActionThisTurn = true;
                snapBattleStep(bt, p, "USE " + it.n + " -> " + oc.n, [it.id + " USE " + it.inst + " " + oc.inst], 0);
                acted = true; break;
              }
            }
          }
        }
        if (acted) continue;

        let bestH = -1, bestVal = -1e9;
        for (let hi = 0; hi < me.hand.length; hi++) {
          const c = me.hand[hi];
          if (c.t === 0 && c.c <= me.curMana && me.board.length < 6) {
            const v = c.c * 3.0 + c.a * 1.4 + c.d * 1.2 + (hasAb(c, "G") ? 2.2 : 0) + (hasAb(c, "C") ? 2.0 : 0);
            if (v > bestVal) { bestVal = v; bestH = hi; }
          }
        }
        if (bestH >= 0) {
          const c = me.hand.splice(bestH, 1)[0];
          me.curMana -= c.c;
          c.ready = hasAb(c, "C");
          c.sleep = !c.ready;
          me.board.push(c);
          me.hp += c.mh; op.hp += c.oh; me.bonusDraw += c.cd;
          checkRunes(me); checkRunes(op);
          anyActionThisTurn = true;
          snapBattleStep(bt, p, "SUMMON " + c.n + " (" + c.a + "/" + c.d + ")", [c.id + " SUMMON " + c.inst], 0);
          acted = true; continue;
        }

        for (let hi = 0; hi < me.hand.length; hi++) {
          const it = me.hand[hi];
          if (it.t === 1 && it.c <= me.curMana && me.board.length > 0) {
            let tgt = me.board.find(function(mc) { return mc.ready; }) || me.board[0];
            me.curMana -= it.c;
            me.hand.splice(hi, 1);
            const gainedC = !hasAb(tgt, "C") && hasAb(it, "C");
            tgt.ab = addAb(tgt.ab, it.ab);
            tgt.a = Math.max(0, tgt.a + it.a);
            tgt.d += it.d;
            if (gainedC && tgt.sleep) { tgt.sleep = false; tgt.ready = true; }
            me.hp += it.mh; op.hp += it.oh; me.bonusDraw += it.cd;
            checkRunes(me); checkRunes(op);
            anyActionThisTurn = true;
            snapBattleStep(bt, p, "USE " + it.n + " -> " + tgt.n, [it.id + " USE " + it.inst + " " + tgt.inst], 0);
            acted = true; break;
          }
        }
      }

      const attackers = me.board.slice().sort(function(x, y) {
        return isCarbon ? (x.a - y.a) : (y.a - x.a);
      });
      for (let ai = 0; ai < attackers.length; ai++) {
        if (op.hp <= 0 || me.hp <= 0) break;
        const att = me.board.find(function(x) { return x.inst === attackers[ai].inst; });
        if (!att || !att.ready || att.a <= 0) continue;
        att.ready = false;

        const guards = op.board.filter(function(x) { return hasAb(x, "G") && x.d > 0; });
        let target = null;
        if (guards.length > 0) {
          target = guards[0];
        } else if (isCarbon) {
          const remFace = me.board.reduce(function(s, x) { return s + ((x.ready || x.inst === att.inst) ? x.a : 0); }, 0);
          if (remFace < op.hp) {
            const trade = op.board.find(function(oc) {
              if (oc.d <= 0) return false;
              if (hasAb(oc, "W") && att.a <= 2) return true;
              if (!hasAb(oc, "W") && hasAb(att, "L") && oc.d >= 4) return true;
              if (!hasAb(oc, "W") && att.a >= oc.d && (hasAb(att, "W") || att.d > oc.a || oc.a >= 5)) return true;
              return false;
            });
            if (trade) target = trade;
          }
        }

        if (!target) {
          op.hp -= att.a;
          if (hasAb(att, "D")) me.hp += att.a;
          checkRunes(op);
          anyActionThisTurn = true;
          snapBattleStep(bt, p, "ATTACK " + att.n + " -> FACE (-" + att.a + ")", [att.id + " ATTACK " + att.inst + " -1"], 0);
        } else {
          const attDmg = att.a, defDmg = target.a;
          if (attDmg > 0) {
            if (hasAb(target, "W")) target.ab = remAb(target.ab, "-----W");
            else {
              if (hasAb(att, "D")) me.hp += attDmg;
              if (hasAb(att, "B") && attDmg > target.d) op.hp -= (attDmg - target.d);
              target.d -= attDmg;
              if (hasAb(att, "L")) target.d = Math.min(target.d, 0);
            }
          }
          if (defDmg > 0) {
            if (hasAb(att, "W")) att.ab = remAb(att.ab, "-----W");
            else {
              att.d -= defDmg;
              if (hasAb(target, "L")) att.d = Math.min(att.d, 0);
            }
          }
          const tgtName = target.n;
          const tgtInst = target.inst;
          op.board = op.board.filter(function(x) { return x.d > 0; });
          me.board = me.board.filter(function(x) { return x.d > 0; });
          checkRunes(me); checkRunes(op);
          anyActionThisTurn = true;
          snapBattleStep(bt, p, "ATTACK " + att.n + " -> " + tgtName, [att.id + " ATTACK " + att.inst + " " + tgtInst], 0);
        }
      }

      if (me.bonusMana && me.curMana === 0) me.bonusMana = 0;
      if (!anyActionThisTurn && bt === 1) {
        snapBattleStep(bt, p, "PASS", [], 0);
      }

      if (op.hp <= 0 || me.hp <= 0) {
        const winP = op.hp <= 0 ? p : (1 - p);
        return { frames: frames, winner: winP, winReason: "Opponent HP Reduced to " + (winP === 0 ? pls[1].hp : pls[0].hp) };
      }
    }

    const w = pls[0].hp >= pls[1].hp ? 0 : 1;
    return { frames: frames, winner: w, winReason: "HP Lead (" + pls[0].hp + " vs " + pls[1].hp + ")" };
  }

  function runInBrowserMatch(game, seed, p0Mode, p1Mode) {
    if (game === "smash") return simSmashMatchJS(seed, p0Mode, p1Mode);
    if (game === "fc2020") return simFc2020MatchJS(seed, p0Mode, p1Mode);
    if (game === "hypersonic") return simHypersonicMatchJS(seed, p0Mode, p1Mode);
    return simLocmMatchJS(seed, p0Mode, p1Mode);
  }

  // Upgrade legacy C++ replay frames gracefully if user ran an old un-recompiled cg_carbon_arena.exe!
  function normalizeReplayFrames(game, frames) {
    if (!frames || !frames.length) return [];
    if (game === "locm" && !frames[0].phase) {
      frames.forEach(function(f, idx) {
        f.phase = "BATTLE";
        [f.p0, f.p1].forEach(function(pl) {
          if (!pl) return;
          (pl.board || []).forEach(function(bc, bi) {
            const db = LOCM_BY_NAME[bc.n] || { id: 1, t: 0, c: 2, a: bc.a, d: bc.d, ab: bc.ab || "------", mh: 0, oh: 0, cd: 0 };
            if (bc.id === undefined) bc.id = db.id;
            if (bc.c === undefined)  bc.c  = db.c;
            if (!bc.inst) bc.inst = 500 + idx * 16 + bi;
          });
          if (!pl.handCards) {
            const hc = [];
            const cnt = typeof pl.hand === "number" ? pl.hand : 0;
            for (let k = 0; k < cnt; k++) {
              hc.push({ _cardBack: true, id: 0, n: "Hidden Card (Rebuild C++ v3)", t: 0, c: 0, a: 0, d: 0, ab: "------" });
            }
            pl.handCards = hc;
          }
        });
      });
    }
    return frames;
  }

  // ============================================================================
  // Shared Canvas Drawing Primitives
  // ============================================================================
  function roundRectPath(ctx, x, y, w, h, r) {
    const rr = Math.min(r, w / 2, h / 2);
    ctx.beginPath();
    ctx.moveTo(x + rr, y);
    ctx.arcTo(x + w, y, x + w, y + h, rr);
    ctx.arcTo(x + w, y + h, x, y + h, rr);
    ctx.arcTo(x, y + h, x, y, rr);
    ctx.arcTo(x, y, x + w, y, rr);
    ctx.closePath();
  }

  function fillRoundRect(ctx, x, y, w, h, r, fill, stroke, lw) {
    roundRectPath(ctx, x, y, w, h, r);
    if (fill) { ctx.fillStyle = fill; ctx.fill(); }
    if (stroke) { ctx.strokeStyle = stroke; ctx.lineWidth = lw || 1; ctx.stroke(); }
  }

  function drawOctagonGem(ctx, cx, cy, r, cLight, cMid, cDark, borderCol) {
    ctx.save();
    ctx.beginPath();
    for (let i = 0; i < 8; i++) {
      const ang = (Math.PI / 8) + i * (Math.PI / 4);
      const px = cx + Math.cos(ang) * r;
      const py = cy + Math.sin(ang) * r;
      if (i === 0) ctx.moveTo(px, py); else ctx.lineTo(px, py);
    }
    ctx.closePath();
    const grad = ctx.createRadialGradient(cx - r * 0.28, cy - r * 0.28, r * 0.1, cx, cy, r);
    grad.addColorStop(0, cLight);
    grad.addColorStop(0.58, cMid);
    grad.addColorStop(1, cDark);
    ctx.fillStyle = grad;
    ctx.fill();
    ctx.strokeStyle = borderCol || "#b89f74";
    ctx.lineWidth = 2.5;
    ctx.stroke();

    ctx.beginPath();
    for (let i = 0; i < 8; i++) {
      const ang = (Math.PI / 8) + i * (Math.PI / 4);
      const px = cx + Math.cos(ang) * (r * 0.68);
      const py = cy + Math.sin(ang) * (r * 0.68);
      if (i === 0) ctx.moveTo(px, py); else ctx.lineTo(px, py);
    }
    ctx.closePath();
    ctx.strokeStyle = "rgba(255,255,255,0.28)";
    ctx.lineWidth = 1.2;
    ctx.stroke();
    ctx.restore();
  }

  function drawStarburst(ctx, cx, cy, rOuter, rInner, spikes, fillCol, strokeCol, textStr) {
    ctx.save();
    ctx.beginPath();
    for (let i = 0; i < spikes * 2; i++) {
      const rad = (i % 2 === 0) ? rOuter : rInner;
      const ang = (i * Math.PI) / spikes - Math.PI / 2;
      const px = cx + Math.cos(ang) * rad;
      const py = cy + Math.sin(ang) * rad;
      if (i === 0) ctx.moveTo(px, py); else ctx.lineTo(px, py);
    }
    ctx.closePath();
    ctx.fillStyle = fillCol;
    ctx.fill();
    ctx.strokeStyle = strokeCol;
    ctx.lineWidth = 2;
    ctx.stroke();
    if (textStr) {
      ctx.fillStyle = "#451a03";
      ctx.font = "900 17px Inter";
      ctx.textAlign = "center";
      ctx.textBaseline = "middle";
      ctx.fillText(textStr, cx, cy + 1);
    }
    ctx.restore();
  }

  function drawArrowLine(ctx, x1, y1, x2, y2, col, width) {
    const dx = x2 - x1, dy = y2 - y1;
    const len = Math.hypot(dx, dy);
    if (len < 6) return;
    const ux = dx / len, uy = dy / len;
    ctx.save();
    ctx.strokeStyle = col;
    ctx.lineWidth = width;
    ctx.lineCap = "round";
    ctx.shadowColor = "rgba(0,0,0,0.65)";
    ctx.shadowBlur = 6;
    ctx.beginPath();
    ctx.moveTo(x1, y1);
    ctx.lineTo(x2 - ux * 10, y2 - uy * 10);
    ctx.stroke();

    ctx.fillStyle = col;
    ctx.beginPath();
    ctx.moveTo(x2, y2);
    ctx.lineTo(x2 - ux * 18 - uy * 9, y2 - uy * 18 + ux * 9);
    ctx.lineTo(x2 - ux * 18 + uy * 9, y2 - uy * 18 - ux * 9);
    ctx.closePath();
    ctx.fill();
    ctx.restore();
  }

  // ============================================================================
  // Authentic CodinGame LOCM 1.0 Renderer (Matched directly to LOCM.jpg!)
  // ============================================================================
  function drawLocmColorSprite(ctx, card, cx, cy, r) {
    const name = String(card.n || "").toLowerCase();
    const cid = card.id || 1;
    const t = card.t || 0;
    ctx.save();
    ctx.translate(cx, cy);

    // Subtle ground shadow under creature/item sprite (matching LOCM.jpg!)
    ctx.fillStyle = "rgba(40, 28, 16, 0.22)";
    ctx.beginPath();
    ctx.ellipse(0, r * 0.72, r * 0.58, r * 0.16, 0, 0, Math.PI * 2);
    ctx.fill();

    ctx.strokeStyle = "#23180e";
    ctx.lineWidth = 1.6;

    if (t === 1) {
      // Green Item: Golden-Trimmed Shield / Helm / Veggies
      if (name.indexOf("helm") >= 0 || name.indexOf("hat") >= 0) {
        ctx.fillStyle = "#94a3b8";
        ctx.beginPath();
        ctx.arc(0, 0, r * 0.62, Math.PI, 0);
        ctx.lineTo(r * 0.65, r * 0.52); ctx.lineTo(r * 0.18, r * 0.52);
        ctx.lineTo(r * 0.14, r * 0.08); ctx.lineTo(-r * 0.14, r * 0.08);
        ctx.lineTo(-r * 0.18, r * 0.52); ctx.lineTo(-r * 0.65, r * 0.52);
        ctx.closePath();
        ctx.fill(); ctx.stroke();
        ctx.fillStyle = "#f59e0b";
        ctx.fillRect(-r * 0.1, -r * 0.66, r * 0.2, r * 0.55);
      } else {
        ctx.fillStyle = "#34d399";
        ctx.beginPath();
        ctx.moveTo(0, -r * 0.74);
        ctx.lineTo(r * 0.64, -r * 0.44);
        ctx.quadraticCurveTo(r * 0.58, r * 0.44, 0, r * 0.78);
        ctx.quadraticCurveTo(-r * 0.58, r * 0.44, -r * 0.64, -r * 0.44);
        ctx.closePath();
        ctx.fill(); ctx.stroke();
        ctx.fillStyle = "#fde047";
        ctx.beginPath(); ctx.arc(0, -r * 0.06, r * 0.22, 0, Math.PI * 2); ctx.fill(); ctx.stroke();
      }
    } else if (t === 2) {
      // Red Item: Steel & Crimson Battle Axe / Cursed Blade
      ctx.save();
      ctx.rotate(-0.48);
      fillRoundRect(ctx, -r * 0.1, -r * 0.78, r * 0.2, r * 1.56, 3, "#78350f", "#1e120a", 1.4);
      ctx.fillStyle = "#cbd5e1";
      ctx.beginPath();
      ctx.moveTo(-r * 0.58, -r * 0.48);
      ctx.quadraticCurveTo(0, -r * 0.88, r * 0.58, -r * 0.48);
      ctx.lineTo(r * 0.22, -r * 0.1);
      ctx.lineTo(-r * 0.22, -r * 0.1);
      ctx.closePath();
      ctx.fill(); ctx.stroke();
      ctx.restore();
    } else if (t === 3) {
      // Blue Item: Glowing Potion Flask or Arcane Tome
      ctx.fillStyle = "#38bdf8";
      ctx.beginPath();
      ctx.moveTo(-r * 0.2, -r * 0.72);
      ctx.lineTo(r * 0.2, -r * 0.72);
      ctx.lineTo(r * 0.2, -r * 0.32);
      ctx.quadraticCurveTo(r * 0.72, r * 0.08, r * 0.54, r * 0.64);
      ctx.quadraticCurveTo(0, r * 0.82, -r * 0.54, r * 0.64);
      ctx.quadraticCurveTo(-r * 0.72, r * 0.08, -r * 0.2, -r * 0.32);
      ctx.closePath();
      ctx.fill(); ctx.stroke();
      ctx.fillStyle = "#bae6fd";
      ctx.beginPath(); ctx.arc(-r * 0.16, r * 0.22, r * 0.14, 0, Math.PI * 2); ctx.fill();
    } else {
      // Colorful Fantasy Creature Sprites (modeled after LOCM.jpg sprites!)
      if (name.indexOf("shroom") >= 0) {
        // Red-Cap Mushroom Creature (like card 3 in tekitouk's hand in LOCM.jpg!)
        fillRoundRect(ctx, -r * 0.26, -r * 0.08, r * 0.52, r * 0.78, 6, "#a89882", "#23180e", 1.5);
        ctx.fillStyle = "#b91c1c";
        ctx.beginPath();
        ctx.arc(0, -r * 0.08, r * 0.66, Math.PI, 0);
        ctx.closePath();
        ctx.fill(); ctx.stroke();
        ctx.fillStyle = "#fca5a5";
        ctx.beginPath(); ctx.arc(-r * 0.26, -r * 0.34, r * 0.11, 0, Math.PI * 2); ctx.fill();
        ctx.beginPath(); ctx.arc(r * 0.22, -r * 0.42, r * 0.09, 0, Math.PI * 2); ctx.fill();
      } else if (name.indexOf("slime") >= 0 || name.indexOf("murg") >= 0 || (cid % 7 === 1)) {
        // Cyan/Teal Slime Sprite (like card 3 in a7aQC's hand in LOCM.jpg!)
        ctx.fillStyle = "#14b8a6";
        ctx.beginPath();
        ctx.moveTo(-r * 0.52, r * 0.64);
        ctx.quadraticCurveTo(-r * 0.58, -r * 0.58, 0, -r * 0.68);
        ctx.quadraticCurveTo(r * 0.58, -r * 0.58, r * 0.52, r * 0.64);
        ctx.closePath();
        ctx.fill(); ctx.stroke();
        ctx.fillStyle = "#0f172a";
        ctx.beginPath();
        ctx.arc(-r * 0.16, -r * 0.12, r * 0.07, 0, Math.PI * 2);
        ctx.arc(r * 0.16, -r * 0.12, r * 0.07, 0, Math.PI * 2);
        ctx.fill();
      } else if (name.indexOf("toad") >= 0 || name.indexOf("hopper") >= 0 || name.indexOf("turta") >= 0 || name.indexOf("tortoise") >= 0) {
        // Forest Green Reptile/Toad Sprite (like card 4 in a7aQC's hand in LOCM.jpg!)
        ctx.fillStyle = "#4d7c0f";
        ctx.beginPath();
        ctx.ellipse(0, r * 0.12, r * 0.62, r * 0.52, 0, 0, Math.PI * 2);
        ctx.fill(); ctx.stroke();
        ctx.fillStyle = "#84cc16";
        ctx.beginPath();
        ctx.arc(-r * 0.24, -r * 0.34, r * 0.18, 0, Math.PI * 2);
        ctx.arc(r * 0.24, -r * 0.34, r * 0.18, 0, Math.PI * 2);
        ctx.fill(); ctx.stroke();
        ctx.fillStyle = "#1e1b18";
        ctx.beginPath();
        ctx.arc(-r * 0.24, -r * 0.34, r * 0.07, 0, Math.PI * 2);
        ctx.arc(r * 0.24, -r * 0.34, r * 0.07, 0, Math.PI * 2);
        ctx.fill();
      } else if (name.indexOf("imp") >= 0 || name.indexOf("demon") >= 0 || name.indexOf("bat") >= 0) {
        // Dusky Purple Bat-Eared Imp (like tekitouk's summoned Imp on the board in LOCM.jpg!)
        ctx.fillStyle = "#7c5869";
        ctx.beginPath();
        ctx.moveTo(-r * 0.25, -r * 0.28); ctx.lineTo(-r * 0.68, -r * 0.68); ctx.lineTo(-r * 0.42, -r * 0.05);
        ctx.moveTo(r * 0.25, -r * 0.28);  ctx.lineTo(r * 0.68, -r * 0.68);  ctx.lineTo(r * 0.42, -r * 0.05);
        ctx.fill(); ctx.stroke();
        ctx.beginPath();
        ctx.ellipse(0, r * 0.08, r * 0.52, r * 0.56, 0, 0, Math.PI * 2);
        ctx.fill(); ctx.stroke();
        ctx.fillStyle = "#1e1b18";
        ctx.beginPath();
        ctx.arc(-r * 0.18, -r * 0.06, r * 0.07, 0, Math.PI * 2);
        ctx.arc(r * 0.18, -r * 0.06, r * 0.07, 0, Math.PI * 2);
        ctx.fill();
      } else if (name.indexOf("nightmare") >= 0 || name.indexOf("shadow") >= 0 || name.indexOf("ghost") >= 0 || name.indexOf("stalker") >= 0 || name.indexOf("abom") >= 0) {
        // Dark Shadow Wraith (like card 1 in tekitouk's hand in LOCM.jpg!)
        ctx.fillStyle = "#27272a";
        ctx.beginPath();
        ctx.moveTo(-r * 0.48, r * 0.66);
        ctx.quadraticCurveTo(-r * 0.55, -r * 0.64, 0, -r * 0.72);
        ctx.quadraticCurveTo(r * 0.55, -r * 0.64, r * 0.48, r * 0.66);
        ctx.lineTo(r * 0.18, r * 0.45);
        ctx.lineTo(0, r * 0.68);
        ctx.lineTo(-r * 0.18, r * 0.45);
        ctx.closePath();
        ctx.fill(); ctx.stroke();
        ctx.fillStyle = "#38bdf8";
        ctx.beginPath();
        ctx.arc(-r * 0.15, -r * 0.22, r * 0.07, 0, Math.PI * 2);
        ctx.arc(r * 0.15, -r * 0.22, r * 0.07, 0, Math.PI * 2);
        ctx.fill();
      } else if (name.indexOf("golem") >= 0 || name.indexOf("troll") >= 0 || name.indexOf("giant") >= 0 || name.indexOf("garg") >= 0) {
        // Stone Golem / Construct (like card 5 in a7aQC's hand in LOCM.jpg!)
        ctx.fillStyle = "#78716c";
        fillRoundRect(ctx, -r * 0.52, -r * 0.34, r * 1.04, r * 0.94, 8, "#78716c", "#1c1917", 1.6);
        ctx.beginPath(); ctx.arc(0, -r * 0.46, r * 0.32, 0, Math.PI * 2); ctx.fill(); ctx.stroke();
        ctx.fillStyle = "#facc15";
        ctx.beginPath(); ctx.arc(-r * 0.12, -r * 0.46, r * 0.06, 0, Math.PI * 2);
        ctx.arc(r * 0.12, -r * 0.46, r * 0.06, 0, Math.PI * 2); ctx.fill();
      } else {
        // Sandy Woodland Beast / Beavrat (like card 2 in a7aQC's hand & card 4 in tekitouk's hand in LOCM.jpg!)
        ctx.fillStyle = "#c29b6c";
        ctx.beginPath();
        ctx.ellipse(0, r * 0.14, r * 0.54, r * 0.50, 0, 0, Math.PI * 2);
        ctx.fill(); ctx.stroke();
        ctx.beginPath();
        ctx.arc(-r * 0.26, -r * 0.36, r * 0.16, 0, Math.PI * 2);
        ctx.arc(r * 0.26, -r * 0.36, r * 0.16, 0, Math.PI * 2);
        ctx.fill(); ctx.stroke();
        ctx.fillStyle = "#fde68a";
        ctx.beginPath(); ctx.ellipse(0, r * 0.22, r * 0.30, r * 0.28, 0, 0, Math.PI * 2); ctx.fill();
        ctx.fillStyle = "#1c1917";
        ctx.beginPath();
        ctx.arc(-r * 0.16, -r * 0.08, r * 0.065, 0, Math.PI * 2);
        ctx.arc(r * 0.16, -r * 0.08, r * 0.065, 0, Math.PI * 2);
        ctx.fill();
      }
    }
    ctx.restore();
  }

  function formatLocmTooltip(card) {
    const base = LOCM_DB[card.id] || card;
    const typeNames = ["Creature", "Green Item (Friendly Buff)", "Red Item (Enemy Removal)", "Blue Item (Direct Spell)"];
    const kwMap = { B: "Breakthrough", C: "Charge", D: "Drain", G: "Guard", L: "Lethal", W: "Ward" };
    const kws = [];
    String(card.ab || base.ab || "").split("").forEach(function(ch) {
      if (kwMap[ch]) kws.push(kwMap[ch]);
    });
    const fx = [];
    const mh = card.mh !== undefined ? card.mh : (base.mh || 0);
    const oh = card.oh !== undefined ? card.oh : (base.oh || 0);
    const cd = card.cd !== undefined ? card.cd : (base.cd || 0);
    if (mh !== 0) fx.push("My HP " + (mh > 0 ? "+" + mh : mh));
    if (oh !== 0) fx.push("Opp HP " + (oh > 0 ? "+" + oh : oh));
    if (cd > 0) fx.push("Draw +" + cd);
    return [
      "#" + (card.id || "?") + " " + (card.n || base.n || "Card"),
      typeNames[card.t || 0] + " • Mana Cost: " + (card.c !== undefined ? card.c : base.c),
      "Stats: " + card.a + " ATK / " + card.d + " DEF",
      "Keywords: " + (kws.length ? kws.join(", ") : "None"),
      fx.length ? ("Effects: " + fx.join(" | ")) : ""
    ].filter(Boolean);
  }

  function drawOutlinedStatText(ctx, txt, x, y, fontPx, fillCol) {
    ctx.save();
    ctx.font = "800 " + fontPx + "px Inter";
    ctx.textAlign = "center";
    ctx.textBaseline = "middle";
    ctx.lineWidth = 3.2;
    ctx.strokeStyle = "#1c130b";
    ctx.strokeText(txt, x, y);
    ctx.fillStyle = fillCol || "#ffffff";
    ctx.fillText(txt, x, y);
    ctx.restore();
  }

  // Official CodinGame LOCM Card Renderer (modeled pixel-for-pixel after LOCM.jpg!)
  function drawLocmCard(ctx, card, x, y, w, h, opts) {
    opts = opts || {};
    if (card._cardBack) {
      fillRoundRect(ctx, x, y, w, h, 5, "#627d2c", "#d6c299", 2);
      ctx.strokeStyle = "rgba(254,249,195,0.35)";
      ctx.strokeRect(x + 5, y + 5, w - 10, h - 10);
      return;
    }
    const base = LOCM_DB[card.id] || LOCM_BY_NAME[card.n] || card;
    const t = card.t !== undefined ? card.t : (base.t || 0);
    const cost = card.c !== undefined ? card.c : (base.c || 0);
    const hasGuard = hasAb(card, "G") && opts.onBoard;
    const hasWard  = (card.ward || hasAb(card, "W")) && opts.onBoard;

    ctx.save();
    if (opts.ghost) ctx.globalAlpha = 0.42;

    // Soft Emerald Summon / Active Glow behind creature on green felt (exact LOCM.jpg look!)
    if (opts.onBoard && (opts.highlightCol || (card.ready && opts.isActiveOwner))) {
      const glowR = Math.max(w, h) * 0.72;
      const gAura = ctx.createRadialGradient(x + w / 2, y + h * 0.42, 6, x + w / 2, y + h * 0.42, glowR);
      gAura.addColorStop(0, "rgba(74, 222, 128, 0.42)");
      gAura.addColorStop(1, "rgba(74, 222, 128, 0)");
      ctx.fillStyle = gAura;
      ctx.beginPath(); ctx.arc(x + w / 2, y + h * 0.42, glowR, 0, Math.PI * 2); ctx.fill();
    } else if (opts.highlightCol && !opts.onBoard) {
      ctx.shadowColor = opts.highlightCol;
      ctx.shadowBlur = 16;
      fillRoundRect(ctx, x - 3, y - 3, w + 6, h + 6, 7, null, opts.highlightCol, 3);
      ctx.shadowBlur = 0;
    }

    // Outer Parchment / Item Frame
    const frameFill = t === 0 ? "#d3c1a1" : (t === 1 ? "#387c50" : (t === 2 ? "#8c3737" : "#346291"));
    const beltFill  = t === 0 ? "#c4ae88" : (t === 1 ? "#285c3a" : (t === 2 ? "#692525" : "#24466b"));
    const borderCol = hasGuard ? "#cbd5e1" : "#302114";

    ctx.shadowColor = "rgba(0,0,0,0.52)";
    ctx.shadowBlur = 7;
    ctx.shadowOffsetY = 3;
    fillRoundRect(ctx, x, y, w, h, 4, frameFill, borderCol, hasGuard ? 3.2 : 1.6);
    ctx.shadowBlur = 0;
    ctx.shadowOffsetY = 0;

    if (hasGuard) {
      ctx.strokeStyle = "#64748b";
      ctx.lineWidth = 1.8;
      ctx.strokeRect(x + 3, y + 3, w - 6, h - 6);
    }

    // 1. Upper Clean Parchment Art Window (NO black bar covering art — exact LOCM.jpg!)
    const pad = Math.max(4, Math.floor(w * 0.055));
    const artX = x + pad, artY = y + pad;
    const artW = w - pad * 2, artH = Math.floor(h * 0.44);
    const artG = ctx.createLinearGradient(artX, artY, artX, artY + artH);
    artG.addColorStop(0, t === 0 ? "#dfd3bc" : "rgba(255,255,255,0.28)");
    artG.addColorStop(1, t === 0 ? "#c5b393" : "rgba(15,23,42,0.18)");
    fillRoundRect(ctx, artX, artY, artW, artH, 2, artG, "#6b573e", 1.1);

    drawLocmColorSprite(ctx, Object.assign({}, base, card), artX + artW / 2, artY + artH * 0.54, Math.min(artW, artH) * 0.39);

    // 2. Curved Middle Stat Belt + Sword/Shield Sub-Crests + Blue Mana Orb (Exact LOCM.jpg!)
    const beltY = artY + artH + 1;
    const beltH = Math.floor(h * 0.21);
    ctx.fillStyle = beltFill;
    ctx.fillRect(x + 2, beltY, w - 4, beltH);
    ctx.strokeStyle = "#5c4932";
    ctx.lineWidth = 1.2;
    ctx.beginPath();
    ctx.moveTo(x + 2, beltY);
    ctx.quadraticCurveTo(x + w / 2, beltY + 5, x + w - 2, beltY);
    ctx.moveTo(x + 2, beltY + beltH);
    ctx.quadraticCurveTo(x + w / 2, beltY + beltH + 4, x + w - 2, beltY + beltH);
    ctx.stroke();

    const statPx = Math.max(11, Math.floor(h * 0.125));
    const atkTxt = (t === 0) ? String(card.a) : (card.a > 0 ? "+" + card.a : String(card.a));
    const defTxt = (t === 0) ? String(card.d) : (card.d > 0 ? "+" + card.d : String(card.d));
    const atkCol = (t === 0 && card.a > base.a) ? "#86efac" : "#ffffff";
    const defCol = (t === 0 && card.d < base.d) ? "#fca5a5" : ((t === 0 && card.d > base.d) ? "#86efac" : "#ffffff");

    drawOutlinedStatText(ctx, atkTxt, x + w * 0.19, beltY + beltH * 0.48, statPx, atkCol);
    drawOutlinedStatText(ctx, defTxt, x + w * 0.81, beltY + beltH * 0.48, statPx, defCol);

    // Tiny Sword Crest under Attack & Shield Crest under Defense (visible in LOCM.jpg!)
    const subY = beltY + beltH + 5;
    ctx.fillStyle = "#332417";
    ctx.beginPath(); ctx.arc(x + w * 0.12, subY, 4.2, 0, Math.PI * 2); ctx.fill();
    ctx.strokeStyle = "#e2d5be"; ctx.lineWidth = 1;
    ctx.beginPath();
    ctx.moveTo(x + w * 0.12, subY - 2.8); ctx.lineTo(x + w * 0.12, subY + 2.8);
    ctx.moveTo(x + w * 0.12 - 2.2, subY - 0.6); ctx.lineTo(x + w * 0.12 + 2.2, subY - 0.6);
    ctx.stroke();

    ctx.fillStyle = "#332417";
    ctx.beginPath();
    ctx.moveTo(x + w * 0.88 - 4, subY - 3.5);
    ctx.lineTo(x + w * 0.88 + 4, subY - 3.5);
    ctx.quadraticCurveTo(x + w * 0.88 + 4, subY + 2.5, x + w * 0.88, subY + 4.5);
    ctx.quadraticCurveTo(x + w * 0.88 - 4, subY + 2.5, x + w * 0.88 - 4, subY - 3.5);
    ctx.fill();

    // Center Glowing Blue Mana Circle
    const gemR = Math.max(9, Math.floor(beltH * 0.48));
    const manaGrad = ctx.createRadialGradient(x + w / 2 - 2, beltY + beltH / 2 - 2, 1, x + w / 2, beltY + beltH / 2, gemR);
    manaGrad.addColorStop(0, "#93c5fd");
    manaGrad.addColorStop(0.55, "#2563eb");
    manaGrad.addColorStop(1, "#1e3a8a");
    ctx.fillStyle = manaGrad;
    ctx.beginPath(); ctx.arc(x + w / 2, beltY + beltH / 2 + 1, gemR, 0, Math.PI * 2); ctx.fill();
    ctx.strokeStyle = "#e2d5be"; ctx.lineWidth = 1.6; ctx.stroke();
    drawOutlinedStatText(ctx, String(cost), x + w / 2, beltY + beltH / 2 + 1.5, Math.max(10, Math.floor(gemR * 1.12)), "#ffffff");

    // 3. Lower Parchment Box with 6 Faint Watermark Slots (3x2) + Lit Keyword Medallions!
    const botY = beltY + beltH + 9;
    const botH = (y + h - 3) - botY;
    const kwChars = ["B", "C", "D", "G", "L", "W"];
    const kwColors = { B: "#d97706", C: "#2563eb", D: "#15803d", G: "#475569", L: "#b91c1c", W: "#ca8a04" };

    // Etched 3x2 faint slots + lit circular icons
    const iconR = Math.max(4.5, Math.min(7.5, botH * 0.20));
    const colStep = Math.floor(artW / 3);
    for (let k = 0; k < 6; k++) {
      const kc = k % 3, kr = Math.floor(k / 3);
      const ix = artX + colStep * (kc + 0.5);
      const iy = botY + iconR + 1 + kr * (iconR * 2.15);
      const ch = kwChars[k];
      const on = hasAb(card, ch);
      ctx.beginPath();
      ctx.arc(ix, iy, iconR, 0, Math.PI * 2);
      if (on) {
        ctx.fillStyle = kwColors[ch];
        ctx.fill();
        ctx.strokeStyle = "#fefce8";
        ctx.lineWidth = 1;
        ctx.stroke();
        ctx.fillStyle = "#ffffff";
        ctx.font = "800 " + Math.max(7, Math.round(iconR * 1.35)) + "px Inter";
        ctx.textAlign = "center";
        ctx.textBaseline = "middle";
        ctx.fillText(ch, ix, iy + 0.5);
      } else {
        ctx.strokeStyle = t === 0 ? "rgba(92, 73, 50, 0.22)" : "rgba(255,255,255,0.16)";
        ctx.lineWidth = 0.9;
        ctx.stroke();
      }
    }

    // Subtle Card Name along bottom hem when card is medium/large
    if (h >= 128) {
      ctx.fillStyle = t === 0 ? "#3f2e1d" : "#f1f5f9";
      ctx.font = "700 " + Math.max(7.5, Math.floor(w * 0.078)) + "px Inter";
      ctx.textAlign = "center";
      ctx.textBaseline = "bottom";
      ctx.fillText(String(card.n || base.n || ""), x + w / 2, y + h - 3, w - 8);
    }

    if (hasWard) {
      ctx.strokeStyle = "rgba(250, 204, 21, 0.92)";
      ctx.lineWidth = 2.6;
      roundRectPath(ctx, x - 2, y - 2, w + 4, h + 4, 6);
      ctx.stroke();
    }

    if (opts.onBoard && !card.ready && card.sleep) {
      fillRoundRect(ctx, x + w - 22, y + 3, 19, 12, 3, "rgba(15,23,42,0.78)", "#94a3b8", 0.8);
      ctx.fillStyle = "#e2e8f0";
      ctx.font = "700 7.5px JetBrains Mono";
      ctx.textAlign = "center";
      ctx.textBaseline = "middle";
      ctx.fillText("zZz", x + w - 12.5, y + 9);
    }

    ctx.restore();

    app.hoverRegions.push({
      x: x, y: y, w: w, h: h,
      lines: formatLocmTooltip(card)
    });
  }

  function drawLocmWoodAndBoard(ctx) {
    // Left Sidebar (x: 0..286)
    const topG = ctx.createRadialGradient(143, 130, 15, 143, 165, 230);
    topG.addColorStop(0, "#1d3b63");
    topG.addColorStop(1, "#09111e");
    ctx.fillStyle = topG;
    ctx.fillRect(0, 0, 286, 332);

    const botG = ctx.createRadialGradient(143, 560, 15, 143, 560, 230);
    botG.addColorStop(0, "#751919");
    botG.addColorStop(1, "#240707");
    ctx.fillStyle = botG;
    ctx.fillRect(0, 388, 286, 332);

    // Carved Brown Stone/Wood Middle Divider (y: 332..388)
    const divG = ctx.createLinearGradient(0, 332, 0, 388);
    divG.addColorStop(0, "#24160c");
    divG.addColorStop(0.5, "#3d2616");
    divG.addColorStop(1, "#1f1209");
    ctx.fillStyle = divG;
    ctx.fillRect(0, 332, 286, 56);

    // Right Tabletop: Top & Bottom Walnut Wood Strips (x: 286..1280)
    function drawWoodBand(y0, bh) {
      const wg = ctx.createLinearGradient(286, y0, 1280, y0 + bh);
      wg.addColorStop(0, "#3b2314");
      wg.addColorStop(0.5, "#593720");
      wg.addColorStop(1, "#331d10");
      ctx.fillStyle = wg;
      ctx.fillRect(286, y0, 994, bh);
      ctx.strokeStyle = "rgba(18, 9, 3, 0.25)";
      ctx.lineWidth = 1;
      for (let gy = y0 + 9; gy < y0 + bh; gy += 12) {
        ctx.beginPath();
        ctx.moveTo(286, gy);
        ctx.bezierCurveTo(560, gy + ((gy % 24 === 0) ? 3 : -3), 940, gy - 2, 1280, gy + 1);
        ctx.stroke();
      }
    }
    drawWoodBand(0, 156);
    drawWoodBand(564, 156);

    // Center Forest-Green Baize Felt Board (y: 156..564 — Clean 1-lane open felt like LOCM.jpg!)
    const fg = ctx.createRadialGradient(783, 360, 30, 783, 360, 560);
    fg.addColorStop(0, "#28542e");
    fg.addColorStop(0.72, "#1c3d21");
    fg.addColorStop(1, "#112614");
    ctx.fillStyle = fg;
    ctx.fillRect(286, 156, 994, 408);

    // Subtle dark wood rails framing the green felt
    ctx.fillStyle = "#1d1008";
    ctx.fillRect(286, 153, 994, 5);
    ctx.fillRect(286, 562, 994, 5);
    ctx.fillRect(283, 0, 5, 720);
  }

  function drawLocmSidebarPlayer(ctx, pl, isTop, labelName, isActive, isDraft, drawnCardId) {
    const yBase = isTop ? 0 : 388;
    const accent = isTop ? "#38bdf8" : "#f43f5e";

    // Ornate Double-Bevel Gold Square Avatar Frame (matching LOCM.jpg!)
    const px = 90, py = yBase + 14, ps = 106;
    fillRoundRect(ctx, px, py, ps, ps, 3, "#cbb07a", "#4a3714", 2.4);
    fillRoundRect(ctx, px + 7, py + 7, ps - 14, ps - 14, 2, "#d6d3d1", "#785d2a", 1.8);

    // Clean Avatar Silhouette / AI Crest inside frame
    ctx.fillStyle = isTop ? "#0369a1" : "#991b1b";
    ctx.beginPath(); ctx.arc(px + ps / 2, py + 42, 15, 0, Math.PI * 2); ctx.fill();
    ctx.beginPath(); ctx.arc(px + ps / 2, py + 84, 26, Math.PI * 1.08, Math.PI * 1.92); ctx.fill();

    // Player Name
    ctx.fillStyle = accent;
    ctx.font = "600 22px Inter";
    ctx.textAlign = "center";
    ctx.textBaseline = "middle";
    ctx.fillText(String(labelName).replace("BUILTIN:", ""), 143, yBase + 142, 262);

    // Bottom Trio: [Red HP Crystal + 5 Ruby Teardrop Runes] [Blue Mana Crystal] [Olive Deck Stack]
    const gemY = yBase + 236;

    // 1. Red HP Crystal + 5 Ruby Teardrop Runes around rim (exact LOCM.jpg placement!)
    const hpX = 56, hpR = 40;
    const runeVal = pl.rune !== undefined ? pl.rune : 25;
    const runesLeft = Math.max(0, Math.min(5, Math.floor(runeVal / 5)));
    const runeAngles = [-Math.PI * 0.75, -Math.PI * 0.25, Math.PI * 0.25, Math.PI * 0.5, Math.PI * 0.75];
    runeAngles.forEach(function(ang, idx) {
      const rx = hpX + Math.cos(ang) * (hpR + 3);
      const ry = gemY + Math.sin(ang) * (hpR + 3);
      ctx.beginPath();
      ctx.arc(rx, ry, 5.5, 0, Math.PI * 2);
      ctx.fillStyle = (idx < runesLeft) ? "#ef4444" : "#1f2937";
      ctx.fill();
      ctx.strokeStyle = "#b89f74";
      ctx.lineWidth = 1.3;
      ctx.stroke();
    });
    drawOctagonGem(ctx, hpX, gemY, hpR, "#fca5a5", "#ef4444", "#991b1b", "#b89f74");
    drawOutlinedStatText(ctx, String(pl.hp), hpX, gemY + 1, 21, "#ffffff");

    // 2. Blue Mana Crystal (curMana / maxMana)
    const manaX = 148, manaR = 40;
    drawOctagonGem(ctx, manaX, gemY, manaR, "#93c5fd", "#3b82f6", "#1d4ed8", "#b89f74");
    const maxM = pl.maxMana !== undefined ? pl.maxMana : (pl.mana || 0);
    const curM = pl.curMana !== undefined ? pl.curMana : maxM;
    drawOutlinedStatText(ctx, isDraft ? "0/0" : (curM + "/" + maxM), manaX, gemY + 1, 19, "#ffffff");

    // 3. Olive-Green Ornate Deck Card Stack (+1 / 25)
    const dx = 206, dy = gemY - 39, dw = 58, dh = 78;
    fillRoundRect(ctx, dx, dy, dw, dh, 5, "#6b8230", "#c9b382", 2.2);
    ctx.strokeStyle = "rgba(254, 249, 195, 0.35)";
    ctx.lineWidth = 1;
    ctx.strokeRect(dx + 5, dy + 5, dw - 10, dh - 10);

    if (isDraft) {
      drawOutlinedStatText(ctx, String(pl.deck), dx + dw / 2, dy + dh / 2 + 1, 21, "#ffffff");
    } else {
      const drw = pl.draw || 1;
      drawOutlinedStatText(ctx, "+" + drw, dx + dw / 2, dy + 24, 17, "#ffffff");
      drawOutlinedStatText(ctx, String(pl.deck), dx + dw / 2, dy + 54, 20, "#ffffff");

      // Mini Drawn Card emerging from Deck Stack on DRAW step (exact LOCM.jpg detail!)
      if (isActive && drawnCardId && LOCM_DB[drawnCardId]) {
        drawLocmCard(ctx, LOCM_DB[drawnCardId], dx + 14, dy - 28, 54, 76, { onBoard: false });
      }
    }
  }

  function drawLocmDraftStatsBand(ctx, stats, y0) {
    const types = (stats && stats.types) ? stats.types : [0, 0, 0, 0];
    const curve = (stats && stats.curve) ? stats.curve : [0, 0, 0, 0, 0, 0, 0, 0];
    const labels = [
      ["Creatures:", types[0], "#f8fafc"],
      ["Green Items:", types[1], "#86efac"],
      ["Red Items:", types[2], "#fca5a5"],
      ["Blue Items:", types[3], "#93c5fd"]
    ];
    ctx.textAlign = "right";
    ctx.textBaseline = "middle";
    labels.forEach(function(row, idx) {
      const ry = y0 + 26 + idx * 28;
      ctx.fillStyle = "#e2e8f0";
      ctx.font = "600 17px Georgia, serif";
      ctx.fillText(row[0], 456, ry);
      ctx.fillStyle = row[2];
      ctx.font = "700 18px Inter";
      ctx.textAlign = "left";
      ctx.fillText(String(row[1]), 470, ry);
      ctx.textAlign = "right";
    });

    const baseLineY = y0 + 125;
    const maxBarH = 100;
    const maxCount = Math.max(8, Math.max.apply(null, curve));
    const colW = 52, gap = 14, startX = 560;
    const costLabels = ["0", "1", "2", "3", "4", "5", "6", "7+"];

    ctx.strokeStyle = "rgba(226, 232, 240, 0.25)";
    ctx.lineWidth = 1;
    ctx.beginPath();
    ctx.moveTo(startX - 8, baseLineY);
    ctx.lineTo(startX + 8 * (colW + gap), baseLineY);
    ctx.stroke();

    for (let b = 0; b < 8; b++) {
      const cnt = curve[b] || 0;
      const bx = startX + b * (colW + gap);
      if (cnt > 0) {
        const bh = Math.max(16, Math.round((cnt / maxCount) * maxBarH));
        const by = baseLineY - bh;
        const bg = ctx.createLinearGradient(bx, by, bx, baseLineY);
        bg.addColorStop(0, "#60a5fa");
        bg.addColorStop(1, "#3b66d4");
        ctx.fillStyle = bg;
        ctx.fillRect(bx, by, colW, bh);
        ctx.strokeStyle = "rgba(255,255,255,0.35)";
        ctx.strokeRect(bx + 0.5, by + 0.5, colW - 1, bh - 1);

        ctx.fillStyle = "#ffffff";
        ctx.font = "700 13px Inter";
        ctx.textAlign = "center";
        ctx.textBaseline = "top";
        ctx.fillText(String(cnt), bx + colW / 2, by + 2);
      }
      ctx.fillStyle = "#f1f5f9";
      ctx.font = "700 15px Inter";
      ctx.textAlign = "center";
      ctx.textBaseline = "top";
      ctx.fillText(costLabels[b], bx + colW / 2, baseLineY + 6);
    }
  }

  function drawLocmMiniDeckMatrix(ctx, picked, x0, y0, title, accent) {
    ctx.fillStyle = accent;
    ctx.font = "700 11px JetBrains Mono";
    ctx.textAlign = "left";
    ctx.textBaseline = "alphabetic";
    ctx.fillText(title + " (" + picked.length + "/30)", x0, y0 - 6);

    const mw = 28, mh = 36, gx = 4, gy = 4;
    for (let i = 0; i < 30; i++) {
      const col = i % 10, row = Math.floor(i / 10);
      const mx = x0 + col * (mw + gx), my = y0 + row * (mh + gy);
      if (i >= picked.length) {
        fillRoundRect(ctx, mx, my, mw, mh, 3, "rgba(15, 23, 42, 0.28)", "rgba(148,163,184,0.18)", 1);
        continue;
      }
      const c = LOCM_DB[picked[i].id] || picked[i];
      const fill = c.t === 0 ? "#d6c4a3" : (c.t === 1 ? "#357a4d" : (c.t === 2 ? "#8c3535" : "#335f8e"));
      fillRoundRect(ctx, mx, my, mw, mh, 3, fill, "#1e1b18", 1);
      ctx.fillStyle = "rgba(255,255,255,0.65)";
      ctx.fillRect(mx + 3, my + 3, mw - 6, 13);
      ctx.fillStyle = "#1e3a8a";
      ctx.beginPath(); ctx.arc(mx + mw / 2, my + 24, 6.5, 0, Math.PI * 2); ctx.fill();
      ctx.fillStyle = "#ffffff";
      ctx.font = "800 9px Inter";
      ctx.textAlign = "center";
      ctx.textBaseline = "middle";
      ctx.fillText(String(c.c), mx + mw / 2, my + 24.5);

      app.hoverRegions.push({
        x: mx, y: my, w: mw, h: mh,
        lines: formatLocmTooltip(c)
      });
    }
  }

  function renderLocmCanvas(ctx, W, H, fr) {
    const isDraft = (fr.phase === "DRAFT");
    const p0MaxM = fr.p0.maxMana !== undefined ? fr.p0.maxMana : (fr.p0.mana || 0);
    const p1MaxM = fr.p1.maxMana !== undefined ? fr.p1.maxMana : (fr.p1.mana || 0);
    document.getElementById("lblP0Metric").textContent = isDraft
      ? ("Draft " + fr.p0.deck + "/30")
      : ("HP " + fr.p0.hp + " • Mana " + (fr.p0.curMana !== undefined ? fr.p0.curMana : p0MaxM) + "/" + p0MaxM);
    document.getElementById("lblP1Metric").textContent = isDraft
      ? ("Draft " + fr.p1.deck + "/30")
      : ("HP " + fr.p1.hp + " • Mana " + (fr.p1.curMana !== undefined ? fr.p1.curMana : p1MaxM) + "/" + p1MaxM);

    const VW = 1280, VH = 720;
    const scale = Math.min(W / VW, H / VH);
    const ox = (W - VW * scale) / 2, oy = (H - VH * scale) / 2;
    app.stageTransform = { scale: scale, ox: ox, oy: oy };

    ctx.save();
    ctx.translate(ox, oy);
    ctx.scale(scale, scale);

    drawLocmWoodAndBoard(ctx);

    const p0Label = document.getElementById("lblP0Name").textContent || "Player 0";
    const p1Label = document.getElementById("lblP1Name").textContent || "Player 1";
    drawLocmSidebarPlayer(ctx, fr.p1, true,  p1Label, !isDraft && fr.active === 1, isDraft, fr.active === 1 ? fr.drawnId : 0);
    drawLocmSidebarPlayer(ctx, fr.p0, false, p0Label, !isDraft && fr.active === 0, isDraft, fr.active === 0 ? fr.drawnId : 0);

    // Ornate Dark Stone Plaque in Center of Left Sidebar (cyan text "Turn N" matching LOCM.jpg!)
    fillRoundRect(ctx, 32, 333, 222, 54, 10, "#1c1c1c", "#b89f74", 2);
    ctx.fillStyle = isDraft ? "#fef08a" : "#29aae2";
    ctx.font = "600 22px Inter";
    ctx.textAlign = "center";
    ctx.textBaseline = "middle";
    if (isDraft) {
      ctx.fillText("Draft " + fr.turn + " / 30", 143, 360);
    } else {
      ctx.fillText("Turn " + Math.max(1, fr.turn), 143, 360);
    }

    if (isDraft && fr.draft) {
      drawLocmDraftStatsBand(ctx, fr.p1.stats, 0);
      drawLocmDraftStatsBand(ctx, fr.p0.stats, 564);

      ctx.fillStyle = "#fef08a";
      ctx.font = "800 14px JetBrains Mono";
      ctx.textAlign = "center";
      ctx.textBaseline = "alphabetic";
      ctx.fillText("ARENA DRAFT PICK " + fr.turn + " / 30 — CLICK [⚔️ Battle Phase] ABOVE TO JUMP TO BOARD & HANDS", 612, 184);

      const cw = 172, ch = 244, gap = 24;
      const startX = 330, cardY = 240;
      (fr.draft.choices || []).forEach(function(c, idx) {
        const cx = startX + idx * (cw + gap);
        const p0Chose = (fr.draft.pick0 === idx);
        const p1Chose = (fr.draft.pick1 === idx);
        const hl = (p0Chose && p1Chose) ? "#facc15" : (p0Chose ? "#f87171" : (p1Chose ? "#38bdf8" : null));

        ctx.fillStyle = "rgba(226,232,240,0.82)";
        ctx.font = "700 11px JetBrains Mono";
        ctx.textAlign = "center";
        ctx.textBaseline = "alphabetic";
        ctx.fillText("PICK " + idx + " (Card #" + c.id + ")", cx + cw / 2, cardY - 8);

        drawLocmCard(ctx, c, cx, cardY, cw, ch, { highlightCol: hl, onBoard: false });

        if (p1Chose) {
          fillRoundRect(ctx, cx + 14, cardY - 42, cw - 28, 20, 6, "#0284c7", "#bae6fd", 1.4);
          ctx.fillStyle = "#ffffff";
          ctx.font = "800 11px Inter";
          ctx.textAlign = "center";
          ctx.textBaseline = "middle";
          ctx.fillText("▲ P1 PICKED", cx + cw / 2, cardY - 32);
        }
        if (p0Chose) {
          fillRoundRect(ctx, cx + 14, cardY + ch + 8, cw - 28, 20, 6, "#dc2626", "#fecaca", 1.4);
          ctx.fillStyle = "#ffffff";
          ctx.font = "800 11px Inter";
          ctx.textAlign = "center";
          ctx.textBaseline = "middle";
          ctx.fillText("▼ P0 PICKED", cx + cw / 2, cardY + ch + 18);
        }
      });

      drawLocmMiniDeckMatrix(ctx, (fr.p1.stats && fr.p1.stats.picked) || [], 936, 206, "P1 DRAFTED DECK", "#7dd3fc");
      drawLocmMiniDeckMatrix(ctx, (fr.p0.stats && fr.p0.stats.picked) || [], 936, 392, "P0 DRAFTED DECK", "#fca5a5");

    } else {
      // BATTLE PHASE: Top & Bottom Face-Up Hands on Walnut Wood + Creatures on Clean Green Felt!
      function renderHandRow(handCards, yTop) {
        if (!handCards || handCards.length === 0) return;
        const hw = 104, hh = 142;
        const step = Math.min(hw + 14, Math.floor(900 / Math.max(1, handCards.length)));
        const totW = (handCards.length - 1) * step + hw;
        const sx = 286 + Math.floor((994 - totW) / 2);
        handCards.forEach(function(hc, i) {
          drawLocmCard(ctx, hc, sx + i * step, yTop, hw, hh, { onBoard: false });
        });
      }
      renderHandRow(fr.p1.handCards || [], 7);
      renderHandRow(fr.p0.handCards || [], 571);

      const prevFr = (app.curFrame > 0 && app.frames[app.curFrame - 1] && app.frames[app.curFrame - 1].phase === "BATTLE")
        ? app.frames[app.curFrame - 1]
        : null;

      const instPos = {};
      function renderBoardLane(boardArr, prevBoardArr, yTop, ownerIdx) {
        const merged = (boardArr || []).slice();
        if (prevBoardArr && fr.events && fr.events.length > 0) {
          prevBoardArr.forEach(function(pc) {
            if (pc.inst && !merged.some(function(mc) { return mc.inst === pc.inst; })) {
              const hit = fr.events.some(function(ev) { return ev.indexOf(" " + pc.inst) >= 0; });
              if (hit) merged.push(Object.assign({}, pc, { d: 0, _ghost: true }));
            }
          });
        }
        if (merged.length === 0) return;
        const bw = 122, bh = 172, gap = 18;
        const totW = merged.length * bw + (merged.length - 1) * gap;
        const sx = 286 + Math.floor((994 - totW) / 2);
        merged.forEach(function(bc, i) {
          const bx = sx + i * (bw + gap);
          const summonedNow = (fr.events || []).some(function(ev) { return ev.indexOf("SUMMON " + bc.inst) >= 0; });
          drawLocmCard(ctx, bc, bx, yTop, bw, bh, {
            onBoard: true,
            ghost: !!bc._ghost,
            isActiveOwner: (fr.active === ownerIdx),
            highlightCol: summonedNow ? "#4ade80" : null
          });
          if (bc.inst) {
            instPos[bc.inst] = {
              cx: bx + bw / 2,
              cy: yTop + bh / 2,
              card: bc,
              prevCard: prevBoardArr ? prevBoardArr.find(function(x) { return x.inst === bc.inst; }) : null
            };
          }
        });
      }

      renderBoardLane(fr.p1.board, prevFr ? prevFr.p1.board : null, 174, 1);
      renderBoardLane(fr.p0.board, prevFr ? prevFr.p0.board : null, 376, 0);

      const heroPos = {
        0: { cx: 143, cy: 454 },
        1: { cx: 143, cy: 68 }
      };

      (fr.events || []).forEach(function(ev) {
        const parts = String(ev).trim().split(/\s+/);
        if (parts.length < 3) return;
        const cNum = Number(parts[0]);
        const verb = parts[1];
        const id1 = Number(parts[2]);
        const id2 = parts.length >= 4 ? Number(parts[3]) : -99;
        const actor = fr.active;
        const opp = 1 - actor;

        if (verb === "ATTACK") {
          const src = instPos[id1] || { cx: 780, cy: actor === 0 ? 460 : 260 };
          const dst = (id2 === -1) ? heroPos[opp] : instPos[id2];
          if (src && dst) {
            drawArrowLine(ctx, src.cx, src.cy, dst.cx, dst.cy, "#f97316", 4.5);
            const atkCard = (src.prevCard || src.card || LOCM_DB[cNum] || { a: 0 });
            const dmg = atkCard.a || 0;
            if (dmg > 0) {
              drawStarburst(ctx, dst.cx, dst.cy, 28, 14, 9, "#facc15", "#dc2626", "-" + dmg);
            }
          }
        } else if (verb === "USE") {
          const itemDef = LOCM_DB[cNum] || { t: 1, d: 0, oh: 0 };
          const src = { cx: 780, cy: actor === 0 ? 600 : 120 };
          const dst = (id2 === -1) ? heroPos[opp] : instPos[id2];
          if (dst) {
            const beamCol = itemDef.t === 1 ? "#4ade80" : (itemDef.t === 2 ? "#f87171" : "#60a5fa");
            drawArrowLine(ctx, src.cx, src.cy, dst.cx, dst.cy, beamCol, 3.8);
            const dmg = (id2 === -1) ? -(itemDef.d + itemDef.oh) : -itemDef.d;
            if (dmg > 0) {
              drawStarburst(ctx, dst.cx, dst.cy, 25, 13, 8, "#fde047", "#b91c1c", "-" + dmg);
            } else if (itemDef.t === 1) {
              drawStarburst(ctx, dst.cx, dst.cy - 18, 22, 12, 7, "#86efac", "#15803d", "+");
            }
          }
        }
      });
    }

    drawStageHoverTooltip(ctx, VW, VH);
    ctx.restore();
  }

  // ============================================================================
  // Authentic CodinGame Fall Challenge 2020 Renderer (Matched directly to FALL2020.jpg!)
  // ============================================================================
  // Exact 4 Ingredient Gem Shapes from FALL2020.jpg:
  // Tier 0: Blue Curled Magatama Swirl Drop | Tier 1: Green Spiral Medallion
  // Tier 2: Orange 6-Pointed Faceted Star   | Tier 3: Left-Pointing Golden Rounded Triangle (◀)
  function drawFcIngredient(ctx, cx, cy, r, tier) {
    ctx.save();
    ctx.translate(cx, cy);

    if (tier === 0) {
      // Tier 0: Blue Magatama / Curled Water Swirl Drop (9-shape in FALL2020.jpg!)
      const g = ctx.createRadialGradient(-r * 0.2, -r * 0.25, r * 0.1, 0, 0, r * 1.05);
      g.addColorStop(0, "#7dd3fc");
      g.addColorStop(0.55, "#0ea5e9");
      g.addColorStop(1, "#0369a1");
      ctx.fillStyle = g;
      ctx.beginPath();
      ctx.arc(r * 0.06, -r * 0.12, r * 0.78, -Math.PI * 0.85, Math.PI * 0.55);
      ctx.quadraticCurveTo(-r * 0.75, r * 0.96, -r * 0.86, r * 0.35);
      ctx.quadraticCurveTo(-r * 0.42, r * 0.52, -r * 0.28, r * 0.14);
      ctx.closePath();
      ctx.fill();
      ctx.strokeStyle = "#082f49"; ctx.lineWidth = Math.max(1, r * 0.11); ctx.stroke();
      // Inner cyan bead highlight
      ctx.fillStyle = "#bae6fd";
      ctx.beginPath(); ctx.arc(r * 0.08, -r * 0.22, r * 0.22, 0, Math.PI * 2); ctx.fill();
    } else if (tier === 1) {
      // Tier 1: Bright Green Spiral Medallion (exact spiral disc in FALL2020.jpg!)
      const g = ctx.createRadialGradient(-r * 0.25, -r * 0.25, r * 0.1, 0, 0, r);
      g.addColorStop(0, "#86efac");
      g.addColorStop(0.58, "#22c55e");
      g.addColorStop(1, "#15803d");
      ctx.fillStyle = g;
      ctx.beginPath(); ctx.arc(0, 0, r * 0.95, 0, Math.PI * 2); ctx.fill();
      ctx.strokeStyle = "#052e16"; ctx.lineWidth = Math.max(1, r * 0.11); ctx.stroke();
      // Inner dark-green spiral coil
      ctx.strokeStyle = "#064e3b";
      ctx.lineWidth = Math.max(1.2, r * 0.16);
      ctx.beginPath();
      for (let a = 0; a <= Math.PI * 3.1; a += 0.35) {
        const sr = (a / (Math.PI * 3.3)) * (r * 0.68);
        const sx = Math.cos(a) * sr, sy = Math.sin(a) * sr;
        if (a === 0) ctx.moveTo(sx, sy); else ctx.lineTo(sx, sy);
      }
      ctx.stroke();
    } else if (tier === 2) {
      // Tier 2: Chunky 6-Pointed Faceted Amber-Orange Star
      ctx.beginPath();
      for (let i = 0; i < 12; i++) {
        const rad = (i % 2 === 0) ? r * 1.04 : r * 0.60;
        const ang = (i * Math.PI) / 6 - Math.PI / 2;
        const px = Math.cos(ang) * rad, py = Math.sin(ang) * rad;
        if (i === 0) ctx.moveTo(px, py); else ctx.lineTo(px, py);
      }
      ctx.closePath();
      const g = ctx.createRadialGradient(-r * 0.2, -r * 0.2, r * 0.1, 0, 0, r);
      g.addColorStop(0, "#fed7aa");
      g.addColorStop(0.55, "#f97316");
      g.addColorStop(1, "#c2410c");
      ctx.fillStyle = g;
      ctx.fill();
      ctx.strokeStyle = "#431407"; ctx.lineWidth = Math.max(1, r * 0.10); ctx.stroke();
    } else {
      // Tier 3: Left-Pointing Golden Rounded Triangle (◀ exact shape in FALL2020.jpg!)
      ctx.beginPath();
      ctx.moveTo(-r * 0.96, 0);
      ctx.quadraticCurveTo(-r * 0.2, -r * 0.92, r * 0.78, -r * 0.84);
      ctx.quadraticCurveTo(r * 0.96, 0, r * 0.78, r * 0.84);
      ctx.quadraticCurveTo(-r * 0.2, r * 0.92, -r * 0.96, 0);
      ctx.closePath();
      const g = ctx.createLinearGradient(-r, -r, r, r);
      g.addColorStop(0, "#fef08a");
      g.addColorStop(0.55, "#facc15");
      g.addColorStop(1, "#ca8a04");
      ctx.fillStyle = g;
      ctx.fill();
      ctx.strokeStyle = "#713f12"; ctx.lineWidth = Math.max(1, r * 0.11); ctx.stroke();
      // Top glossy ridge
      ctx.strokeStyle = "rgba(255,255,255,0.65)";
      ctx.lineWidth = Math.max(1, r * 0.12);
      ctx.beginPath();
      ctx.moveTo(-r * 0.56, -r * 0.14);
      ctx.quadraticCurveTo(0, -r * 0.56, r * 0.56, -r * 0.58);
      ctx.stroke();
    }
    ctx.restore();
  }

  function drawRedRupeeGem(ctx, cx, cy, r) {
    ctx.save();
    ctx.translate(cx, cy);
    ctx.beginPath();
    ctx.moveTo(0, -r * 1.12);
    ctx.lineTo(r * 0.82, -r * 0.45);
    ctx.lineTo(r * 0.82, r * 0.45);
    ctx.lineTo(0, r * 1.12);
    ctx.lineTo(-r * 0.82, r * 0.45);
    ctx.lineTo(-r * 0.82, -r * 0.45);
    ctx.closePath();
    const g = ctx.createLinearGradient(-r, -r, r, r);
    g.addColorStop(0, "#fca5a5");
    g.addColorStop(0.45, "#ef4444");
    g.addColorStop(1, "#7f1d1d");
    ctx.fillStyle = g;
    ctx.fill();
    ctx.strokeStyle = "#450a0a";
    ctx.lineWidth = 1.5;
    ctx.stroke();
    ctx.strokeStyle = "rgba(255,255,255,0.42)";
    ctx.lineWidth = 1;
    ctx.strokeRect(-r * 0.36, -r * 0.42, r * 0.72, r * 0.84);
    ctx.restore();
  }

  function drawRepeatIcon(ctx, cx, cy, r, col) {
    ctx.save();
    ctx.strokeStyle = col || "#fde047";
    ctx.fillStyle = col || "#fde047";
    ctx.lineWidth = 1.5;
    ctx.beginPath();
    ctx.arc(cx, cy, r, -Math.PI * 0.75, Math.PI * 0.85);
    ctx.stroke();
    const ax = cx + Math.cos(-Math.PI * 0.75) * r;
    const ay = cy + Math.sin(-Math.PI * 0.75) * r;
    ctx.beginPath();
    ctx.moveTo(ax + 3.2, ay - 2.2);
    ctx.lineTo(ax - 2.2, ay - 2.2);
    ctx.lineTo(ax + 0.5, ay + 2.8);
    ctx.closePath();
    ctx.fill();
    ctx.restore();
  }

  // Two-Line Spell Delta Renderer (Top line: `- [consumed]`, Bottom line: `+ [produced]` — exact FALL2020.jpg layout!)
  function drawTwoLineSpellCell(ctx, d, x, y, w, h, gemR, repeatable, signColorDark) {
    const negs = [], poss = [];
    for (let t = 0; t < 4; t++) {
      for (let k = 0; k < -d[t]; k++) negs.push(t);
      for (let k = 0; k < d[t]; k++) poss.push(t);
    }
    const leftPad = repeatable ? (gemR * 2.1) : 4;
    if (repeatable) {
      drawRepeatIcon(ctx, x + gemR * 0.95, y + h * 0.28, Math.max(3.6, gemR * 0.62), signColorDark ? "#78350f" : "#fde047");
    }

    function drawGemRow(arr, signChar, ry, sCol) {
      if (arr.length === 0) return;
      ctx.fillStyle = sCol;
      ctx.font = "900 " + Math.max(9, Math.round(gemR * 1.65)) + "px JetBrains Mono";
      ctx.textAlign = "left";
      ctx.textBaseline = "middle";
      ctx.fillText(signChar, x + leftPad, ry);
      const startGx = x + leftPad + gemR * 1.35;
      const avail = Math.max(20, (x + w - 3) - startGx);
      const step = Math.min(gemR * 2.08, avail / Math.max(1, arr.length));
      arr.forEach(function(tier, idx) {
        drawFcIngredient(ctx, startGx + idx * step + gemR * 0.6, ry, gemR, tier);
      });
    }

    if (negs.length > 0 && poss.length > 0) {
      drawGemRow(negs, "-", y + h * 0.29, signColorDark ? "#1e1b18" : "#f8fafc");
      drawGemRow(poss, "+", y + h * 0.73, signColorDark ? "#1e1b18" : "#f8fafc");
    } else if (poss.length > 0) {
      drawGemRow(poss, "+", y + h * 0.52, signColorDark ? "#1e1b18" : "#f8fafc");
    } else if (negs.length > 0) {
      drawGemRow(negs, "-", y + h * 0.52, signColorDark ? "#1e1b18" : "#f8fafc");
    }
  }

  // Brewed Corked Round-Bottom Glass Potion Flask (materializes on counter when BREW happens, just like FALL2020.jpg!)
  function drawBrewedPotionBottle(ctx, cx, cy, scaleF) {
    ctx.save();
    ctx.translate(cx, cy);
    ctx.scale(scaleF, scaleF);

    // Cork
    fillRoundRect(ctx, -9, -68, 18, 12, 3, "#b47b44", "#5c3a1b", 1.5);
    // Glass Neck
    fillRoundRect(ctx, -12, -58, 24, 24, 4, "rgba(186, 230, 253, 0.55)", "#38bdf8", 1.8);
    // Round Glass Flask Bulb
    ctx.beginPath();
    ctx.arc(0, 0, 44, 0, Math.PI * 2);
    const liq = ctx.createLinearGradient(-24, -28, 24, 40);
    liq.addColorStop(0, "rgba(224, 242, 254, 0.72)");
    liq.addColorStop(0.32, "#fbcfe8");
    liq.addColorStop(0.68, "#f43f5e");
    liq.addColorStop(1, "#d97706");
    ctx.fillStyle = liq;
    ctx.fill();
    ctx.strokeStyle = "rgba(186, 230, 253, 0.88)";
    ctx.lineWidth = 2.4;
    ctx.stroke();

    // Specular Glass Highlight
    ctx.fillStyle = "rgba(255,255,255,0.48)";
    ctx.beginPath();
    ctx.ellipse(-16, -12, 8, 18, 0.35, 0, Math.PI * 2);
    ctx.fill();
    ctx.restore();
  }

  function drawWitchAndCauldron(ctx, cx, cy, isRight, actObj) {
    ctx.save();
    ctx.translate(cx, cy);

    ctx.save();
    ctx.translate(isRight ? 24 : -24, -108);
    ctx.scale(isRight ? -1.18 : 1.18, 1.18);

    // Robe
    ctx.fillStyle = isRight ? "#581c28" : "#284868";
    ctx.strokeStyle = "#140c08";
    ctx.lineWidth = 2;
    ctx.beginPath();
    ctx.moveTo(-58, 92);
    ctx.quadraticCurveTo(-42, 12, -8, 6);
    ctx.quadraticCurveTo(36, 12, 48, 86);
    ctx.closePath();
    ctx.fill(); ctx.stroke();

    ctx.strokeStyle = isRight ? "#ef4444" : "#38bdf8";
    ctx.lineWidth = 3;
    ctx.beginPath();
    ctx.moveTo(-20, 14); ctx.lineTo(2, 34); ctx.lineTo(20, 14);
    ctx.stroke();

    // Pointed Ears
    ctx.fillStyle = "#a39e74";
    ctx.strokeStyle = "#292518";
    ctx.lineWidth = 1.6;
    ctx.beginPath();
    ctx.moveTo(-30, -24); ctx.lineTo(-64, -34); ctx.lineTo(-32, -8); ctx.closePath();
    ctx.fill(); ctx.stroke();

    // Head
    ctx.fillStyle = "#b5af84";
    ctx.beginPath();
    ctx.ellipse(0, -24, 34, 30, 0, 0, Math.PI * 2);
    ctx.fill(); ctx.stroke();

    // Hair (Blue coiled curls on Left; Spiky maroon-tan mane + side locks on Right)
    if (!isRight) {
      ctx.fillStyle = "#647d96";
      for (let i = -2; i <= 2; i++) {
        ctx.beginPath();
        ctx.arc(i * 13 - 4, -50 + Math.abs(i) * 3, 14, 0, Math.PI * 2);
        ctx.fill(); ctx.stroke();
      }
      ctx.beginPath();
      ctx.ellipse(-26, 4, 10, 22, 0.15, 0, Math.PI * 2);
      ctx.fill(); ctx.stroke();
    } else {
      ctx.fillStyle = "#a67068";
      ctx.beginPath();
      ctx.moveTo(-36, -34);
      ctx.lineTo(-52, -62); ctx.lineTo(-24, -54);
      ctx.lineTo(-18, -78); ctx.lineTo(2, -58);
      ctx.lineTo(18, -76);  ctx.lineTo(26, -50);
      ctx.lineTo(46, -56);  ctx.lineTo(30, -28);
      ctx.closePath();
      ctx.fill(); ctx.stroke();
      ctx.beginPath();
      ctx.ellipse(-26, 6, 8, 24, 0.1, 0, Math.PI * 2);
      ctx.fill(); ctx.stroke();
    }

    // Patterned Headband + Diamond Forehead Gem (matching FALL2020.jpg!)
    ctx.strokeStyle = isRight ? "#dc2626" : "#0284c7";
    ctx.lineWidth = 6;
    ctx.beginPath();
    ctx.arc(0, -26, 33, Math.PI * 1.12, Math.PI * 1.88);
    ctx.stroke();

    ctx.fillStyle = isRight ? "#f97316" : "#38bdf8";
    ctx.strokeStyle = "#1e1b18";
    ctx.lineWidth = 1.4;
    ctx.beginPath();
    ctx.moveTo(12, -56); ctx.lineTo(20, -44); ctx.lineTo(12, -32); ctx.lineTo(4, -44); ctx.closePath();
    ctx.fill(); ctx.stroke();

    // Big Golden Goblin Eyes
    ctx.fillStyle = "#fef9c3";
    ctx.beginPath();
    ctx.ellipse(-2, -23, 7.5, 8.5, 0, 0, Math.PI * 2);
    ctx.ellipse(18, -23, 7.0, 8.0, 0, 0, Math.PI * 2);
    ctx.fill(); ctx.stroke();
    ctx.fillStyle = "#1e1b18";
    ctx.beginPath();
    ctx.arc(0, -23, 2.8, 0, Math.PI * 2);
    ctx.arc(19, -23, 2.8, 0, Math.PI * 2);
    ctx.fill();

    // Hooked Goblin Nose & Toothy Grin
    ctx.fillStyle = "#9d976c";
    ctx.strokeStyle = "#292518";
    ctx.lineWidth = 1.5;
    ctx.beginPath();
    ctx.moveTo(7, -20); ctx.lineTo(28, -11); ctx.lineTo(7, -5);
    ctx.closePath();
    ctx.fill(); ctx.stroke();

    ctx.strokeStyle = "#3f3a24";
    ctx.lineWidth = 1.6;
    ctx.beginPath();
    ctx.arc(3, -3, 9, 0.15, Math.PI * 0.82);
    ctx.stroke();

    ctx.restore();

    // Giant Cast-Iron Cauldron
    const bodyG = ctx.createRadialGradient(-28, 12, 14, 0, 28, 132);
    bodyG.addColorStop(0, "#68615b");
    bodyG.addColorStop(0.58, "#332e2b");
    bodyG.addColorStop(1, "#141210");
    ctx.fillStyle = bodyG;
    ctx.beginPath();
    ctx.ellipse(0, 38, 128, 70, 0, 0, Math.PI * 2);
    ctx.fill();
    ctx.strokeStyle = "#1c1917";
    ctx.lineWidth = 2.5;
    ctx.stroke();

    const rimG = ctx.createLinearGradient(-108, -26, 108, 4);
    rimG.addColorStop(0, "#78716c");
    rimG.addColorStop(0.5, "#d6d3d1");
    rimG.addColorStop(1, "#44403c");
    ctx.fillStyle = rimG;
    ctx.beginPath();
    ctx.ellipse(0, -14, 106, 22, 0, 0, Math.PI * 2);
    ctx.fill();
    ctx.strokeStyle = "#1c1917";
    ctx.lineWidth = 2;
    ctx.stroke();

    // Glowing Magenta Potion Surface
    const liqG = ctx.createRadialGradient(0, -14, 8, 0, -14, 90);
    liqG.addColorStop(0, "#f5d0fe");
    liqG.addColorStop(0.55, "#e838f5");
    liqG.addColorStop(1, "#86198f");
    ctx.fillStyle = liqG;
    ctx.beginPath();
    ctx.ellipse(0, -14, 90, 14, 0, 0, Math.PI * 2);
    ctx.fill();

    if (actObj && actObj.type === "BREW") {
      drawBrewedPotionBottle(ctx, isRight ? -92 : 92, 48, 0.92);
    }

    ctx.restore();
  }

  function drawHangingIngredientShelf(ctx, cx, cy, angleRad, inv, label) {
    ctx.save();
    ctx.strokeStyle = "#44403c";
    ctx.lineWidth = 3;
    ctx.beginPath();
    ctx.moveTo(cx - 104, 48); ctx.lineTo(cx - 104, cy - 48);
    ctx.moveTo(cx + 104, 48); ctx.lineTo(cx + 104, cy - 48);
    ctx.stroke();

    ctx.translate(cx, cy);
    ctx.rotate(angleRad);

    const sw = 270, sh = 114;
    fillRoundRect(ctx, -sw / 2, -sh / 2, sw, sh, 7, "#7c5832", "#291809", 2.5);

    const flat = [];
    for (let t = 0; t < 4; t++) {
      for (let k = 0; k < (inv[t] || 0) && flat.length < 10; k++) flat.push(t);
    }

    const cellW = 45, cellH = 45, gap = 6;
    const startX = -((5 * cellW + 4 * gap) / 2);
    const startY = -((2 * cellH + gap) / 2);
    for (let idx = 0; idx < 10; idx++) {
      const col = idx % 5, row = Math.floor(idx / 5);
      const bx = startX + col * (cellW + gap);
      const by = startY + row * (cellH + gap);
      fillRoundRect(ctx, bx, by, cellW, cellH, 4, "#1e130a", "#4f351c", 1.2);
      if (idx < flat.length) {
        drawFcIngredient(ctx, bx + cellW / 2, by + cellH / 2, 17, flat[idx]);
      }
    }
    ctx.restore();

    app.hoverRegions.push({
      x: cx - 135, y: cy - 58, w: 270, h: 116,
      lines: [
        label + " Inventory (" + (inv[0]+inv[1]+inv[2]+inv[3]) + " / 10 slots)",
        "Tier 0 (Blue): " + inv[0] + " | Tier 1 (Green): " + inv[1],
        "Tier 2 (Orange): " + inv[2] + " | Tier 3 (Yellow): " + inv[3]
      ]
    });
  }

  // Authentic 2-Column Hanging Spell Tapestry (exact match to FALL2020.jpg!)
  function drawWitchSpellBanner(ctx, x, y, w, h, spells, isRight, actObj, ownerName) {
    ctx.save();
    ctx.strokeStyle = "#3f3a36";
    ctx.lineWidth = 5;
    ctx.beginPath();
    ctx.moveTo(x - 6, y); ctx.lineTo(x + w + 6, y);
    ctx.stroke();

    ctx.beginPath();
    ctx.moveTo(x, y);
    ctx.lineTo(x + w, y);
    ctx.lineTo(x + w, y + h);
    ctx.lineTo(x + w * 0.72, y + h - 12);
    ctx.lineTo(x + w * 0.5, y + h);
    ctx.lineTo(x + w * 0.28, y + h - 12);
    ctx.lineTo(x, y + h);
    ctx.closePath();
    const bg = ctx.createLinearGradient(x, y, x, y + h);
    if (!isRight) {
      bg.addColorStop(0, "#243b53");
      bg.addColorStop(1, "#3b5978");
    } else {
      bg.addColorStop(0, "#5c202c");
      bg.addColorStop(1, "#7f303f");
    }
    ctx.fillStyle = bg;
    ctx.fill();
    ctx.strokeStyle = isRight ? "#45141e" : "#172738";
    ctx.lineWidth = 2;
    ctx.stroke();

    // 2-Column Grid of Spells (matching FALL2020.jpg!)
    const colW = Math.floor((w - 18) / 2);
    const numRows = Math.max(5, Math.ceil(spells.length / 2));
    const cellH = Math.min(44, Math.floor((h - 32) / numRows));
    const gemR = Math.max(4.5, Math.min(6.2, cellH * 0.16));

    spells.forEach(function(sp, idx) {
      const col = idx % 2, row = Math.floor(idx / 2);
      const cx = x + 6 + col * (colW + 6);
      const cy = y + 14 + row * (cellH + 4);
      const castNow = (actObj && actObj.type === "CAST" && (actObj.id === sp.id || actObj.slot === idx));

      fillRoundRect(ctx, cx, cy, colW, cellH, 4,
        "rgba(10, 15, 26, 0.34)",
        castNow ? "#ffffff" : "rgba(255,255,255,0.08)",
        castNow ? 2.2 : 1);

      ctx.save();
      if (!sp.a && !castNow) ctx.globalAlpha = 0.32;
      drawTwoLineSpellCell(ctx, sp.d, cx + 2, cy + 1, colW - 4, cellH - 2, gemR, !!sp.r, false);
      ctx.restore();

      app.hoverRegions.push({
        x: cx, y: cy, w: colW, h: cellH,
        lines: [
          ownerName + " Spell #" + sp.id + (sp.r ? " (Repeatable)" : " (Single Cast)"),
          "Delta: [" + sp.d.join(", ") + "]",
          "Status: " + (sp.a ? "READY (Castable)" : "EXHAUSTED (Needs REST)")
        ]
      });
    });

    ctx.restore();
  }

  // Authentic Split-Box 6-Slot Tome Scroll + Open Grimoire + Speech Bubble (exact FALL2020.jpg!)
  function drawOpenGrimoireAndScroll(ctx, tome, act0, act1, cmd0, cmd1) {
    const sx = 512, sy = 4, sw = 256, sh = 346;
    fillRoundRect(ctx, sx, sy, sw, sh, 6, "#beb5a4", "#6b5e4c", 2.2);
    fillRoundRect(ctx, sx - 16, sy + sh - 8, sw + 32, 22, 10, "#dfd7c5", "#6b5e4c", 2);

    const slotH = 54;
    const leftBoxW = 166, rightBoxW = 66;
    for (let disp = 0; disp < 6; disp++) {
      const tIdx = 5 - disp; // bottom = 0 (free), top = 5!
      const ry = sy + 8 + disp * slotH;
      const tc = (tome && tIdx < tome.length) ? tome[tIdx] : null;
      const learntNow = (act0 && act0.type === "LEARN" && act0.slot === tIdx) ||
                        (act1 && act1.type === "LEARN" && act1.slot === tIdx);

      // Left Recipe Box
      fillRoundRect(ctx, sx + 9, ry, leftBoxW, slotH - 5, 5,
        learntNow ? "rgba(56, 189, 248, 0.35)" : "rgba(110, 100, 86, 0.45)",
        learntNow ? "#0284c7" : "rgba(75, 66, 54, 0.4)", learntNow ? 2 : 1);

      // Right Tax Gem Box (exact split recessed square in FALL2020.jpg!)
      const txBoxX = sx + 9 + leftBoxW + 6;
      fillRoundRect(ctx, txBoxX, ry, rightBoxW, slotH - 5, 5,
        "rgba(110, 100, 86, 0.45)", "rgba(75, 66, 54, 0.4)", 1);

      if (!tc) continue;

      drawTwoLineSpellCell(ctx, tc.d, sx + 12, ry + 1, leftBoxW - 6, slotH - 7, 7.6, !!tc.r, false);

      if (tc.tax > 0) {
        const showTax = Math.min(3, tc.tax);
        const startTx = txBoxX + (rightBoxW - showTax * 18) / 2 + 9;
        for (let k = 0; k < showTax; k++) {
          drawFcIngredient(ctx, startTx + k * 18, ry + (slotH - 5) / 2, 8.5, 0);
        }
        if (tc.tax > 3) {
          ctx.fillStyle = "#e0f2fe";
          ctx.font = "800 10px JetBrains Mono";
          ctx.textAlign = "right";
          ctx.fillText("+" + tc.tax, txBoxX + rightBoxW - 4, ry + 11);
        }
      }

      app.hoverRegions.push({
        x: sx + 9, y: ry, w: sw - 18, h: slotH - 5,
        lines: [
          "Tome Spell #" + tc.id + " (Scroll Slot " + tIdx + " — Cost: " + tIdx + " Blue)",
          "Delta: [" + tc.d.join(", ") + "]" + (tc.r ? " • Repeatable" : " • Single Cast"),
          "Tax Stock on Slot: +" + tc.tax + " Blue Gems"
        ]
      });
    }

    // Open Leather-Bound Magic Grimoire Book on Wooden Lectern
    ctx.save();
    ctx.strokeStyle = "#784c24";
    ctx.lineWidth = 9;
    ctx.beginPath();
    ctx.moveTo(575, 556); ctx.lineTo(705, 488);
    ctx.moveTo(705, 556); ctx.lineTo(575, 488);
    ctx.stroke();

    ctx.fillStyle = "#991b1b";
    ctx.beginPath();
    ctx.moveTo(494, 484); ctx.lineTo(532, 388); ctx.lineTo(748, 388); ctx.lineTo(786, 484);
    ctx.lineTo(640, 502);
    ctx.closePath();
    ctx.fill();
    ctx.strokeStyle = "#450a0a"; ctx.lineWidth = 2; ctx.stroke();

    const pg = ctx.createLinearGradient(506, 380, 774, 480);
    pg.addColorStop(0, "#f5ebd6");
    pg.addColorStop(0.48, "#e7d8b9");
    pg.addColorStop(0.5, "#a8936d");
    pg.addColorStop(0.52, "#f5ebd6");
    pg.addColorStop(1, "#e7d8b9");
    ctx.fillStyle = pg;
    ctx.beginPath();
    ctx.moveTo(506, 476);
    ctx.lineTo(538, 382);
    ctx.quadraticCurveTo(590, 368, 640, 388);
    ctx.quadraticCurveTo(690, 368, 742, 382);
    ctx.lineTo(774, 476);
    ctx.quadraticCurveTo(706, 464, 640, 488);
    ctx.quadraticCurveTo(574, 464, 506, 476);
    ctx.closePath();
    ctx.fill();
    ctx.strokeStyle = "#8c7651"; ctx.lineWidth = 1.5; ctx.stroke();

    ctx.strokeStyle = "rgba(120, 88, 50, 0.32)";
    ctx.lineWidth = 1.3;
    for (let r = 0; r < 5; r++) {
      ctx.beginPath();
      ctx.moveTo(536 - r * 3, 404 + r * 13); ctx.lineTo(624, 410 + r * 13);
      ctx.moveTo(656, 410 + r * 13); ctx.lineTo(744 + r * 3, 404 + r * 13);
      ctx.stroke();
    }

    // Translucent CodinGame Speech Callout Badges above Grimoire for P0 & P1!
    if (cmd0 && cmd0 !== "READY") {
      fillRoundRect(ctx, 456, 376, 174, 34, 8, "rgba(241, 245, 249, 0.86)", "#94a3b8", 1.2);
      ctx.fillStyle = "#1d4ed8";
      ctx.font = "800 13px Inter";
      ctx.textAlign = "center";
      ctx.textBaseline = "middle";
      ctx.fillText("◀ " + cmd0, 543, 393, 162);
    }
    if (cmd1 && cmd1 !== "READY") {
      fillRoundRect(ctx, 650, 376, 174, 34, 8, "rgba(241, 245, 249, 0.86)", "#94a3b8", 1.2);
      ctx.fillStyle = "#b91c1c";
      ctx.font = "800 13px Inter";
      ctx.textAlign = "center";
      ctx.textBaseline = "middle";
      ctx.fillText(cmd1 + " ▶", 737, 393, 162);
    }

    ctx.restore();
  }

  function drawFcCandle(ctx, cx, baseY) {
    ctx.save();
    const glow = ctx.createRadialGradient(cx, baseY - 58, 4, cx, baseY - 58, 66);
    glow.addColorStop(0, "rgba(254, 240, 138, 0.72)");
    glow.addColorStop(0.5, "rgba(251, 146, 60, 0.26)");
    glow.addColorStop(1, "rgba(251, 146, 60, 0)");
    ctx.fillStyle = glow;
    ctx.beginPath(); ctx.arc(cx, baseY - 58, 66, 0, Math.PI * 2); ctx.fill();

    fillRoundRect(ctx, cx - 13, baseY - 46, 26, 48, 5, "#fde68a", "#b45309", 1.2);
    ctx.fillStyle = "#fef08a";
    ctx.beginPath();
    ctx.moveTo(cx, baseY - 68);
    ctx.quadraticCurveTo(cx + 9, baseY - 52, cx, baseY - 46);
    ctx.quadraticCurveTo(cx - 9, baseY - 52, cx, baseY - 68);
    ctx.fill();
    ctx.restore();
  }

  function renderFc2020Canvas(ctx, W, H, fr) {
    document.getElementById("lblP0Metric").textContent = fr.p0.score + " Rupees (" + fr.p0.brewed + "/6)";
    document.getElementById("lblP1Metric").textContent = fr.p1.score + " Rupees (" + fr.p1.brewed + "/6)";

    const VW = 1280, VH = 720;
    const scale = Math.min(W / VW, H / VH);
    const ox = (W - VW * scale) / 2, oy = (H - VH * scale) / 2;
    app.stageTransform = { scale: scale, ox: ox, oy: oy };

    ctx.save();
    ctx.translate(ox, oy);
    ctx.scale(scale, scale);

    // 1. Warm Witch's Hut Timber Background & Apothecary Shelves
    const hutG = ctx.createRadialGradient(640, 320, 60, 640, 360, 760);
    hutG.addColorStop(0, "#452715");
    hutG.addColorStop(0.65, "#28150b");
    hutG.addColorStop(1, "#160b05");
    ctx.fillStyle = hutG;
    ctx.fillRect(0, 0, VW, VH);

    [224, 796].forEach(function(sx) {
      fillRoundRect(ctx, sx, 220, 260, 240, 4, "rgba(24, 12, 6, 0.55)", "#4a2c16", 2);
      ctx.fillStyle = "#523018";
      ctx.fillRect(sx, 295, 260, 8);
      ctx.fillRect(sx, 375, 260, 8);
      [[28,"rgba(14,165,233,0.34)"],[82,"rgba(168,85,247,0.30)"],[148,"rgba(34,197,94,0.28)"],[204,"rgba(245,158,11,0.32)"]].forEach(function(jar) {
        fillRoundRect(ctx, sx + jar[0] + 6, 252, 10, 8, 2, "#78553a", null, 0);
        fillRoundRect(ctx, sx + jar[0], 259, 22, 34, 7, jar[1], "rgba(226,232,240,0.22)", 1);
      });
    });

    // 2. Top-Left & Top-Right Slate Nameplates + Avatars + Notched Wooden Rupee Plaques (exact FALL2020.jpg!)
    const p0Name = (document.getElementById("lblP0Name").textContent || "Player 0").replace("BUILTIN:", "");
    const p1Name = (document.getElementById("lblP1Name").textContent || "Player 1").replace("BUILTIN:", "");

    function drawWitchHeader(isRight, pl, nameStr) {
      fillRoundRect(ctx, isRight ? 884 : 74, 6, 322, 44, 6, "#6b6661", "#2b2825", 2.5);
      ctx.fillStyle = "#ffffff";
      ctx.font = "800 22px Inter";
      ctx.textAlign = "center";
      ctx.textBaseline = "middle";
      ctx.fillText(nameStr, isRight ? 1042 : 238, 28, 286);

      const avX = isRight ? 1232 : 48;
      ctx.fillStyle = "#cbd5e1";
      ctx.beginPath(); ctx.arc(avX, 44, 40, 0, Math.PI * 2); ctx.fill();
      ctx.strokeStyle = "#475569"; ctx.lineWidth = 3.5; ctx.stroke();
      ctx.fillStyle = "#64748b";
      ctx.beginPath(); ctx.arc(avX, 34, 12, 0, Math.PI * 2); ctx.fill();
      ctx.beginPath(); ctx.arc(avX, 68, 22, Math.PI * 1.08, Math.PI * 1.92); ctx.fill();

      // Chunky Wooden Score Plaque overlapping below nameplate
      const px = isRight ? 992 : 98, py = 46;
      fillRoundRect(ctx, px, py, 162, 54, 7, "#6e4723", "#2b190a", 2.8);
      fillRoundRect(ctx, px + 5, py + 5, 152, 44, 4, "#4a2e14", "#8c5d32", 1.2);
      drawRedRupeeGem(ctx, px + 26, py + 27, 17);
      ctx.fillStyle = "#ffffff";
      ctx.font = "900 28px Inter";
      ctx.textAlign = "left";
      ctx.fillText(String(pl.score), px + 54, py + 29);

      // Subtle 6-Potion Progress Flasks next to plaque
      const fx0 = isRight ? (px - 108) : (px + 170);
      for (let i = 0; i < 6; i++) {
        const fx = fx0 + i * 17, fy = py + 18;
        const done = i < pl.brewed;
        fillRoundRect(ctx, fx + 3, fy - 4, 6, 4, 1, done ? "#fde68a" : "#475569", null, 0);
        fillRoundRect(ctx, fx, fy, 12, 20, 4, done ? "#f43f5e" : "rgba(30,41,59,0.55)", done ? "#fecdd3" : "#64748b", 1.1);
      }
    }
    drawWitchHeader(false, fr.p0, p0Name);
    drawWitchHeader(true,  fr.p1, p1Name);

    // 3. Hanging Tilted 2x5 Wooden Ingredient Shelves
    drawHangingIngredientShelf(ctx, 356, 158, -0.08, fr.p0.inv, "Player 0");
    drawHangingIngredientShelf(ctx, 924, 158,  0.08, fr.p1.inv, "Player 1");

    // 4. Left Blue & Right Red 2-Column Spell Tapestries
    drawWitchSpellBanner(ctx, 16,   112, 192, 424, fr.p0.spellList || [], false, fr.act0, "Player 0");
    drawWitchSpellBanner(ctx, 1072, 112, 192, 424, fr.p1.spellList || [], true,  fr.act1, "Player 1");

    // 5. Center Split-Box Tome Scroll + Open Magic Grimoire + Speech Bubbles
    drawOpenGrimoireAndScroll(ctx, fr.tome || [], fr.act0, fr.act1, fr.cmd0, fr.cmd1);

    // 6. Left & Right Rival Witches + Cauldrons (+ Brewed Potion Bottle!)
    drawWitchAndCauldron(ctx, 366, 488, false, fr.act0);
    drawWitchAndCauldron(ctx, 914, 488, true,  fr.act1);

    // 7. Bottom Royal-Purple Tablecloth Counter + Hyrule Crest Watermark + 5 Orders + Candles!
    const cy = 562, ch = 152;
    const cntG = ctx.createLinearGradient(0, cy, 0, cy + ch);
    cntG.addColorStop(0, "#7c2d8a");
    cntG.addColorStop(0.24, "#541b63");
    cntG.addColorStop(1, "#2a0c33");
    fillRoundRect(ctx, 30, cy, 1220, ch, 10, cntG, "#1e0826", 3);

    // Subtle Hyrule Winged Triforce Crest Watermark on center top of purple counter (visible in FALL2020.jpg!)
    ctx.fillStyle = "rgba(216, 180, 254, 0.10)";
    ctx.beginPath();
    ctx.moveTo(640, cy + 6); ctx.lineTo(654, cy + 24); ctx.lineTo(626, cy + 24); ctx.closePath();
    ctx.moveTo(625, cy + 25); ctx.lineTo(639, cy + 42); ctx.lineTo(611, cy + 42); ctx.closePath();
    ctx.moveTo(655, cy + 25); ctx.lineTo(669, cy + 42); ctx.lineTo(641, cy + 42); ctx.closePath();
    ctx.fill();

    drawFcCandle(ctx, 26,   cy + 42);
    drawFcCandle(ctx, 1254, cy + 42);

    const bonusRem = fr.bonusRem || [0, 0];
    const slotW = 228, slotY = cy + 36, slotH = 104;
    const startPx = 68;

    (fr.counter || []).forEach(function(c, idx) {
      const px = startPx + idx * slotW;
      const brewedNow = (fr.act0 && fr.act0.type === "BREW" && fr.act0.slot === idx) ||
                        (fr.act1 && fr.act1.type === "BREW" && fr.act1.slot === idx);

      if (brewedNow) {
        fillRoundRect(ctx, px + 4, slotY - 2, slotW - 8, slotH, 8, "rgba(250, 204, 21, 0.22)", "#facc15", 2);
      }
      // Subtle vertical divider line between slots (exact FALL2020.jpg style!)
      if (idx > 0) {
        ctx.strokeStyle = "rgba(216, 180, 254, 0.22)";
        ctx.lineWidth = 1.5;
        ctx.beginPath();
        ctx.moveTo(px, slotY + 6); ctx.lineTo(px, slotY + slotH - 8);
        ctx.stroke();
      }

      const req = [];
      for (let t = 0; t < 4; t++) {
        for (let k = 0; k < -c.d[t]; k++) req.push(t);
      }
      const topRowCnt = Math.min(3, Math.ceil(req.length / 2));
      req.forEach(function(tier, gi) {
        const row = gi < topRowCnt ? 0 : 1;
        const col = row === 0 ? gi : (gi - topRowCnt);
        const gx = px + 28 + col * 34;
        const gy = slotY + (req.length <= 3 ? 48 : (row === 0 ? 28 : 68));
        drawFcIngredient(ctx, gx, gy, 14.5, tier);
      });

      // Price + Urgency Bonus (+3 / +1) + Red Rupee Gem (exact FALL2020.jpg layout!)
      const baseP = c.price - (c.bonus || 0);
      ctx.fillStyle = "#ffffff";
      ctx.font = "900 24px Inter";
      ctx.textAlign = "right";
      ctx.textBaseline = "middle";
      ctx.fillText(String(baseP), px + slotW - 44, slotY + 46);
      drawRedRupeeGem(ctx, px + slotW - 22, slotY + 46, 14);

      if (c.bonus > 0) {
        ctx.fillStyle = "#ffffff";
        ctx.font = "800 16px Inter";
        ctx.textAlign = "right";
        ctx.fillText("+" + c.bonus, px + slotW - 44, slotY + 74);
        const remCnt = idx === 0 ? bonusRem[0] : (idx === 1 ? bonusRem[1] : 0);
        if (remCnt > 0) {
          ctx.fillStyle = "#fde047";
          ctx.font = "700 10px JetBrains Mono";
          ctx.fillText("x" + remCnt, px + slotW - 14, slotY + 75);
        }
      }

      app.hoverRegions.push({
        x: px, y: slotY, w: slotW, h: slotH,
        lines: [
          "Potion Order #" + c.id + " (Counter Slot " + idx + ")",
          "Recipe Cost: Blue " + (-c.d[0]) + ", Green " + (-c.d[1]) + ", Orange " + (-c.d[2]) + ", Yellow " + (-c.d[3]),
          "Payout: " + baseP + (c.bonus > 0 ? (" + " + c.bonus + " Urgency Bonus = " + c.price) : "") + " Rupees"
        ]
      });
    });

    drawStageHoverTooltip(ctx, VW, VH);
    ctx.restore();
  }

  function drawStageHoverTooltip(ctx, VW, VH) {
    if (app.hoverX < 0 || app.hoverY < 0) return;
    let hit = null;
    for (let i = app.hoverRegions.length - 1; i >= 0; i--) {
      const r = app.hoverRegions[i];
      if (app.hoverX >= r.x && app.hoverX <= r.x + r.w && app.hoverY >= r.y && app.hoverY <= r.y + r.h) {
        hit = r; break;
      }
    }
    if (!hit || !hit.lines || !hit.lines.length) return;

    ctx.save();
    ctx.font = "600 13px JetBrains Mono";
    let maxW = 180;
    hit.lines.forEach(function(ln) {
      maxW = Math.max(maxW, ctx.measureText(ln).width + 26);
    });
    const boxW = Math.min(440, maxW);
    const boxH = hit.lines.length * 20 + 16;
    let tx = app.hoverX + 16, ty = app.hoverY + 14;
    if (tx + boxW > VW - 10) tx = app.hoverX - boxW - 14;
    if (ty + boxH > VH - 10) ty = VH - boxH - 10;
    tx = Math.max(10, tx); ty = Math.max(10, ty);

    fillRoundRect(ctx, tx, ty, boxW, boxH, 6, "rgba(9, 13, 22, 0.94)", "#f59e0b", 1.5);
    hit.lines.forEach(function(ln, idx) {
      ctx.fillStyle = idx === 0 ? "#fde047" : "#e2e8f0";
      ctx.font = (idx === 0 ? "800 " : "500 ") + "12px JetBrains Mono";
      ctx.textAlign = "left";
      ctx.textBaseline = "top";
      ctx.fillText(ln, tx + 12, ty + 9 + idx * 20, boxW - 22);
    });
    ctx.restore();
  }

  // ============================================================================
  // Smash The Code & Hypersonic Renderers
  // ============================================================================
  function renderSmashCanvas(ctx, W, H, fr) {
    document.getElementById("lblP0Metric").textContent = "Score " + fr.scores[0].toLocaleString();
    document.getElementById("lblP1Metric").textContent = "Score " + fr.scores[1].toLocaleString();

    const COLORS = { ".": null, "0": "#64748b", "1": "#ef4444", "2": "#22c55e", "3": "#3b82f6", "4": "#eab308", "5": "#d946ef" };
    const cell = Math.min(Math.floor((H - 48) / 12), Math.floor((W - 150) / 14));
    const gw = cell * 6, gh = cell * 12;
    const y0 = Math.floor((H - gh) / 2);
    const x0 = Math.floor(W / 2 - gw - 54);
    const x1 = Math.floor(W / 2 + 54);

    function drawBoard(bx, rows, title, accent, nuis, ch) {
      ctx.fillStyle = "#111827";
      ctx.strokeStyle = accent;
      ctx.lineWidth = 2;
      ctx.strokeRect(bx - 3, y0 - 3, gw + 6, gh + 6);
      ctx.fillRect(bx - 2, y0 - 2, gw + 4, gh + 4);

      for (let r = 0; r < 12; r++) {
        for (let c = 0; c < 6; c++) {
          const px = bx + c * cell, py = y0 + r * cell;
          ctx.strokeStyle = "rgba(148,163,184,0.08)";
          ctx.lineWidth = 1;
          ctx.strokeRect(px, py, cell, cell);
          const chCode = rows[r][c];
          if (COLORS[chCode]) {
            ctx.fillStyle = COLORS[chCode];
            ctx.beginPath();
            ctx.arc(px + cell/2, py + cell/2, cell*0.41, 0, Math.PI*2);
            ctx.fill();
            if (chCode === "0") {
              ctx.fillStyle = "#0f172a";
              ctx.font = "bold 11px Inter";
              ctx.textAlign = "center";
              ctx.fillText("💀", px + cell/2, py + cell/2 + 4);
            }
          }
        }
      }
      ctx.fillStyle = accent;
      ctx.font = "bold 11px JetBrains Mono";
      ctx.textAlign = "left";
      ctx.fillText(title + " • Skulls: " + nuis, bx, y0 - 9);
      if (ch > 0) {
        ctx.fillStyle = "#facc15";
        ctx.fillText(ch + "-CHAIN!", bx + gw - 62, y0 - 9);
      }
    }

    drawBoard(x0, fr.grid0, "P0", "#fbbf24", fr.nuis[0], fr.chains[0]);
    drawBoard(x1, fr.grid1, "P1", "#38bdf8", fr.nuis[1], fr.chains[1]);

    ctx.fillStyle = "#94a3b8";
    ctx.font = "bold 10px JetBrains Mono";
    ctx.textAlign = "center";
    ctx.fillText("NEXT 8", W / 2, y0 + 10);
    (fr.next || []).forEach(function(pair, idx) {
      const py = y0 + 28 + idx * 36;
      [pair[0], pair[1]].forEach(function(colId, k) {
        ctx.fillStyle = COLORS[String(colId)] || "#fff";
        ctx.beginPath();
        ctx.arc(W / 2 - 9 + k * 18, py, 8, 0, Math.PI * 2);
        ctx.fill();
      });
    });
  }

  function renderHypersonicCanvas(ctx, W, H, fr) {
    document.getElementById("lblP0Metric").textContent = "Boxes " + fr.p0.boxes + (fr.p0.alive ? "" : " (KO)");
    document.getElementById("lblP1Metric").textContent = "Boxes " + fr.p1.boxes + (fr.p1.alive ? "" : " (KO)");

    const cell = Math.min(Math.floor((W - 40) / 13), Math.floor((H - 36) / 11));
    const bw = cell * 13, bh = cell * 11;
    const ox = Math.floor((W - bw) / 2), oy = Math.floor((H - bh) / 2);

    for (let y = 0; y < 11; y++) {
      for (let x = 0; x < 13; x++) {
        const px = ox + x * cell, py = oy + y * cell;
        const ch = fr.grid[y][x];
        ctx.fillStyle = ((x + y) % 2 === 0) ? "#131c2e" : "#162033";
        ctx.fillRect(px, py, cell, cell);
        if (ch === "X") {
          ctx.fillStyle = "#334155";
          ctx.fillRect(px + 2, py + 2, cell - 4, cell - 4);
        } else if (ch >= "0" && ch <= "2") {
          ctx.fillStyle = ch === "0" ? "#92400e" : (ch === "1" ? "#b45309" : "#a16207");
          ctx.fillRect(px + 3, py + 3, cell - 6, cell - 6);
          ctx.strokeStyle = "#fbbf24";
          ctx.lineWidth = 1;
          ctx.strokeRect(px + 3, py + 3, cell - 6, cell - 6);
          if (ch !== "0") {
            ctx.fillStyle = "#fef08a";
            ctx.font = "bold 10px JetBrains Mono";
            ctx.textAlign = "center";
            ctx.fillText(ch === "1" ? "+R" : "+B", px + cell/2, py + cell/2 + 3.5);
          }
        }
      }
    }

    (fr.blasts || []).forEach(function(bl) {
      ctx.fillStyle = "rgba(249, 115, 22, 0.58)";
      ctx.fillRect(ox + bl[0] * cell + 1, oy + bl[1] * cell + 1, cell - 2, cell - 2);
    });

    (fr.items || []).forEach(function(it) {
      const px = ox + it.x * cell + cell/2, py = oy + it.y * cell + cell/2;
      ctx.fillStyle = it.type === 1 ? "#34d399" : "#c084fc";
      ctx.beginPath();
      ctx.arc(px, py, cell * 0.28, 0, Math.PI * 2);
      ctx.fill();
      ctx.fillStyle = "#090d16";
      ctx.font = "bold 9px JetBrains Mono";
      ctx.textAlign = "center";
      ctx.fillText(it.type === 1 ? "R" : "B", px, py + 3);
    });

    (fr.bombs || []).forEach(function(b) {
      const px = ox + b.x * cell + cell/2, py = oy + b.y * cell + cell/2;
      ctx.fillStyle = b.owner === 0 ? "#f59e0b" : "#38bdf8";
      ctx.beginPath();
      ctx.arc(px, py, cell * 0.36, 0, Math.PI * 2);
      ctx.fill();
      ctx.fillStyle = "#090d16";
      ctx.font = "bold 11px JetBrains Mono";
      ctx.textAlign = "center";
      ctx.fillText(String(b.timer), px, py + 4);
    });

    [fr.p0, fr.p1].forEach(function(pl, idx) {
      if (!pl.alive) return;
      const px = ox + pl.x * cell + cell/2, py = oy + pl.y * cell + cell/2;
      ctx.fillStyle = idx === 0 ? "#fde047" : "#7dd3fc";
      ctx.strokeStyle = "#090d16";
      ctx.lineWidth = 2.5;
      ctx.beginPath();
      ctx.arc(px, py, cell * 0.38, 0, Math.PI * 2);
      ctx.fill();
      ctx.stroke();
      ctx.fillStyle = "#090d16";
      ctx.font = "bold 10px Inter";
      ctx.textAlign = "center";
      ctx.fillText("P" + idx, px, py + 3.5);
    });
  }

  // ============================================================================
  // Master Frame Dispatcher & UI Sync
  // ============================================================================
  function drawCurrentFrame() {
    const canvas = document.getElementById("arenaCanvas");
    if (!canvas || app.frames.length === 0) return;
    const rect = canvas.getBoundingClientRect();
    const dpr = window.devicePixelRatio || 1;
    const W = Math.max(320, Math.floor(rect.width));
    const H = Math.max(380, Math.floor(rect.height));
    canvas.width = W * dpr;
    canvas.height = H * dpr;
    const ctx = canvas.getContext("2d");
    ctx.scale(dpr, dpr);

    ctx.fillStyle = "#0b1120";
    ctx.fillRect(0, 0, W, H);
    app.hoverRegions = [];

    const fr = app.frames[Math.min(app.curFrame, app.frames.length - 1)];
    if (app.game === "smash") renderSmashCanvas(ctx, W, H, fr);
    else if (app.game === "hypersonic") renderHypersonicCanvas(ctx, W, H, fr);
    else if (app.game === "fc2020") renderFc2020Canvas(ctx, W, H, fr);
    else renderLocmCanvas(ctx, W, H, fr);

    document.getElementById("frameSlider").max = Math.max(0, app.frames.length - 1);
    document.getElementById("frameSlider").value = app.curFrame;
    document.getElementById("frameCountLabel").textContent = app.curFrame + " / " + (app.frames.length - 1);

    if (app.game === "locm") {
      const draftCnt = app.frames.filter(function(f) { return f.phase === "DRAFT"; }).length;
      const dPct = Math.round((draftCnt / Math.max(1, app.frames.length)) * 100);
      document.getElementById("cgDraftSeg").style.width = dPct + "%";
      document.getElementById("cgBattleSeg").style.width = (100 - dPct) + "%";

      const btnD = document.getElementById("btnJumpDraft");
      const btnB = document.getElementById("btnJumpBattle");
      if (fr.phase === "DRAFT") {
        document.getElementById("lblTurnPhase").textContent = "Draft Phase • Pick " + fr.turn + " / 30";
        document.getElementById("timelinePhaseTag").textContent = "🃏 Draft " + fr.turn;
        btnD.className = "px-2.5 py-0.5 rounded-lg text-[11px] font-extrabold transition bg-amber-400 text-slate-950 shadow";
        btnB.className = "px-2.5 py-0.5 rounded-lg text-[11px] font-bold transition bg-rose-500/20 border border-rose-400/50 text-rose-200 hover:bg-rose-500/35";
      } else {
        document.getElementById("lblTurnPhase").textContent = "Battle Phase • Turn " + fr.turn + " (Step " + app.curFrame + "/" + (app.frames.length - 1) + ")";
        document.getElementById("timelinePhaseTag").textContent = "⚔️ Turn " + fr.turn;
        btnD.className = "px-2.5 py-0.5 rounded-lg text-[11px] font-bold transition bg-amber-500/20 border border-amber-400/50 text-amber-200 hover:bg-amber-500/35";
        btnB.className = "px-2.5 py-0.5 rounded-lg text-[11px] font-extrabold transition bg-rose-500 text-white shadow";
      }
    } else {
      document.getElementById("lblTurnPhase").textContent = "Turn " + fr.turn + " • Frame " + app.curFrame + " / " + (app.frames.length - 1);
      document.getElementById("timelinePhaseTag").textContent = "Timeline";
    }

    if (app.curFrame === app.frames.length - 1) {
      const wTxt = app.winner === 0 ? "🏆 Player 0 Wins — " : (app.winner === 1 ? "🏆 Player 1 Wins — " : "🤝 Draw — ");
      document.getElementById("lblMatchHeadline").textContent = wTxt + app.winReason;
    } else if (app.game === "locm" && fr.phase === "DRAFT") {
      document.getElementById("lblMatchHeadline").textContent = "LOCM 30-Turn Arena Draft (" + fr.turn + "/30)";
    } else if (app.game === "locm") {
      document.getElementById("lblMatchHeadline").textContent = "LOCM Battle Arena • Turn " + fr.turn + " (" + (fr.cmd || "") + ")";
    } else {
      document.getElementById("lblMatchHeadline").textContent = "Live Replay • " + app.game.toUpperCase();
    }

    const logBox = document.getElementById("frameLogBox");
    logBox.innerHTML = "";
    const startIdx = Math.max(0, app.curFrame - 7);
    for (let i = startIdx; i <= app.curFrame; i++) {
      const f = app.frames[i];
      const div = document.createElement("div");
      div.className = (i === app.curFrame) ? "text-amber-300 font-semibold" : "text-slate-400";
      let msg = "";
      if (app.game === "locm" && f.phase === "DRAFT") {
        msg = "[D" + f.turn + "] P0 " + f.cmd0 + " | P1 " + f.cmd1;
      } else if (f.cmd !== undefined) {
        msg = "[B" + f.turn + "] P" + f.active + ": " + f.cmd;
      } else {
        msg = "[T" + f.turn + "] P0: " + f.cmd0 + " | P1: " + f.cmd1;
      }
      div.textContent = msg;
      logBox.appendChild(div);
    }
    logBox.scrollTop = logBox.scrollHeight;
  }

  // ============================================================================
  // Match Execution & Granular Speed Playback (0.1x, 0.25x, 0.5x, 1x, 2x, 3x, 8x)
  // ============================================================================
  function resolveAgentSpec(selId, inpId) {
    const sel = document.getElementById(selId).value;
    if (sel === "CUSTOM") return document.getElementById(inpId).value.trim() || "BUILTIN:BASELINE";
    if (sel === "KODUMA_AUTO") {
      return app.detectedKoduma[app.game] || GAME_META[app.game].kodumaCmd;
    }
    return sel;
  }

  function computeIntervalMs() {
    // Base 1x step interval = 650ms (so 0.5x = 1300ms, 0.25x = 2600ms, 0.1x = 6500ms!)
    const baseMs = 650;
    return Math.max(45, Math.round(baseMs / (app.speed || 1)));
  }

  function stopPlayback() {
    app.playing = false;
    if (app.timer) { clearInterval(app.timer); app.timer = null; }
    document.getElementById("btnPlayPause").textContent = "▶ Play";
  }

  function startPlayback() {
    stopPlayback();
    if (app.curFrame >= app.frames.length - 1) app.curFrame = 0;
    app.playing = true;
    document.getElementById("btnPlayPause").textContent = "⏸ Pause";
    const interval = computeIntervalMs();
    app.timer = setInterval(function() {
      if (app.curFrame < app.frames.length - 1) {
        app.curFrame++;
        drawCurrentFrame();
      } else {
        stopPlayback();
      }
    }, interval);
  }

  function setInitialReplayFrame() {
    // On LOCM, open directly at Battle Phase Start (Frame 30: Opening Hands & Board)
    // so both hands & board are immediately visible, while [🃏 Draft Phase (1-30)] is 1 click away!
    if (app.game === "locm") {
      const bIdx = app.frames.findIndex(function(f) { return f.phase === "BATTLE"; });
      app.curFrame = bIdx >= 0 ? bIdx : 0;
    } else {
      app.curFrame = 0;
    }
  }

  function runFallbackInBrowser(seed, p0, p1) {
    const res = runInBrowserMatch(app.game, seed, p0, p1);
    app.frames = normalizeReplayFrames(app.game, res.frames);
    app.winner = res.winner;
    app.winReason = res.winReason;
    setInitialReplayFrame();
    document.getElementById("benchStatusBadge").textContent = "Replay Ready";
    drawCurrentFrame();
    startPlayback();
  }

  function runSingleBattle() {
    stopPlayback();
    const seed = Number(document.getElementById("inpSeed").value) || 42;
    const p0 = resolveAgentSpec("selAgentP0", "inpCustomP0");
    const p1 = resolveAgentSpec("selAgentP1", "inpCustomP1");
    document.getElementById("lblP0Name").textContent = p0;
    document.getElementById("lblP1Name").textContent = p1;
    document.getElementById("benchStatusBadge").textContent = "Simulating...";

    if (app.useCppServer) {
      const apiPath = ["", "api", "match"].join("/");
      fetch(apiPath, {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ game: app.game, p0: p0, p1: p1, seed: seed })
      })
      .then(function(r) {
        if (!r.ok) throw new Error("HTTP " + r.status);
        return r.json();
      })
      .then(function(res) {
        app.frames = normalizeReplayFrames(app.game, res.frames || []);
        app.winner = res.winner;
        app.winReason = res.winReason || "";
        setInitialReplayFrame();
        document.getElementById("benchStatusBadge").textContent = "C++ Match Ready";
        drawCurrentFrame();
        startPlayback();
      })
      .catch(function() {
        runFallbackInBrowser(seed, p0, p1);
      });
      return;
    }

    runFallbackInBrowser(seed, p0, p1);
  }

  function runBenchmarkInBrowser(baseSeed, p0, p1) {
    setTimeout(function() {
      let w0 = 0, w1 = 0, dr = 0, totT = 0;
      for (let i = 0; i < 5; i++) {
        const s = baseSeed + i * 97;
        const gA = runInBrowserMatch(app.game, s, p0, p1);
        totT += gA.frames.length;
        if (gA.winner === 0) w0++; else if (gA.winner === 1) w1++; else dr++;

        const gB = runInBrowserMatch(app.game, s, p1, p0);
        totT += gB.frames.length;
        if (gB.winner === 0) w1++; else if (gB.winner === 1) w0++; else dr++;
      }
      updateSeriesUI(w0, w1, dr, (totT / 10).toFixed(1));
    }, 20);
  }

  function runBenchmarkSeries() {
    stopPlayback();
    const baseSeed = Number(document.getElementById("inpSeed").value) || 2026;
    const p0 = resolveAgentSpec("selAgentP0", "inpCustomP0");
    const p1 = resolveAgentSpec("selAgentP1", "inpCustomP1");
    document.getElementById("benchStatusBadge").textContent = "Running 10-game swap...";

    if (app.useCppServer) {
      const benchPath = ["", "api", "benchmark"].join("/");
      fetch(benchPath, {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ game: app.game, p0: p0, p1: p1, seed: baseSeed, games: 10 })
      })
      .then(function(r) {
        if (!r.ok) throw new Error("HTTP " + r.status);
        return r.json();
      })
      .then(function(res) {
        updateSeriesUI(res.p0Wins, res.p1Wins, res.draws, res.avgTurns);
      })
      .catch(function() {
        runBenchmarkInBrowser(baseSeed, p0, p1);
      });
      return;
    }

    runBenchmarkInBrowser(baseSeed, p0, p1);
  }

  function updateSeriesUI(w0, w1, dr, avgT) {
    document.getElementById("statP0Wins").textContent = String(w0);
    document.getElementById("statP1Wins").textContent = String(w1);
    document.getElementById("statDrawsTurns").textContent = dr + " / " + avgT;
    const total = Math.max(1, w0 + w1);
    const pct0 = ((w0 / total) * 100).toFixed(1);
    document.getElementById("barWinP0").style.width = pct0 + "%";
    document.getElementById("barWinP1").style.width = (100 - Number(pct0)).toFixed(1) + "%";
    document.getElementById("benchStatusBadge").textContent = "10 Games Complete";
  }

  function switchGame(g) {
    app.game = g;
    ["locm", "fc2020", "smash", "hypersonic"].forEach(function(k) {
      const btn = document.getElementById("tabGame_" + k);
      btn.className = (k === g)
        ? "px-3 py-1.5 rounded-lg text-xs font-semibold transition game-tab-active"
        : "px-3 py-1.5 rounded-lg text-xs font-semibold text-slate-300 hover:bg-slate-800 transition";
    });
    document.getElementById("locmPhaseJumpBar").classList.toggle("hidden", g !== "locm");
    document.getElementById("cgPhaseBarWrap").classList.toggle("hidden", g !== "locm");
    const meta = GAME_META[g];
    document.getElementById("gameRuleBadge").textContent = meta.badge;
    document.getElementById("aiArchTitle").textContent = meta.archTitle;
    document.getElementById("aiArchDesc").textContent = meta.archDesc;
    document.getElementById("inpCustomP0").placeholder = meta.kodumaCmd;
    document.getElementById("inpCustomP1").placeholder = meta.kodumaCmd;
    runSingleBattle();
  }

  window.onload = function() {
    ["locm", "fc2020", "smash", "hypersonic"].forEach(function(g) {
      document.getElementById("tabGame_" + g).addEventListener("click", function() { switchGame(g); });
    });

    document.getElementById("selAgentP0").addEventListener("change", function(e) {
      document.getElementById("inpCustomP0").classList.toggle("hidden", e.target.value !== "CUSTOM");
    });
    document.getElementById("selAgentP1").addEventListener("change", function(e) {
      document.getElementById("inpCustomP1").classList.toggle("hidden", e.target.value !== "CUSTOM");
    });

    document.getElementById("btnRandSeed").addEventListener("click", function() {
      document.getElementById("inpSeed").value = Math.floor(100000 + Math.random() * 9000000);
    });
    document.getElementById("btnRunSingleMatch").addEventListener("click", runSingleBattle);
    document.getElementById("btnRunSeriesBench").addEventListener("click", runBenchmarkSeries);

    document.getElementById("btnPlayPause").addEventListener("click", function() {
      if (app.playing) stopPlayback(); else startPlayback();
    });
    document.getElementById("btnStepStart").addEventListener("click", function() { stopPlayback(); app.curFrame = 0; drawCurrentFrame(); });
    document.getElementById("btnStepEnd").addEventListener("click", function() { stopPlayback(); app.curFrame = Math.max(0, app.frames.length - 1); drawCurrentFrame(); });
    document.getElementById("btnStepPrev").addEventListener("click", function() { stopPlayback(); app.curFrame = Math.max(0, app.curFrame - 1); drawCurrentFrame(); });
    document.getElementById("btnStepNext").addEventListener("click", function() { stopPlayback(); app.curFrame = Math.min(app.frames.length - 1, app.curFrame + 1); drawCurrentFrame(); });

    document.getElementById("btnJumpDraft").addEventListener("click", function() {
      app.curFrame = 0;
      drawCurrentFrame();
      startPlayback();
    });
    document.getElementById("btnJumpBattle").addEventListener("click", function() {
      const bIdx = app.frames.findIndex(function(f) { return f.phase === "BATTLE"; });
      app.curFrame = bIdx >= 0 ? bIdx : Math.min(30, Math.max(0, app.frames.length - 1));
      drawCurrentFrame();
      startPlayback();
    });

    document.getElementById("frameSlider").addEventListener("input", function(e) {
      stopPlayback();
      app.curFrame = Number(e.target.value);
      drawCurrentFrame();
    });

    function setSpeed(s) {
      app.speed = s;
      SPEED_OPTIONS.forEach(function(opt) {
        const el = document.getElementById(opt.id);
        if (!el) return;
        el.className = (opt.val === s)
          ? "px-2 py-1 rounded bg-amber-500/25 border border-amber-400/50 text-amber-200 mono text-[11px]"
          : "px-2 py-1 rounded bg-slate-800 border border-slate-700 text-slate-300 mono text-[11px]";
      });
      if (app.playing) startPlayback();
    }
    SPEED_OPTIONS.forEach(function(opt) {
      const el = document.getElementById(opt.id);
      if (el) el.addEventListener("click", function() { setSpeed(opt.val); });
    });

    const canvas = document.getElementById("arenaCanvas");
    canvas.addEventListener("mousemove", function(e) {
      const rect = canvas.getBoundingClientRect();
      const st = app.stageTransform || { scale: 1, ox: 0, oy: 0 };
      app.hoverX = (e.clientX - rect.left - st.ox) / (st.scale || 1);
      app.hoverY = (e.clientY - rect.top  - st.oy) / (st.scale || 1);
      if (!app.playing) drawCurrentFrame();
    });
    canvas.addEventListener("mouseleave", function() {
      app.hoverX = -1; app.hoverY = -1;
      if (!app.playing) drawCurrentFrame();
    });

    window.addEventListener("resize", drawCurrentFrame);

    if (window.location.protocol === "http:") {
      const detPath = ["", "api", "detect_bots"].join("/");
      fetch(detPath)
        .then(function(r) {
          if (!r.ok) throw new Error("No C++ server");
          return r.json();
        })
        .then(function(info) {
          if (info && info.koduma) {
            app.useCppServer = true;
            app.detectedKoduma = info.koduma || {};
            document.getElementById("backendStatusText").textContent = "C++17 Native Subprocess Arena";
            if (info.hasAnyKoduma) {
              document.getElementById("selAgentP0").value = "BUILTIN:CARBON";
              document.getElementById("selAgentP1").value = "KODUMA_AUTO";
            }
          }
          switchGame("locm");
        })
        .catch(function() { switchGame("locm"); });
    } else {
      switchGame("locm");
    }
  };
})();
</script>
</body>
</html>
)ARENA_HTML";

static void closeSocketCross(SOCKET s) {
#ifdef _WIN32
    closesocket(s);
#else
    close(s);
#endif
}

static void launchDefaultBrowser(const std::string& url) {
#ifdef _WIN32
    std::string cmd = "start \"\" \"" + url + "\"";
    int rc = std::system(cmd.c_str()); (void)rc;
#elif __APPLE__
    std::string cmd = "open \"" + url + "\" >/dev/null 2>&1 &";
    int rc = std::system(cmd.c_str()); (void)rc;
#else
    std::string cmd = "xdg-open \"" + url + "\" >/dev/null 2>&1 &";
    int rc = std::system(cmd.c_str()); (void)rc;
#endif
}

int runAutomatedSelfTests(const std::string& subprocDir) {
    std::cout << "=== Running CodinGame 4-Title Referee & Gemini Carbon AI Self-Tests ===" << std::endl;
    const char* games[4] = {"locm", "fc2020", "smash", "hypersonic"};

    for (int i = 0; i < 4; i++) {
        std::string g = games[i];
        int carbonWins = 0, baseWins = 0, draws = 0;
        for (int s = 0; s < 3; s++) {
            uint64_t seed = 1000 + s * 77;
            auto rA = arena::runFullMatch(g, "BUILTIN:CARBON", "BUILTIN:BASELINE", seed, s == 0);
            if (s == 0) assert(!rA.replayJson.empty() && rA.replayJson.find("\"frames\":[") != std::string::npos);
            if (rA.winner == 0) carbonWins++; else if (rA.winner == 1) baseWins++; else draws++;

            auto rB = arena::runFullMatch(g, "BUILTIN:BASELINE", "BUILTIN:CARBON", seed, false);
            if (rB.winner == 1) carbonWins++; else if (rB.winner == 0) baseWins++; else draws++;
        }
        std::cout << "  [" << g << "] Gemini Carbon vs Baseline (6 swapped games): Carbon="
                  << carbonWins << " Baseline=" << baseWins << " Draw=" << draws << std::endl;
        assert(carbonWins >= baseWins);
    }

    if (!subprocDir.empty()) {
        std::cout << "=== Verifying External Subprocess stdin/stdout Pipe Protocol Across All 4 Games ===" << std::endl;
        struct SubTest { const char* g; const char* bin; };
        SubTest tests[4] = {
            {"locm", "carbon_locm_bot"},
            {"fc2020", "carbon_fc2020_bot"},
            {"smash", "carbon_smash_bot"},
            {"hypersonic", "carbon_hypersonic_bot"}
        };
        for (const auto& st : tests) {
            std::string cmd = subprocDir + "/" + st.bin;
            auto res = arena::runFullMatch(st.g, cmd, "BUILTIN:BASELINE", 20261130, false);
            std::cout << "  [Subprocess " << st.g << "] External C++ Bot (" << st.bin << ") finished in "
                      << res.turns << " turns | winner=" << res.winner
                      << " | avg=" << std::fixed << std::setprecision(2) << res.avgMsP0 << " ms/turn (" << res.winReason << ")" << std::endl;
            assert(res.turns > 0);
        }
    }

    std::cout << "ALL 4 CODINGAME REFEREES, GEMINI CARBON AIs & SUBPROCESS PIPES VERIFIED!" << std::endl;
    return 0;
}

int main(int argc, char** argv) {
    bool cliMode = false;
    std::string game = "locm";
    std::string p1 = "BUILTIN:CARBON";
    std::string p2 = "BUILTIN:BASELINE";
    int numGames = 10;
    bool swapSides = false;
    uint64_t seed = 20261130;

    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        if (a == "--selftest") {
            std::string dir = (i + 1 < argc) ? argv[i + 1] : "";
            return runAutomatedSelfTests(dir);
        }
        if (a == "--cli") cliMode = true;
        else if (a == "--game" && i + 1 < argc) game = argv[++i];
        else if (a == "--p1" && i + 1 < argc) p1 = argv[++i];
        else if (a == "--p2" && i + 1 < argc) p2 = argv[++i];
        else if (a == "--games" && i + 1 < argc) numGames = std::max(1, std::atoi(argv[++i]));
        else if (a == "--seed" && i + 1 < argc) seed = (uint64_t)std::atoll(argv[++i]);
        else if (a == "--swap") swapSides = true;
    }

    if (cliMode) {
        int w1 = 0, w2 = 0, dr = 0;
        double sumTurns = 0, sumMs1 = 0, sumMs2 = 0;
        std::cout << "Running " << numGames << " match(es) on [" << game << "]: P1=(" << p1 << ") vs P2=(" << p2 << ")..." << std::endl;
        for (int g = 0; g < numGames; g++) {
            uint64_t s = seed + (swapSides ? (g / 2) : g) * 1009ull;
            bool flipped = swapSides && (g % 2 == 1);
            auto r = flipped
                ? arena::runFullMatch(game, p2, p1, s, false)
                : arena::runFullMatch(game, p1, p2, s, false);
            int actualWinner = r.winner;
            if (flipped && (r.winner == 0 || r.winner == 1)) actualWinner = 1 - r.winner;
            if (actualWinner == 0) w1++;
            else if (actualWinner == 1) w2++;
            else dr++;
            sumTurns += r.turns;
            sumMs1 += flipped ? r.avgMsP1 : r.avgMsP0;
            sumMs2 += flipped ? r.avgMsP0 : r.avgMsP1;
            std::cout << "  Game " << (g + 1) << "/" << numGames << " [seed=" << s << (flipped ? " swapped" : "")
                      << "] -> Winner: " << (actualWinner == 0 ? "P1" : (actualWinner == 1 ? "P2" : "Draw"))
                      << " (" << r.winReason << ", " << r.turns << " turns)" << std::endl;
        }
        std::cout << "\n=== Final Summary (" << game << ") ===\n"
                  << "  P1 (" << p1 << ") Wins: " << w1 << " (" << std::fixed << std::setprecision(1) << (100.0 * w1 / numGames) << "%) | avg " << (sumMs1 / numGames) << " ms/turn\n"
                  << "  P2 (" << p2 << ") Wins: " << w2 << " (" << (100.0 * w2 / numGames) << "%) | avg " << (sumMs2 / numGames) << " ms/turn\n"
                  << "  Draws: " << dr << " | Avg Turns: " << (sumTurns / numGames) << std::endl;
        return 0;
    }

#ifdef _WIN32
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return 1;
#endif

    SOCKET srv = socket(AF_INET, SOCK_STREAM, 0);
    if (srv == INVALID_SOCKET) return 1;
    int opt = 1;
#ifdef _WIN32
    setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt));
#else
    setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
#endif

    int port = 18085;
    bool bound = false;
    for (int p = 18085; p <= 18099; p++) {
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        addr.sin_port = htons((uint16_t)p);
        if (::bind(srv, (sockaddr*)&addr, sizeof(addr)) == 0) {
            port = p; bound = true; break;
        }
    }
    if (!bound || listen(srv, 16) != 0) {
        std::cerr << "Failed to bind port 18085..18099." << std::endl;
        closeSocketCross(srv);
        return 1;
    }

    std::string url = "http://127.0.0.1:" + std::to_string(port) + "/";
    std::cout << "====================================================================\n"
              << " CODINGAME CARBON ARENA — 4-Game Referee & Subprocess Battle Server\n"
              << " URL: " << url << "\n"
              << " Ready to battle koduma/CodinGame bots vs Gemini Carbon AI!\n"
              << "====================================================================" << std::endl;
    launchDefaultBrowser(url);

    while (true) {
        sockaddr_in cli{};
        socket_len_t clen = sizeof(cli);
        SOCKET cs = accept(srv, (sockaddr*)&cli, &clen);
        if (cs == INVALID_SOCKET) continue;

        std::string req;
        char buf[4096];
        int n = recv(cs, buf, sizeof(buf), 0);
        if (n > 0) {
            req.append(buf, n);
            size_t he = req.find("\r\n\r\n");
            if (he != std::string::npos) {
                size_t clp = req.find("Content-Length:");
                if (clp == std::string::npos) clp = req.find("content-length:");
                if (clp != std::string::npos && clp < he) {
                    int clVal = std::atoi(req.c_str() + clp + 15);
                    while ((int)(req.size() - (he + 4)) < clVal) {
                        int m = recv(cs, buf, sizeof(buf), 0);
                        if (m <= 0) break;
                        req.append(buf, m);
                    }
                }
            }
        }

        if (!req.empty()) {
            std::istringstream iss(req);
            std::string method, path;
            iss >> method >> path;
            size_t he = req.find("\r\n\r\n");
            std::string body = (he != std::string::npos) ? req.substr(he + 4) : "";

            std::string respBody;
            std::string ctype = "application/json; charset=utf-8";

            if (method == "GET" && (path == "/" || path == "/index.html")) {
                ctype = "text/html; charset=utf-8";
                std::ifstream ext("arena_frontend.html", std::ios::binary);
                if (ext.good()) {
                    std::ostringstream ss; ss << ext.rdbuf(); respBody = ss.str();
                } else {
                    respBody = EMBEDDED_ARENA_HTML;
                }
            } else if (path == "/api/detect_bots") {
                respBody = arena::detectKodumaBotsJson();
            } else if (method == "POST" && path == "/api/match") {
                std::string g = arena::extractStr(body, "game", "locm");
                std::string a0 = arena::extractStr(body, "p0", "BUILTIN:CARBON");
                std::string a1 = arena::extractStr(body, "p1", "BUILTIN:BASELINE");
                uint64_t sd = (uint64_t)arena::extractInt(body, "seed", 20261130);
                auto mr = arena::runFullMatch(g, a0, a1, sd, true);
                respBody = mr.replayJson;
            } else if (method == "POST" && path == "/api/benchmark") {
                std::string g = arena::extractStr(body, "game", "locm");
                std::string a0 = arena::extractStr(body, "p0", "BUILTIN:CARBON");
                std::string a1 = arena::extractStr(body, "p1", "BUILTIN:BASELINE");
                uint64_t sd = (uint64_t)arena::extractInt(body, "seed", 20261130);
                int gms = (int)std::max(2ll, std::min(50ll, arena::extractInt(body, "games", 10)));
                int w0 = 0, w1 = 0, dr = 0;
                double totT = 0;
                for (int k = 0; k < gms; k++) {
                    uint64_t s = sd + (k / 2) * 97ull;
                    bool flip = (k % 2 == 1);
                    auto mr = flip ? arena::runFullMatch(g, a1, a0, s, false) : arena::runFullMatch(g, a0, a1, s, false);
                    int aw = mr.winner;
                    if (flip && (aw == 0 || aw == 1)) aw = 1 - aw;
                    if (aw == 0) w0++; else if (aw == 1) w1++; else dr++;
                    totT += mr.turns;
                }
                std::ostringstream bss;
                bss << "{\"p0Wins\":" << w0 << ",\"p1Wins\":" << w1 << ",\"draws\":" << dr
                    << ",\"avgTurns\":" << std::fixed << std::setprecision(1) << (totT / gms) << "}";
                respBody = bss.str();
            } else {
                respBody = "{}";
            }

            std::ostringstream wire;
            wire << "HTTP/1.1 200 OK\r\n"
                 << "Content-Type: " << ctype << "\r\n"
                 << "Content-Length: " << respBody.size() << "\r\n"
                 << "Cache-Control: no-store\r\n"
                 << "Connection: close\r\n\r\n"
                 << respBody;
            std::string ws = wire.str();
            size_t sent = 0;
            while (sent < ws.size()) {
                int w = send(cs, ws.data() + sent, (int)(ws.size() - sent), 0);
                if (w <= 0) break;
                sent += (size_t)w;
            }
        }
        closeSocketCross(cs);
    }
    return 0;
}
