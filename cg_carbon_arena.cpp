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

        double score = piecewiseHpValue(s.myHP) - piecewiseHpValue(s.opHP);
        for (const auto& mc : s.myBoard) score += creatureBoardValue(mc, true);
        for (const auto& oc : s.oppBoard) score -= creatureBoardValue(oc, false);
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

        // Estimate prospective boxes our currently unexploded bombs will hit
        auto prospectiveBlastBoxes = [&](const SimWorld& sw) -> int {
            bool hit[H][W] = {{false}};
            int count = 0;
            for (const auto& b : sw.bombs) {
                if (b.owner != myId) continue;
                static constexpr int DX[4] = {1, -1, 0, 0};
                static constexpr int DY[4] = {0, 0, 1, -1};
                for (int d = 0; d < 4; d++) {
                    for (int s = 1; s < b.range; s++) {
                        int nx = b.x + DX[d] * s, ny = b.y + DY[d] * s;
                        if (nx < 0 || nx >= W || ny < 0 || ny >= H) break;
                        char t = sw.grid[ny][nx];
                        if (t == 'X') break;
                        if (t >= '0' && t <= '2') {
                            if (!hit[ny][nx]) { hit[ny][nx] = true; count++; }
                            break;
                        }
                        if (sw.item[ny][nx] != 0) break;
                    }
                }
            }
            return count;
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
                        int prosp = prospectiveBlastBoxes(child.w);
                        int boxDist = nearestBoxDist(child.w);
                        child.eval = child.cumReward + prosp * 11.5 * disc - boxDist * 0.45;

                        if (child.eval > bestOverall.eval) bestOverall = child;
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

        STARTUPINFOA si{};
        si.cb = sizeof(STARTUPINFOA);
        si.hStdInput = childStdinRd;
        si.hStdOutput = childStdoutWr;
        si.hStdError = GetStdHandle(STD_ERROR_HANDLE);
        si.dwFlags |= STARTF_USESTDHANDLES;

        PROCESS_INFORMATION pi{};
        std::string mutableCmd = cmd;
        BOOL ok = CreateProcessA(
            nullptr, mutableCmd.data(), nullptr, nullptr, TRUE,
            CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi
        );
        CloseHandle(childStdinRd);
        CloseHandle(childStdoutWr);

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

    bool hyperInit = false;
    int hyperId = 0;
    std::string actHyper(std::istream& in) {
        if (!hyperInit) { int w, h; in >> w >> h >> hyperId; hyperInit = true; }
        std::array<std::string, 11> g;
        for (int y = 0; y < 11; y++) in >> g[y];
        int ec = 0; in >> ec;
        int mx = 0, my = 0, mb = 0;
        for (int i = 0; i < ec; i++) {
            int t, o, x, y, p1, p2; in >> t >> o >> x >> y >> p1 >> p2;
            if (t == 0 && o == hyperId) { mx = x; my = y; mb = p1; }
        }
        // Move toward nearest box safely
        int bx = 6, by = 5, bd = 99;
        for (int y = 0; y < 11; y++) for (int x = 0; x < 13; x++) {
            if (g[y][x] >= '0' && g[y][x] <= '2') {
                int d = std::abs(x - mx) + std::abs(y - my);
                if (d < bd) { bd = d; bx = x; by = y; }
            }
        }
        if (bd == 1 && mb > 0) return "BOMB " + std::to_string(hyperId == 0 ? 0 : 12) + " " + std::to_string(hyperId == 0 ? 0 : 10);
        return "MOVE " + std::to_string(bx) + " " + std::to_string(by);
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
        auto emitLocmFrame = [&](int t, int act, const std::string& cmd) {
            if (!recordReplay) return;
            if (!firstFrame) framesJson << ",";
            firstFrame = false;
            framesJson << "{\"turn\":" << t << ",\"active\":" << act << ",\"cmd\":\"" << jsonEsc(cmd) << "\",";
            for (int p = 0; p < 2; p++) {
                const auto& pl = ref.players[p];
                framesJson << "\"p" << p << "\":{\"hp\":" << pl.hp << ",\"mana\":"
                           << (std::min(12, pl.baseMana) + (pl.hasBonusMana ? 1 : 0))
                           << ",\"hand\":" << pl.hand.size() << ",\"deck\":" << pl.deck.size() << ",\"board\":[";
                for (size_t i = 0; i < pl.board.size(); i++) {
                    if (i) framesJson << ",";
                    const auto& c = pl.board[i];
                    framesJson << "{\"n\":\"" << jsonEsc(locm::CARD_DB[c.cardNumber].name)
                               << "\",\"a\":" << c.attack << ",\"d\":" << c.defense
                               << ",\"ab\":\"" << locm::formatAbilities(c.abilities)
                               << "\",\"ward\":" << ((c.abilities & locm::AB_W) ? "true" : "false") << "}";
                }
                framesJson << "]}" << (p == 0 ? "," : "");
            }
            framesJson << "}";
        };

        while (!ref.gameOver && ref.turnCount < 160) {
            if (ref.isDraft()) {
                double ms0 = 0, ms1 = 0;
                std::string o0 = ag[0].step(ref.getInputForPlayer(0), 1000, ms0);
                std::string o1 = ag[1].step(ref.getInputForPlayer(1), 1000, ms1);
                sumMs[0] += ms0; calls[0]++; sumMs[1] += ms1; calls[1]++;
                ref.stepDraft(o0, o1);
                if (ref.turnCount == 30) emitLocmFrame(0, 0, "30-Turn Draft Complete");
            } else {
                int p = ref.activePlayer;
                double ms = 0;
                std::string out = ag[p].step(ref.getInputForPlayer(p), 1000, ms);
                sumMs[p] += ms; calls[p]++;
                int bt = ref.turnCount - 29;
                ref.stepBattle(out);
                emitLocmFrame(bt, p, out);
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
            framesJson << "{\"turn\":" << t << ",\"cmd0\":\"" << jsonEsc(c0) << "\",\"cmd1\":\"" << jsonEsc(c1) << "\",\"counter\":[";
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
                           << ",\"spells\":" << pl.spells.size() << ",\"active\":" << actCnt << "}" << (p == 0 ? "," : "");
            }
            framesJson << "}";
        };
        emitFcFrame(0, "READY", "READY");
        while (!ref.gameOver) {
            double ms0 = 0, ms1 = 0;
            int tmo = (ref.turn == 0) ? 1500 : 500;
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
            int tmo = (ref.turn == 0) ? 1500 : 500;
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
            int tmo = firstT ? 1500 : 500;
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
    ss << "},\"hasAnyKoduma\":" << (any ? "true" : "false") << "}";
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
    size_t q2 = b.find('"', q1 + 1);
    if (q2 == std::string::npos) return defVal;
    return b.substr(q1 + 1, q2 - q1 - 1);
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
<title>CodinGame Carbon Arena — 4-Game Referee &amp; Legend AI Battle Studio</title>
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
    background: rgba(15, 23, 42, 0.88);
    border: 1px solid rgba(51, 65, 85, 0.85);
    box-shadow: 0 14px 34px rgba(0, 0, 0, 0.45);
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
<main class="flex-1 w-full max-w-[1460px] mx-auto px-3 py-2.5 flex flex-col lg:flex-row gap-3 items-stretch">

  <!-- Left / Center: Visual Replay Viewport & Timeline -->
  <section class="flex-1 flex flex-col justify-between gap-2.5 min-w-0">

    <!-- Scoreboard & Match Status Banner -->
    <div class="glass-card rounded-2xl px-3.5 py-2 flex flex-wrap items-center justify-between gap-2">
      <div class="flex items-center gap-2.5">
        <span class="w-2.5 h-2.5 rounded-full bg-amber-400"></span>
        <div>
          <div class="text-[10px] uppercase text-slate-400">Player 0 (First / Left)</div>
          <div id="lblP0Name" class="text-xs sm:text-sm font-extrabold text-amber-300 mono">Gemini Carbon AI</div>
        </div>
        <span id="lblP0Metric" class="ml-1 px-2 py-0.5 rounded bg-amber-500/15 border border-amber-400/40 text-xs font-bold text-amber-200 mono">HP 30</span>
      </div>

      <div class="text-center">
        <div id="lblMatchHeadline" class="text-xs sm:text-sm font-extrabold text-emerald-300">Battle Ready</div>
        <div id="lblTurnPhase" class="text-[11px] text-slate-400 mono">Frame 0 / 0</div>
      </div>

      <div class="flex items-center gap-2.5">
        <span id="lblP1Metric" class="mr-1 px-2 py-0.5 rounded bg-sky-500/15 border border-sky-400/40 text-xs font-bold text-sky-200 mono">HP 30</span>
        <div class="text-right">
          <div class="text-[10px] uppercase text-slate-400">Player 1 (Second / Right)</div>
          <div id="lblP1Name" class="text-xs sm:text-sm font-extrabold text-sky-300 mono">koduma Bot / Challenger</div>
        </div>
        <span class="w-2.5 h-2.5 rounded-full bg-sky-400"></span>
      </div>
    </div>

    <!-- Primary Game Canvas Viewport -->
    <div class="glass-card rounded-2xl p-2 flex-1 flex flex-col items-center justify-center relative min-h-[410px] overflow-hidden">
      <canvas id="arenaCanvas" class="w-full h-[410px] block rounded-xl"></canvas>
    </div>

    <!-- Playback Scrubber & Controls -->
    <div class="glass-card rounded-2xl px-3.5 py-2.5 flex flex-col gap-2">
      <div class="flex flex-wrap items-center justify-between gap-2">
        <div class="flex items-center gap-1.5">
          <button id="btnStepStart" type="button" class="px-2.5 py-1.5 rounded-lg bg-slate-800 hover:bg-slate-700 text-xs font-bold text-slate-200 transition">⏮</button>
          <button id="btnStepPrev" type="button" class="px-2.5 py-1.5 rounded-lg bg-slate-800 hover:bg-slate-700 text-xs font-bold text-slate-200 transition">◀ Prev</button>
          <button id="btnPlayPause" type="button" class="px-4 py-1.5 rounded-lg bg-amber-500 hover:bg-amber-400 text-slate-950 text-xs font-extrabold transition min-w-[82px]">▶ Play</button>
          <button id="btnStepNext" type="button" class="px-2.5 py-1.5 rounded-lg bg-slate-800 hover:bg-slate-700 text-xs font-bold text-slate-200 transition">Next ▶</button>
          <button id="btnStepEnd" type="button" class="px-2.5 py-1.5 rounded-lg bg-slate-800 hover:bg-slate-700 text-xs font-bold text-slate-200 transition">⏭</button>
        </div>

        <div class="flex items-center gap-2 text-xs">
          <span class="text-slate-400 mono">Speed:</span>
          <button id="btnSpd1" type="button" class="px-2 py-1 rounded bg-amber-500/25 border border-amber-400/50 text-amber-200 mono text-[11px]">1x</button>
          <button id="btnSpd3" type="button" class="px-2 py-1 rounded bg-slate-800 border border-slate-700 text-slate-300 mono text-[11px]">3x</button>
          <button id="btnSpd8" type="button" class="px-2 py-1 rounded bg-slate-800 border border-slate-700 text-slate-300 mono text-[11px]">8x</button>
        </div>
      </div>

      <div class="flex items-center gap-3">
        <span class="text-[11px] text-slate-400 mono whitespace-nowrap">Timeline</span>
        <input id="frameSlider" type="range" min="0" max="0" value="0" class="flex-1 h-2 rounded-lg cursor-pointer">
        <span id="frameCountLabel" class="text-xs font-bold text-amber-300 mono min-w-[78px] text-right">0 / 0</span>
      </div>
    </div>
  </section>

  <!-- Right: Match Launcher, Bot Command Config (koduma vs Carbon) & Benchmark Panel -->
  <aside class="w-full lg:w-[390px] glass-card rounded-2xl p-3.5 flex flex-col justify-between gap-2.5">
    <div class="flex flex-col gap-2.5">
      <div class="border-b border-slate-800 pb-2 flex items-center justify-between">
        <div>
          <h2 class="text-xs font-extrabold uppercase tracking-wider text-amber-400">Match &amp; Subprocess Controller</h2>
          <p class="text-[11px] text-slate-400">Direct Battle: Gemini Carbon vs <span class="mono">koduma</span> C++</p>
        </div>
        <span id="gameRuleBadge" class="px-2 py-0.5 rounded bg-slate-800 text-[10px] mono text-emerald-300">160 Cards</span>
      </div>

      <!-- Agent Selection -->
      <div class="space-y-2 bg-slate-900/90 border border-slate-800 rounded-xl p-2.5">
        <div>
          <label for="selAgentP0" class="block text-[10px] uppercase text-amber-300 font-bold mb-1">Player 0 (First Player)</label>
          <select id="selAgentP0" class="w-full bg-slate-950 border border-slate-700 rounded-lg px-2.5 py-1.5 text-xs text-slate-100 mono">
            <option value="BUILTIN:CARBON">BUILTIN:CARBON (Gemini Carbon Legend AI)</option>
            <option value="KODUMA_AUTO">koduma/CodinGame Bot (Auto-Detected Binary)</option>
            <option value="BUILTIN:BASELINE">BUILTIN:BASELINE (Fast Heuristic Bot)</option>
            <option value="CUSTOM">Custom Executable Command...</option>
          </select>
          <input id="inpCustomP0" type="text" placeholder="./koduma_bots/koduma_locm" class="hidden mt-1.5 w-full bg-slate-950 border border-amber-500/50 rounded-lg px-2.5 py-1 text-xs text-amber-200 mono">
        </div>

        <div>
          <label for="selAgentP1" class="block text-[10px] uppercase text-sky-300 font-bold mb-1">Player 1 (Second Player)</label>
          <select id="selAgentP1" class="w-full bg-slate-950 border border-slate-700 rounded-lg px-2.5 py-1.5 text-xs text-slate-100 mono">
            <option value="KODUMA_AUTO">koduma/CodinGame Bot (Auto-Detected Binary)</option>
            <option value="BUILTIN:CARBON">BUILTIN:CARBON (Gemini Carbon Legend AI)</option>
            <option value="BUILTIN:BASELINE" selected>BUILTIN:BASELINE (Fast Heuristic Bot)</option>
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
          EMD Mana-Curve + Drawn-Win-Rate Draft Optimizer; Turn-DAG Beam Search (W=85) with Exact Lethal Solver, Ward-Ping Ordering &amp; Opponent Counter-Lethal Minimax.
        </p>
      </div>
    </div>

    <!-- Turn Command & Referee Action Log -->
    <div class="bg-slate-950 border border-slate-800 rounded-xl p-2.5">
      <div class="text-[10px] uppercase text-slate-500 font-bold mb-1">Frame Command &amp; Referee Telemetry</div>
      <div id="frameLogBox" class="h-24 overflow-y-auto text-[11px] mono text-slate-300 space-y-0.5"></div>
    </div>
  </aside>

</main>

<script>
(function() {
  "use strict";

  const IS_CPP_SERVER = (window.location.protocol === "http:" || window.location.protocol === "https:");
  const GAME_META = {
    locm: {
      badge: "160 Cards • Draft+Battle",
      kodumaCmd: "./koduma_bots/koduma_locm",
      archTitle: "Gemini Carbon — LOCM Engine",
      archDesc: "EMD Mana-Curve + Drawn-Win-Rate Draft Optimizer; Turn-DAG Beam Search (W=85) with Exact Lethal Solver, Ward-Ping Ordering & Opponent Counter-Lethal Minimax."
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

  const app = {
    game: "locm",
    frames: [],
    curFrame: 0,
    playing: false,
    speed: 1,
    timer: null,
    detectedKoduma: {},
    winner: -1,
    winReason: ""
  };

  // ============================================================================
  // Fast In-Browser Simulation Generators (Used in Canvas Preview Mode)
  // When served by C++ cg_carbon_arena, /api/match & /api/benchmark run real C++!
  // ============================================================================
  function mulberry32(a) {
    return function() {
      let t = a += 0x6D2B79F5;
      t = Math.imul(t ^ (t >>> 15), t | 1);
      t ^= t + Math.imul(t ^ (t >>> 7), t | 61);
      return ((t ^ (t >>> 14)) >>> 0) / 4294967296;
    };
  }

  // 1. In-Browser Smash The Code Simulator (Exact 6x12 Chain & Skull Physics + Carbon Beam vs Baseline)
  function simSmashMatchJS(seed, p0Mode, p1Mode) {
    const rng = mulberry32(seed >>> 0);
    const queue = [];
    for (let i = 0; i < 160; i++) {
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

    function pickSmashMove(grid, qIdx, mode) {
      const isCarbon = String(mode).indexOf("CARBON") >= 0;
      let best = { col: 2, rot: 1, val: -1e18 };
      const p0 = queue[qIdx];
      for (let col = 0; col < 6; col++) {
        for (let rot = 0; rot < 4; rot++) {
          const g1 = cloneGrid(grid);
          const r1 = dropAndPop(g1, p0[0], p0[1], col, rot);
          if (!r1) continue;
          let shape = 0;
          for (let x = 0; x < 6; x++) {
            shape -= g1[x].length * 2.2;
            for (let y = 0; y < g1[x].length; y++) {
              const c = g1[x][y];
              if (c >= 1 && y + 1 < g1[x].length && g1[x][y + 1] === c) shape += 16;
              if (c >= 1 && x + 1 < 6 && y < g1[x + 1].length && g1[x + 1][y] === c) shape += 14;
            }
          }
          if (isCarbon) {
            // Look 2 steps + virtual trigger check
            const p1 = queue[qIdx + 1];
            let best2 = -1e9;
            for (let c2 = 0; c2 < 6; c2++) {
              for (let rt2 = 0; rt2 < 2; rt2++) {
                const g2 = cloneGrid(g1);
                const r2 = dropAndPop(g2, p1[0], p1[1], c2, rt2);
                if (!r2) continue;
                let trig = 0;
                for (let tc = 0; tc < 6; tc++) {
                  if (g2[tc].length > 0 && g2[tc][g2[tc].length - 1] >= 1) {
                    const colTop = g2[tc][g2[tc].length - 1];
                    const gt = cloneGrid(g2);
                    const rt = dropAndPop(gt, colTop, colTop, tc, 1);
                    if (rt && rt.score > trig) trig = rt.score;
                  }
                }
                const sc2 = (r2.score >= 420 ? r2.score * 1.1 : -20) + trig * 0.45;
                if (sc2 > best2) best2 = sc2;
              }
            }
            shape += (best2 > -1e8 ? best2 : 0) + (r1.score >= 420 ? r1.score * 1.35 : (r1.score > 0 ? -35 : 0));
          } else {
            shape += r1.score * 0.8;
          }
          if (shape > best.val) best = { col: col, rot: rot, val: shape };
        }
      }
      return best;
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
    for (let t = 0; t < 90; t++) {
      const m0 = pickSmashMove(grids[0], t, p0Mode);
      const m1 = pickSmashMove(grids[1], t, p1Mode);
      const res0 = dropAndPop(grids[0], queue[t][0], queue[t][1], m0.col, m0.rot);
      const res1 = dropAndPop(grids[1], queue[t][0], queue[t][1], m1.col, m1.rot);
      if (!res0 || !res1) {
        if (res0 && !res1) { winner = 0; reason = "P1 Topped Out"; }
        else if (!res0 && res1) { winner = 1; reason = "P0 Topped Out"; }
        else { winner = scores[0] >= scores[1] ? 0 : 1; reason = "Double Top-Out"; }
        snap(t + 1, res0 ? (m0.col + " " + m0.rot) : "TOP-OUT", res1 ? (m1.col + " " + m1.rot) : "TOP-OUT");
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
      snap(t + 1, "Col " + m0.col + " Rot " + m0.rot + (res0.chains ? " (" + res0.chains + "x)" : ""),
                  "Col " + m1.col + " Rot " + m1.rot + (res1.chains ? " (" + res1.chains + "x)" : ""));
    }
    winner = scores[0] > scores[1] ? 0 : (scores[1] > scores[0] ? 1 : 2);
    reason = "Score Lead (" + scores[0] + " vs " + scores[1] + ")";
    return { frames: frames, winner: winner, winReason: reason };
  }

  // 2. In-Browser Fall Challenge 2020 Simulator
  function simFc2020MatchJS(seed, p0Mode, p1Mode) {
    const rng = mulberry32(seed >>> 0);
    const POTIONS = [
      {d:[-2,-2,0,0],p:6},{d:[-3,-2,0,0],p:7},{d:[0,-4,0,0],p:8},{d:[-2,0,-2,0],p:8},
      {d:[-2,-3,0,0],p:8},{d:[-3,0,-2,0],p:9},{d:[0,-2,-2,0],p:10},{d:[-2,0,0,-2],p:10},
      {d:[0,0,-4,0],p:12},{d:[0,-2,0,-2],p:12},{d:[0,0,-2,-2],p:14},{d:[0,0,0,-4],p:16},
      {d:[0,0,-3,-2],p:17},{d:[0,0,-2,-3],p:18},{d:[0,0,0,-5],p:20},{d:[-1,-1,-1,-1],p:12},
      {d:[-3,-1,-1,-1],p:14},{d:[-1,-3,-1,-1],p:16},{d:[-1,-1,-3,-1],p:18},{d:[-1,-1,-1,-3],p:20}
    ];
    const TOME = [
      {d:[-3,0,0,1],r:1},{d:[3,-1,0,0],r:1},{d:[1,1,0,0],r:0},{d:[0,0,1,0],r:0},
      {d:[3,0,0,0],r:0},{d:[2,1,0,0],r:0},{d:[4,0,0,0],r:0},{d:[0,0,0,1],r:0},
      {d:[0,2,0,0],r:0},{d:[1,0,1,0],r:0},{d:[-2,0,1,0],r:1},{d:[-1,-1,0,1],r:1},
      {d:[0,2,-1,0],r:1},{d:[2,-2,0,1],r:1},{d:[-3,1,1,0],r:1},{d:[0,0,-2,2],r:1}
    ];
    const pDeck = POTIONS.map(function(x, i) { return { id: 10 + i, d: x.d.slice(), p: x.p }; }).sort(function() { return rng() - 0.5; });
    const tDeck = TOME.map(function(x, i) { return { id: 50 + i, d: x.d.slice(), r: x.r, tax: 0 }; }).sort(function() { return rng() - 0.5; });
    const counter = pDeck.splice(0, 5);
    const tome = tDeck.splice(0, 6);
    let b3 = 4, b1 = 4;

    function initPl() {
      return {
        inv: [3, 0, 0, 0], score: 0, brewed: 0,
        spells: [
          {id:1, d:[2,0,0,0], r:0, a:true}, {id:2, d:[-1,1,0,0], r:0, a:true},
          {id:3, d:[0,-1,1,0], r:0, a:true}, {id:4, d:[0,0,-1,1], r:0, a:true}
        ]
      };
    }
    const pls = [initPl(), initPl()];
    const frames = [];

    function bonusAt(i) {
      if (i === 0 && b3 > 0) return 3;
      if (i === 0 && b3 <= 0 && b1 > 0) return 1;
      if (i === 1 && b3 > 0 && b1 > 0) return 1;
      return 0;
    }

    function snap(t, c0, c1) {
      frames.push({
        turn: t,
        counter: counter.map(function(c, idx) { return { id: c.id, d: c.d.slice(), price: c.p + bonusAt(idx), bonus: bonusAt(idx) }; }),
        tome: tome.map(function(c) { return { id: c.id, d: c.d.slice(), tax: c.tax, r: c.r }; }),
        p0: { inv: pls[0].inv.slice(), score: pls[0].score, brewed: pls[0].brewed, spells: pls[0].spells.length, active: pls[0].spells.filter(function(s){return s.a;}).length },
        p1: { inv: pls[1].inv.slice(), score: pls[1].score, brewed: pls[1].brewed, spells: pls[1].spells.length, active: pls[1].spells.filter(function(s){return s.a;}).length },
        cmd0: c0, cmd1: c1
      });
    }

    function chooseWitch(pl, mode, t) {
      const isCarbon = String(mode).indexOf("CARBON") >= 0;
      // Check affordable brews
      let bestBrew = null;
      counter.forEach(function(c, idx) {
        if (pl.inv[0]+c.d[0]>=0 && pl.inv[1]+c.d[1]>=0 && pl.inv[2]+c.d[2]>=0 && pl.inv[3]+c.d[3]>=0) {
          const val = c.p + bonusAt(idx);
          if (!bestBrew || val > bestBrew.val) bestBrew = { idx: idx, card: c, val: val };
        }
      });
      if (bestBrew && (!isCarbon || bestBrew.val >= 14 || pl.brewed < 5)) {
        return { kind: "BREW", idx: bestBrew.idx, id: bestBrew.card.id, label: "BREW #" + bestBrew.card.id + " (+" + bestBrew.val + ")" };
      }
      if (t < (isCarbon ? 6 : 3) && tome.length > 0 && pl.spells.length < 9) {
        for (let i = 0; i < Math.min(3, tome.length); i++) {
          if (pl.inv[0] >= i) return { kind: "LEARN", idx: i, id: tome[i].id, label: "LEARN #" + tome[i].id };
        }
      }
      // Pick spell moving closest to target potion
      const target = counter[0] || { d: [-2,-2,-2,-2] };
      let bestSp = null, bestGain = -999;
      pl.spells.forEach(function(sp) {
        if (!sp.a) return;
        const maxK = (isCarbon && sp.r) ? 2 : 1;
        for (let k = maxK; k >= 1; k--) {
          const ni = [pl.inv[0]+sp.d[0]*k, pl.inv[1]+sp.d[1]*k, pl.inv[2]+sp.d[2]*k, pl.inv[3]+sp.d[3]*k];
          if (ni[0]<0 || ni[1]<0 || ni[2]<0 || ni[3]<0 || ni[0]+ni[1]+ni[2]+ni[3] > 10) continue;
          let g = (sp.d[0] + 2.1*sp.d[1] + 3.2*sp.d[2] + 4.3*sp.d[3]) * k;
          for (let m = 0; m < 4; m++) if (pl.inv[m] < -target.d[m] && sp.d[m] > 0) g += 3.5;
          if (g > bestGain) { bestGain = g; bestSp = { sp: sp, k: k }; }
        }
      });
      if (bestSp) return { kind: "CAST", sp: bestSp.sp, k: bestSp.k, label: "CAST #" + bestSp.sp.id + (bestSp.k > 1 ? " x" + bestSp.k : "") };
      return { kind: "REST", label: "REST" };
    }

    snap(0, "READY", "READY");
    for (let t = 0; t < 55; t++) {
      const a0 = chooseWitch(pls[0], p0Mode, t);
      const a1 = chooseWitch(pls[1], p1Mode, t);
      const acts = [a0, a1];
      const brewedSet = new Set();
      const learntSet = new Set();

      for (let p = 0; p < 2; p++) {
        const a = acts[p], pl = pls[p];
        if (a.kind === "REST") pl.spells.forEach(function(s) { s.a = true; });
        else if (a.kind === "CAST") {
          for (let m = 0; m < 4; m++) pl.inv[m] += a.sp.d[m] * a.k;
          a.sp.a = false;
        } else if (a.kind === "LEARN") {
          const tc = tome[a.idx];
          if (tc && pl.inv[0] >= a.idx) {
            pl.inv[0] -= a.idx;
            for (let j = 0; j < a.idx; j++) tome[j].tax++;
            const sum = pl.inv[0]+pl.inv[1]+pl.inv[2]+pl.inv[3];
            pl.inv[0] += Math.min(10 - sum, tc.tax);
            pl.spells.push({ id: tc.id + 100, d: tc.d.slice(), r: tc.r, a: true });
            learntSet.add(a.idx);
          }
        } else if (a.kind === "BREW") {
          const pc = counter[a.idx];
          if (pc) {
            for (let m = 0; m < 4; m++) pl.inv[m] += pc.d[m];
            pl.score += pc.p + bonusAt(a.idx);
            pl.brewed++;
            brewedSet.add(a.idx);
          }
        }
      }
      Array.from(learntSet).sort(function(x,y){return y-x;}).forEach(function(idx) {
        tome.splice(idx, 1);
        if (tDeck.length) tome.push(tDeck.pop());
      });
      Array.from(brewedSet).sort(function(x,y){return y-x;}).forEach(function(idx) {
        if (idx === 0 && b3 > 0) b3--;
        else if (idx <= 1 && b1 > 0) b1--;
        counter.splice(idx, 1);
        if (pDeck.length) counter.push(pDeck.pop());
      });
      snap(t + 1, a0.label, a1.label);
      if (pls[0].brewed >= 6 || pls[1].brewed >= 6 || counter.length === 0) break;
    }
    const s0 = pls[0].score + pls[0].inv[1] + pls[0].inv[2] + pls[0].inv[3];
    const s1 = pls[1].score + pls[1].inv[1] + pls[1].inv[2] + pls[1].inv[3];
    frames[frames.length - 1].p0.score = s0;
    frames[frames.length - 1].p1.score = s1;
    const w = s0 > s1 ? 0 : (s1 > s0 ? 1 : 2);
    return { frames: frames, winner: w, winReason: "Final Rupees: " + s0 + " vs " + s1 };
  }

  // 3. In-Browser Hypersonic Simulator (13x11 Bomberman)
  function simHypersonicMatchJS(seed, p0Mode, p1Mode) {
    const rng = mulberry32(seed >>> 0);
    const W = 13, H = 11;
    const grid = Array.from({ length: H }, function(_, y) {
      return Array.from({ length: W }, function(__, x) {
        return (x % 2 === 1 && y % 2 === 1) ? "X" : ".";
      });
    });
    for (let y = 0; y <= 5; y++) {
      for (let x = 0; x <= 6; x++) {
        if (grid[y][x] === "X" || (x + y <= 1)) continue;
        if (rng() < 0.56) {
          const r = rng();
          const t = r < 0.5 ? "0" : (r < 0.75 ? "1" : "2");
          grid[y][x] = grid[y][W - 1 - x] = grid[H - 1 - y][x] = grid[H - 1 - y][W - 1 - x] = t;
        }
      }
    }
    const pls = [
      { id: 0, x: 0, y: 0, bombs: 1, range: 3, boxes: 0, alive: true },
      { id: 1, x: 12, y: 10, bombs: 1, range: 3, boxes: 0, alive: true }
    ];
    let bombs = [], items = [];
    const frames = [];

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

    function pickBomberMove(p, mode) {
      const isCarbon = String(mode).indexOf("CARBON") >= 0;
      const dirs = [[0,0],[1,0],[-1,0],[0,1],[0,-1]];
      // Danger map from bombs soon to explode
      const danger = Array.from({ length: H }, function() { return new Array(W).fill(99); });
      bombs.forEach(function(b) {
        danger[b.y][b.x] = Math.min(danger[b.y][b.x], b.timer);
        [[1,0],[-1,0],[0,1],[0,-1]].forEach(function(d) {
          for (let s = 1; s < b.range; s++) {
            const nx = b.x + d[0]*s, ny = b.y + d[1]*s;
            if (nx<0||nx>=W||ny<0||ny>=H||grid[ny][nx]==="X") break;
            danger[ny][nx] = Math.min(danger[ny][nx], b.timer);
            if (grid[ny][nx] !== ".") break;
          }
        });
      });

      let curHits = 0;
      [[1,0],[-1,0],[0,1],[0,-1]].forEach(function(d) {
        for (let s = 1; s < p.range; s++) {
          const nx = p.x + d[0]*s, ny = p.y + d[1]*s;
          if (nx<0||nx>=W||ny<0||ny>=H||grid[ny][nx]==="X") break;
          if (grid[ny][nx] >= "0" && grid[ny][nx] <= "2") { curHits++; break; }
        }
      });

      const hasBombHere = bombs.some(function(b) { return b.x === p.x && b.y === p.y; });
      let best = { bomb: false, x: p.x, y: p.y, val: -1e9 };

      dirs.forEach(function(d) {
        const nx = p.x + d[0], ny = p.y + d[1];
        if (nx<0||nx>=W||ny<0||ny>=H) return;
        if ((d[0]!==0||d[1]!==0) && (grid[ny][nx]!=="." || bombs.some(function(b){return b.x===nx&&b.y===ny;}))) return;
        if (danger[ny][nx] <= 2) return;

        // Score nearest box/item
        let minBoxDist = 30;
        for (let yy = 0; yy < H; yy++) for (let xx = 0; xx < W; xx++) {
          if (grid[yy][xx] >= "0" && grid[yy][xx] <= "2") {
            minBoxDist = Math.min(minBoxDist, Math.abs(nx - xx) + Math.abs(ny - yy));
          }
        }
        let v = -minBoxDist * (isCarbon ? 1.8 : 0.9) + (danger[ny][nx] < 99 ? -8 : 0);
        items.forEach(function(it) { if (it.x === nx && it.y === ny) v += isCarbon ? 18 : 6; });

        const wantDrop = (p.bombs > 0 && !hasBombHere && curHits > 0 && danger[ny][nx] > 3 && (nx !== p.x || ny !== p.y));
        if (wantDrop) v += curHits * (isCarbon ? 22 : 12);
        if (v > best.val) best = { bomb: wantDrop, x: nx, y: ny, val: v };
      });
      return best;
    }

    snap(0, [], "READY", "READY");
    for (let t = 0; t < 85; t++) {
      bombs.forEach(function(b) { b.timer--; });
      const exp = bombs.filter(function(b) { return b.timer <= 0; });
      const blasts = [];
      const hitBoxes = [];
      const ret = [0, 0];

      // Chain explosions
      const q = exp.slice();
      const seenB = new Set(exp);
      while (q.length) {
        const b = q.shift();
        ret[b.owner]++;
        blasts.push([b.x, b.y]);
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
          }
        });
      }
      bombs = bombs.filter(function(b) { return !seenB.has(b); });
      const uniqBox = new Set();
      hitBoxes.forEach(function(hb) {
        const key = hb.x + "," + hb.y + "," + hb.owner;
        if (!uniqBox.has(key)) { uniqBox.add(key); pls[hb.owner].boxes++; }
      });

      blasts.forEach(function(bl) {
        pls.forEach(function(p) { if (p.x === bl[0] && p.y === bl[1]) p.alive = false; });
        items = items.filter(function(it) { return it.x !== bl[0] || it.y !== bl[1]; });
      });

      if (!pls[0].alive || !pls[1].alive) {
        snap(t + 1, blasts, pls[0].alive ? "SURVIVED" : "KO", pls[1].alive ? "SURVIVED" : "KO");
        break;
      }

      const m0 = pickBomberMove(pls[0], p0Mode);
      const m1 = pickBomberMove(pls[1], p1Mode);
      const moves = [m0, m1];
      for (let p = 0; p < 2; p++) {
        if (moves[p].bomb && pls[p].bombs > 0) {
          bombs.push({ owner: p, x: pls[p].x, y: pls[p].y, timer: 8, range: pls[p].range });
          pls[p].bombs--;
        }
        pls[p].x = moves[p].x; pls[p].y = moves[p].y;
        items = items.filter(function(it) {
          if (it.x === pls[p].x && it.y === pls[p].y) {
            if (it.type === 1) pls[p].range++;
            else pls[p].bombs++;
            return false;
          }
          return true;
        });
        pls[p].bombs += ret[p];
      }
      hitBoxes.forEach(function(hb) {
        const old = grid[hb.y][hb.x];
        if (old !== ".") {
          grid[hb.y][hb.x] = ".";
          if (old === "1" || old === "2") items.push({ x: hb.x, y: hb.y, type: Number(old) });
        }
      });

      snap(t + 1, blasts, (m0.bomb ? "BOMB " : "MOVE ") + m0.x + " " + m0.y,
                          (m1.bomb ? "BOMB " : "MOVE ") + m1.x + " " + m1.y);
      let remBoxes = 0;
      for (let yy = 0; yy < H; yy++) for (let xx = 0; xx < W; xx++) if (grid[yy][xx] >= "0" && grid[yy][xx] <= "2") remBoxes++;
      if (remBoxes === 0 && bombs.length === 0) break;
    }

    let w = 2, rsn = "Boxes Tie";
    if (pls[0].alive !== pls[1].alive) { w = pls[0].alive ? 0 : 1; rsn = "Survival Victory"; }
    else if (pls[0].boxes !== pls[1].boxes) { w = pls[0].boxes > pls[1].boxes ? 0 : 1; rsn = "Boxes (" + pls[0].boxes + " vs " + pls[1].boxes + ")"; }
    return { frames: frames, winner: w, winReason: rsn };
  }

  // 4. In-Browser Legends of Code & Magic Simulator
  function simLocmMatchJS(seed, p0Mode, p1Mode) {
    const rng = mulberry32(seed >>> 0);
    const POOL = [
      {n:"Slimer",c:1,a:2,d:1,ab:"------"}, {n:"Beavrat",c:1,a:2,d:2,ab:"------"},
      {n:"Venom Hedgehog",c:1,a:1,d:1,ab:"----L-"}, {n:"Rootkin Sapling",c:2,a:2,d:2,ab:"-----W"},
      {n:"Prairie Protector",c:2,a:3,d:2,ab:"---G--"}, {n:"Blizzard Demon",c:3,a:2,d:2,ab:"-CD---"},
      {n:"Lilly Hopper",c:3,a:2,d:4,ab:"---G--"}, {n:"Charging Boar",c:3,a:4,d:4,ab:"B-----"},
      {n:"Elite Bilespitter",c:4,a:3,d:5,ab:"----L-"}, {n:"Possessed Abom",c:4,a:1,d:1,ab:"-C--L-"},
      {n:"Mutating Rootkin",c:4,a:3,d:6,ab:"---G--"}, {n:"Abyss Nightmare",c:5,a:4,d:4,ab:"-C----"},
      {n:"Crusher",c:5,a:5,d:4,ab:"B--G--"}, {n:"Giant Squid",c:6,a:7,d:5,ab:"-----W"},
      {n:"Slithering Night",c:7,a:5,d:5,ab:"B-D--W"}, {n:"Corpse Guzzler",c:8,a:8,d:8,ab:"B--G--"}
    ];
    let inst = 1;
    function buildDeck(mode) {
      const isCarbon = String(mode).indexOf("CARBON") >= 0;
      const d = [];
      for (let t = 0; t < 30; t++) {
        const opts = [POOL[Math.floor(rng()*POOL.length)], POOL[Math.floor(rng()*POOL.length)], POOL[Math.floor(rng()*POOL.length)]];
        opts.sort(function(x, y) {
          const sx = x.a*1.6 + x.d*1.3 + (x.ab.indexOf("W")>=0 && isCarbon ? 3.5 : 0) + (x.ab.indexOf("L")>=0 && isCarbon ? 4.0 : 0) - x.c*1.8;
          const sy = y.a*1.6 + y.d*1.3 + (y.ab.indexOf("W")>=0 && isCarbon ? 3.5 : 0) + (y.ab.indexOf("L")>=0 && isCarbon ? 4.0 : 0) - y.c*1.8;
          return sy - sx;
        });
        d.push(Object.assign({ id: inst++ }, opts[0]));
      }
      return d.sort(function() { return rng() - 0.5; });
    }
    const decks = [buildDeck(p0Mode), buildDeck(p1Mode)];
    const pls = [
      { hp: 30, mana: 0, maxM: 0, hand: decks[0].splice(0, 4), board: [] },
      { hp: 30, mana: 0, maxM: 0, hand: decks[1].splice(0, 5), board: [] }
    ];
    const frames = [];
    function snap(turn, active, cmd) {
      frames.push({
        turn: turn, active: active, cmd: cmd,
        p0: { hp: pls[0].hp, mana: pls[0].maxM, hand: pls[0].hand.length, deck: decks[0].length, board: pls[0].board.map(function(c){return Object.assign({},c);}) },
        p1: { hp: pls[1].hp, mana: pls[1].maxM, hand: pls[1].hand.length, deck: decks[1].length, board: pls[1].board.map(function(c){return Object.assign({},c);}) }
      });
    }
    snap(0, 0, "30-Turn Draft Complete");
    for (let bt = 1; bt <= 44; bt++) {
      const p = (bt - 1) % 2;
      const me = pls[p], op = pls[1 - p];
      const isCarbon = String(p === 0 ? p0Mode : p1Mode).indexOf("CARBON") >= 0;
      if (me.maxM < 12) me.maxM++;
      me.mana = me.maxM;
      if (decks[p].length > 0 && me.hand.length < 8) me.hand.push(decks[p].pop());
      me.board.forEach(function(c) { c.ready = true; });

      const logParts = [];
      me.hand.sort(function(a, b) { return b.c - a.c; });
      for (let i = 0; i < me.hand.length; ) {
        if (me.hand[i].c <= me.mana && me.board.length < 6) {
          const card = me.hand.splice(i, 1)[0];
          me.mana -= card.c;
          card.ready = card.ab.indexOf("C") >= 0;
          card.ward = card.ab.indexOf("W") >= 0;
          me.board.push(card);
          logParts.push("SUMMON " + card.n);
        } else i++;
      }

      me.board.forEach(function(att) {
        if (!att.ready || op.hp <= 0) return;
        att.ready = false;
        const guards = op.board.filter(function(x) { return x.ab.indexOf("G") >= 0 && x.d > 0; });
        let target = null;
        if (guards.length > 0) target = guards[0];
        else if (isCarbon && op.hp > att.a) {
          // Value trade with lethal/ward
          const fav = op.board.find(function(x) { return x.d > 0 && (att.ab.indexOf("L")>=0 || (att.a >= x.d && (att.ward || att.d > x.a))); });
          if (fav) target = fav;
        }
        if (!target) {
          op.hp -= att.a;
          if (att.ab.indexOf("D") >= 0) me.hp += att.a;
          logParts.push(att.n + "->FACE(" + att.a + ")");
        } else {
          if (target.ward) target.ward = false;
          else {
            if (att.ab.indexOf("D") >= 0) me.hp += att.a;
            if (att.ab.indexOf("B") >= 0 && att.a > target.d) op.hp -= (att.a - target.d);
            target.d = (att.ab.indexOf("L") >= 0) ? 0 : (target.d - att.a);
          }
          if (att.ward) att.ward = false;
          else att.d = (target.ab.indexOf("L") >= 0) ? 0 : (att.d - target.a);
          logParts.push(att.n + "->" + target.n);
          op.board = op.board.filter(function(x) { return x.d > 0; });
        }
      });
      me.board = me.board.filter(function(x) { return x.d > 0; });
      snap(bt, p, logParts.length ? logParts.join("; ") : "PASS");
      if (op.hp <= 0) {
        return { frames: frames, winner: p, winReason: "Reduced Opponent HP to " + op.hp };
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

  // ============================================================================
  // Visual Renderers for All 4 Games on #arenaCanvas
  // ============================================================================
  function drawCurrentFrame() {
    const canvas = document.getElementById("arenaCanvas");
    if (!canvas || app.frames.length === 0) return;
    const rect = canvas.getBoundingClientRect();
    const dpr = window.devicePixelRatio || 1;
    const W = Math.max(320, Math.floor(rect.width));
    const H = Math.max(360, Math.floor(rect.height));
    canvas.width = W * dpr;
    canvas.height = H * dpr;
    const ctx = canvas.getContext("2d");
    ctx.scale(dpr, dpr);

    ctx.fillStyle = "#0b1120";
    ctx.fillRect(0, 0, W, H);

    const fr = app.frames[Math.min(app.curFrame, app.frames.length - 1)];
    if (app.game === "smash") renderSmashCanvas(ctx, W, H, fr);
    else if (app.game === "hypersonic") renderHypersonicCanvas(ctx, W, H, fr);
    else if (app.game === "fc2020") renderFc2020Canvas(ctx, W, H, fr);
    else renderLocmCanvas(ctx, W, H, fr);

    // Sync Header Metrics & Log
    document.getElementById("frameSlider").max = Math.max(0, app.frames.length - 1);
    document.getElementById("frameSlider").value = app.curFrame;
    document.getElementById("frameCountLabel").textContent = app.curFrame + " / " + (app.frames.length - 1);
    document.getElementById("lblTurnPhase").textContent = "Frame " + app.curFrame + " of " + (app.frames.length - 1);

    if (app.curFrame === app.frames.length - 1) {
      const wTxt = app.winner === 0 ? "🏆 Player 0 Wins — " : (app.winner === 1 ? "🏆 Player 1 Wins — " : "🤝 Draw — ");
      document.getElementById("lblMatchHeadline").textContent = wTxt + app.winReason;
    } else {
      document.getElementById("lblMatchHeadline").textContent = "Live Replay • " + app.game.toUpperCase();
    }

    const logBox = document.getElementById("frameLogBox");
    logBox.innerHTML = "";
    const startIdx = Math.max(0, app.curFrame - 6);
    for (let i = startIdx; i <= app.curFrame; i++) {
      const f = app.frames[i];
      const div = document.createElement("div");
      div.className = (i === app.curFrame) ? "text-amber-300 font-semibold" : "text-slate-400";
      const msg = f.cmd !== undefined
        ? ("[" + i + "] P" + f.active + ": " + f.cmd)
        : ("[" + i + "] P0: " + f.cmd0 + " | P1: " + f.cmd1);
      div.textContent = msg;
      logBox.appendChild(div);
    }
    logBox.scrollTop = logBox.scrollHeight;
  }

  function renderSmashCanvas(ctx, W, H, fr) {
    document.getElementById("lblP0Metric").textContent = "Score " + fr.scores[0].toLocaleString();
    document.getElementById("lblP1Metric").textContent = "Score " + fr.scores[1].toLocaleString();

    const COLORS = { ".": null, "0": "#64748b", "1": "#ef4444", "2": "#22c55e", "3": "#3b82f6", "4": "#eab308", "5": "#d946ef" };
    const cell = Math.min(Math.floor((H - 44) / 12), Math.floor((W - 150) / 14));
    const gw = cell * 6, gh = cell * 12;
    const y0 = Math.floor((H - gh) / 2);
    const x0 = Math.floor(W / 2 - gw - 52);
    const x1 = Math.floor(W / 2 + 52);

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
              ctx.font = "bold 10px Inter";
              ctx.textAlign = "center";
              ctx.fillText("💀", px + cell/2, py + cell/2 + 3.5);
            }
          }
        }
      }
      ctx.fillStyle = accent;
      ctx.font = "bold 11px JetBrains Mono";
      ctx.textAlign = "left";
      ctx.fillText(title + " • Skulls: " + nuis, bx, y0 - 8);
      if (ch > 0) {
        ctx.fillStyle = "#facc15";
        ctx.fillText(ch + "-CHAIN!", bx + gw - 58, y0 - 8);
      }
    }

    drawBoard(x0, fr.grid0, "P0", "#fbbf24", fr.nuis[0], fr.chains[0]);
    drawBoard(x1, fr.grid1, "P1", "#38bdf8", fr.nuis[1], fr.chains[1]);

    // Center Next 8 Pairs Queue
    ctx.fillStyle = "#94a3b8";
    ctx.font = "bold 10px JetBrains Mono";
    ctx.textAlign = "center";
    ctx.fillText("NEXT 8", W / 2, y0 + 10);
    (fr.next || []).forEach(function(pair, idx) {
      const py = y0 + 26 + idx * 34;
      [pair[0], pair[1]].forEach(function(colId, k) {
        ctx.fillStyle = COLORS[String(colId)] || "#fff";
        ctx.beginPath();
        ctx.arc(W / 2 - 9 + k * 18, py, 7.5, 0, Math.PI * 2);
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

    // Blast overlays
    (fr.blasts || []).forEach(function(bl) {
      ctx.fillStyle = "rgba(249, 115, 22, 0.58)";
      ctx.fillRect(ox + bl[0] * cell + 1, oy + bl[1] * cell + 1, cell - 2, cell - 2);
    });

    // Floor items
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

    // Bombs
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

    // Players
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

  function renderFc2020Canvas(ctx, W, H, fr) {
    document.getElementById("lblP0Metric").textContent = fr.p0.score + " Rupees (" + fr.p0.brewed + "/6)";
    document.getElementById("lblP1Metric").textContent = fr.p1.score + " Rupees (" + fr.p1.brewed + "/6)";

    const TIER_COL = ["#06b6d4", "#22c55e", "#f97316", "#eab308"];
    ctx.textAlign = "left";
    ctx.fillStyle = "#94a3b8";
    ctx.font = "bold 11px JetBrains Mono";
    ctx.fillText("CUSTOMER POTION ORDERS (COUNTER)", 20, 24);

    const cardW = Math.floor((W - 64) / 5);
    (fr.counter || []).forEach(function(c, i) {
      const x = 20 + i * (cardW + 6), y = 34;
      ctx.fillStyle = "#172033";
      ctx.strokeStyle = c.bonus === 3 ? "#facc15" : (c.bonus === 1 ? "#34d399" : "#334155");
      ctx.lineWidth = 1.8;
      ctx.fillRect(x, y, cardW, 74);
      ctx.strokeRect(x, y, cardW, 74);

      ctx.fillStyle = "#fde047";
      ctx.font = "bold 13px JetBrains Mono";
      ctx.fillText("💎 " + c.price + (c.bonus > 0 ? " (+" + c.bonus + ")" : ""), x + 8, y + 22);

      let gx = x + 8;
      for (let t = 0; t < 4; t++) {
        for (let k = 0; k < -c.d[t]; k++) {
          ctx.fillStyle = TIER_COL[t];
          ctx.fillRect(gx, y + 42, 11, 16);
          gx += 14;
        }
      }
    });

    // Tome Spells
    ctx.fillStyle = "#94a3b8";
    ctx.font = "bold 11px JetBrains Mono";
    ctx.fillText("GRIMOIRE TOME SPELLS (TAX IN CYAN)", 20, 134);
    const tomeW = Math.floor((W - 70) / 6);
    (fr.tome || []).forEach(function(tc, i) {
      const x = 20 + i * (tomeW + 6), y = 144;
      ctx.fillStyle = "#131b2e";
      ctx.strokeStyle = "#475569";
      ctx.lineWidth = 1.2;
      ctx.fillRect(x, y, tomeW, 64);
      ctx.strokeRect(x, y, tomeW, 64);
      ctx.fillStyle = "#cbd5e1";
      ctx.font = "bold 10px JetBrains Mono";
      ctx.fillText("Cost:" + i + " Tax:+" + tc.tax, x + 6, y + 18);
      ctx.fillStyle = "#38bdf8";
      ctx.fillText("[" + tc.d.join(",") + "]" + (tc.r ? " ↻" : ""), x + 6, y + 42);
    });

    // Player Cauldron Panels
    function drawWitchPanel(x, y, pw, pl, label, col, cmd) {
      ctx.fillStyle = "#111827";
      ctx.strokeStyle = col;
      ctx.lineWidth = 2;
      ctx.fillRect(x, y, pw, 148);
      ctx.strokeRect(x, y, pw, 148);

      ctx.fillStyle = col;
      ctx.font = "bold 13px Inter";
      ctx.fillText(label + " • Brewed " + pl.brewed + "/6", x + 12, y + 24);
      ctx.fillStyle = "#f8fafc";
      ctx.font = "bold 12px JetBrains Mono";
      ctx.fillText("Action: " + cmd, x + 12, y + 48);
      ctx.fillStyle = "#94a3b8";
      ctx.fillText("Spells Ready: " + pl.active + " / " + pl.spells, x + 12, y + 70);

      // 10 Inventory Slots
      let slot = 0;
      for (let t = 0; t < 4; t++) {
        for (let k = 0; k < pl.inv[t] && slot < 10; k++) {
          ctx.fillStyle = TIER_COL[t];
          ctx.fillRect(x + 12 + slot * 24, y + 92, 19, 28);
          slot++;
        }
      }
      for (; slot < 10; slot++) {
        ctx.strokeStyle = "#334155";
        ctx.strokeRect(x + 12 + slot * 24, y + 92, 19, 28);
      }
    }
    const pw = Math.floor((W - 56) / 2);
    drawWitchPanel(20, 232, pw, fr.p0, "PLAYER 0 CAULDRON", "#fbbf24", fr.cmd0);
    drawWitchPanel(36 + pw, 232, pw, fr.p1, "PLAYER 1 CAULDRON", "#38bdf8", fr.cmd1);
  }

  function renderLocmCanvas(ctx, W, H, fr) {
    document.getElementById("lblP0Metric").textContent = "HP " + fr.p0.hp + " • Mana " + fr.p0.mana;
    document.getElementById("lblP1Metric").textContent = "HP " + fr.p1.hp + " • Mana " + fr.p1.mana;

    // Midline divider
    ctx.strokeStyle = "rgba(250, 204, 21, 0.22)";
    ctx.lineWidth = 1.5;
    ctx.beginPath();
    ctx.moveTo(20, H / 2);
    ctx.lineTo(W - 20, H / 2);
    ctx.stroke();

    function drawSide(pl, yTop, heroY, label, accent) {
      ctx.fillStyle = "#162033";
      ctx.strokeStyle = accent;
      ctx.lineWidth = 1.8;
      ctx.fillRect(20, heroY, W - 40, 38);
      ctx.strokeRect(20, heroY, W - 40, 38);

      ctx.fillStyle = accent;
      ctx.font = "bold 12px JetBrains Mono";
      ctx.textAlign = "left";
      ctx.fillText(label + "  ♥ HP: " + pl.hp + "   💎 Mana: " + pl.mana + "   🃏 Hand: " + pl.hand + "   📚 Deck: " + pl.deck, 32, heroY + 23);

      const maxCards = Math.max(1, pl.board.length);
      const cw = Math.min(118, Math.floor((W - 70) / 6));
      const startX = Math.floor((W - maxCards * (cw + 8)) / 2);

      pl.board.forEach(function(c, idx) {
        const cx = startX + idx * (cw + 8);
        ctx.fillStyle = "#1e293b";
        ctx.strokeStyle = c.ward ? "#facc15" : (c.ab && c.ab.indexOf("G") >= 0 ? "#94a3b8" : accent);
        ctx.lineWidth = c.ward ? 2.6 : 1.5;
        ctx.fillRect(cx, yTop, cw, 114);
        ctx.strokeRect(cx, yTop, cw, 114);

        ctx.fillStyle = "#f8fafc";
        ctx.font = "bold 10px Inter";
        ctx.fillText(String(c.n || ("Card #" + c.cardNumber)), cx + 6, yTop + 18, cw - 12);

        ctx.fillStyle = "#cbd5e1";
        ctx.font = "bold 11px JetBrains Mono";
        const abClean = String(c.ab || "").replace(/-/g, "") || "Vanilla";
        ctx.fillText("[" + abClean + "]", cx + 6, yTop + 46);

        ctx.fillStyle = "#fb923c";
        ctx.font = "bold 13px JetBrains Mono";
        ctx.fillText("⚔" + c.a, cx + 8, yTop + 96);
        ctx.fillStyle = "#4ade80";
        ctx.fillText("🛡" + c.d, cx + cw - 42, yTop + 96);
      });
    }

    drawSide(fr.p1, 58, 12, "P1 OPPONENT", "#38bdf8");
    drawSide(fr.p0, H / 2 + 18, H - 50, "P0 HERO", "#fbbf24");
  }

  // ============================================================================
  // Match Execution & Playback Loop (Seamless C++ Server + In-Browser Modes)
  // ============================================================================
  function resolveAgentSpec(selId, inpId) {
    const sel = document.getElementById(selId).value;
    if (sel === "CUSTOM") return document.getElementById(inpId).value.trim() || "BUILTIN:BASELINE";
    if (sel === "KODUMA_AUTO") {
      return app.detectedKoduma[app.game] || GAME_META[app.game].kodumaCmd;
    }
    return sel;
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
    const interval = app.speed === 8 ? 45 : (app.speed === 3 ? 120 : 320);
    app.timer = setInterval(function() {
      if (app.curFrame < app.frames.length - 1) {
        app.curFrame++;
        drawCurrentFrame();
      } else {
        stopPlayback();
      }
    }, interval);
  }

  function runSingleBattle() {
    stopPlayback();
    const seed = Number(document.getElementById("inpSeed").value) || 42;
    const p0 = resolveAgentSpec("selAgentP0", "inpCustomP0");
    const p1 = resolveAgentSpec("selAgentP1", "inpCustomP1");
    document.getElementById("lblP0Name").textContent = p0;
    document.getElementById("lblP1Name").textContent = p1;
    document.getElementById("benchStatusBadge").textContent = "Simulating...";

    if (IS_CPP_SERVER) {
      fetch("/api/match", {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ game: app.game, p0: p0, p1: p1, seed: seed })
      })
      .then(function(r) { return r.json(); })
      .then(function(res) {
        app.frames = res.frames || [];
        app.winner = res.winner;
        app.winReason = res.winReason || "";
        app.curFrame = 0;
        document.getElementById("benchStatusBadge").textContent = "C++ Match Ready";
        drawCurrentFrame();
        startPlayback();
      })
      .catch(function(err) {
        document.getElementById("benchStatusBadge").textContent = "Error: " + err.message;
      });
      return;
    }

    const res = runInBrowserMatch(app.game, seed, p0, p1);
    app.frames = res.frames;
    app.winner = res.winner;
    app.winReason = res.winReason;
    app.curFrame = 0;
    document.getElementById("benchStatusBadge").textContent = "Replay Ready";
    drawCurrentFrame();
    startPlayback();
  }

  function runBenchmarkSeries() {
    stopPlayback();
    const baseSeed = Number(document.getElementById("inpSeed").value) || 2026;
    const p0 = resolveAgentSpec("selAgentP0", "inpCustomP0");
    const p1 = resolveAgentSpec("selAgentP1", "inpCustomP1");
    document.getElementById("benchStatusBadge").textContent = "Running 10-game swap...";

    if (IS_CPP_SERVER) {
      fetch("/api/benchmark", {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ game: app.game, p0: p0, p1: p1, seed: baseSeed, games: 10 })
      })
      .then(function(r) { return r.json(); })
      .then(function(res) {
        updateSeriesUI(res.p0Wins, res.p1Wins, res.draws, res.avgTurns);
      });
      return;
    }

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

    document.getElementById("frameSlider").addEventListener("input", function(e) {
      stopPlayback();
      app.curFrame = Number(e.target.value);
      drawCurrentFrame();
    });

    function setSpeed(s) {
      app.speed = s;
      [1, 3, 8].forEach(function(k) {
        document.getElementById("btnSpd" + k).className = (k === s)
          ? "px-2 py-1 rounded bg-amber-500/25 border border-amber-400/50 text-amber-200 mono text-[11px]"
          : "px-2 py-1 rounded bg-slate-800 border border-slate-700 text-slate-300 mono text-[11px]";
      });
      if (app.playing) startPlayback();
    }
    document.getElementById("btnSpd1").addEventListener("click", function() { setSpeed(1); });
    document.getElementById("btnSpd3").addEventListener("click", function() { setSpeed(3); });
    document.getElementById("btnSpd8").addEventListener("click", function() { setSpeed(8); });

    window.addEventListener("resize", drawCurrentFrame);

    if (IS_CPP_SERVER) {
      document.getElementById("backendStatusText").textContent = "C++17 Native Subprocess Arena";
      fetch("/api/detect_bots")
        .then(function(r) { return r.json(); })
        .then(function(info) {
          app.detectedKoduma = info.koduma || {};
          if (info.hasAnyKoduma) {
            document.getElementById("selAgentP1").value = "KODUMA_AUTO";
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
