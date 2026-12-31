#pragma once
#include <stdint.h>

// Field names are inferred from use; offsets are exact.
struct GameClock {
    char _00[0x20];
    uint64_t mNow;  // 0x20, microseconds
};

struct SaveData {
    char _000[0x88];
    uint64_t mSecretShells;  // 0x088, one bit per shell
    char _090[0x18];
    uint32_t mItems[2];      // 0x0a8, one bit per item
    char _0b0[0x12];
    uint8_t mGoldenLeaves;   // 0x0c2, one bit per leaf
    char _0c3[0x75];
    uint64_t mLevelStartTime;     // 0x138
    uint64_t mPreviousLevelTime;  // 0x140
};

struct GameState {
    GameClock* mClock;
    SaveData* mSave;
};
extern GameState gGameState;  // 0x1cc1360

struct DungeonState {
    uint8_t mSmallKeys;
};
extern DungeonState** gDungeonStates;     // 0x1cc11b0
extern uint8_t gCurrentDungeon;           // 0x1cc13c8, 0xff outside dungeons

enum ItemId {
    ItemId_SecretShell = 0x16,
    ItemId_GoldenLeaf = 0x17,
    ItemId_Bottle = 0x71,
};
constexpr int cBottleBit = 13;
constexpr uint32_t cAllInstruments = 0x7f80;  // eight bits in mItems[1]

void addItem(int itemId, int count, int index);     // 0x08d08e0
void addBombs(int count);                            // 0x0df85b0
void addArrows(int count);                           // 0x0df8550
void addMagicPowder(int count);
bool hasPrize(int prizeType, int count, int unknown);  // 0x0148b10
