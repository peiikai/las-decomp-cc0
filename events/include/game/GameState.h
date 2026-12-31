#pragma once
#include <stddef.h>
#include <stdint.h>
#include <algorithm>
#include "game/Flags.h"

// Field names are inferred from use; offsets are exact.
struct GameClock {
    int mDefeats;   // 0x00, a guess: one more for each enemy
    char _04[0x1c];
    uint64_t mNow;  // 0x20, microseconds
};

// Five numbers of three bits each (name is a guess).
struct ButtonOrder {
    uint8_t get(int index) const { return mBits >> index * 3 & 7; }

    uint16_t mBits;
};

template <int N>
struct ByteFlags {
    bool check(int index) const {
        if (index < 0 || index >= N * 8) throw std::out_of_range(cInvalidIndex);
        return (mBits[index >> 3] & 1 << (index & 7)) != 0;
    }

    uint8_t mBits[N];
};

struct SaveData {
    char mLevelName[0x40];   // 0x000
    char mZoneName[0x40];    // 0x040, length unknown
    char _080[4];
    int16_t mLife;           // 0x084
    char _086[2];
    uint64_t mSecretShells;  // 0x088, one bit per shell
    uint64_t mHeartPieces;   // 0x090, one bit per piece
    uint16_t mHeartContainers;  // 0x098, one bit each
    uint8_t mWarashibeItem;     // 0x09a, trading sequence item held
    uint8_t mTunics;            // 0x09b, one bit each
    uint8_t mUpgrades;          // 0x09c, one bit each: better swords, bigger bags
    char _09d;
    uint8_t mBombs;             // 0x09e
    uint8_t mArrows;            // 0x09f
    uint8_t mMagicPowder;       // 0x0a0
    uint8_t mTunic;             // 0x0a1, the tunic worn, 0 for none
    uint8_t mEquippedItems[2];  // 0x0a2
    uint8_t mDefeatsForPower;   // 0x0a4, which of the two is which is a guess
    uint8_t mDefeatsForAcorn;   // 0x0a5
    ButtonOrder mButtonOrder;  // 0x0a6
    uint32_t mItems[2];      // 0x0a8, one bit per item
    char _0b0[8];
    uint64_t mWarpPoints;    // 0x0b8, one bit for each point found
    uint8_t _0c0;            // 0x0c0, one bit for each of the items 13 to 15
    char _0c1;
    uint8_t mGoldenLeaves;   // 0x0c2, one bit per leaf
    char _0c3[9];
    // For the list of the save slots: what is in mItems, mUpgrades and mTunics once more (guess).
    uint32_t mShownItems;    // 0x0cc
    uint8_t mShownUpgrades;  // 0x0d0
    uint8_t mShownOthers;    // 0x0d1
    char _0d2[0xa];
    float mPosition[3];           // 0x0dc
    char _0e8[0x39];
    uint8_t _121;                 // cleared when the game is completed
    char _122[2];
    uint8_t _124[0x10];           // one bit per thing, used as ByteFlags
    char _134[4];
    uint64_t mLevelStartTime;     // 0x138
    uint64_t mPreviousLevelTime;  // 0x140
    char _148[0x18];
};
static_assert(sizeof(SaveData) == 0x160, "size");

// The player's part of the save data (name is a guess).
struct PlayerData {
    int16_t maxLife() const;  // 0x0df8260
    uint8_t heartContainers() const;
    uint8_t heartPieces() const;
    // What is there counts only as far as the bags are big enough.
    uint8_t bombLimit() const { return mData->mItems[0] & 4 ? (mData->mUpgrades & 0x10 ? 60 : 30) : 0; }
    uint8_t arrowLimit() const { return mData->mItems[0] & 8 ? (mData->mUpgrades & 0x20 ? 60 : 30) : 0; }
    uint8_t magicPowderLimit() const { return mData->mItems[0] & 0x100 ? (mData->mUpgrades & 8 ? 40 : 20) : 0; }
    int bombs() const { return limit(mData->mBombs, bombLimit()); }
    int arrows() const { return limit(mData->mArrows, arrowLimit()); }
    int magicPowder() const { return limit(mData->mMagicPowder, magicPowderLimit()); }
    static uint8_t limit(uint8_t count, uint8_t max) { return count > max ? max : count; }
    SaveData* operator->() const { return mData; }
    operator SaveData*() const { return mData; }

    SaveData* mData;
};

struct DungeonState {
    void addSmallKeys(int count) {
        int keys = mSmallKeys + count;
        keys = keys < 0xff ? keys : 0xff;
        mSmallKeys = keys > 0 ? keys : 0;
    }

    uint8_t mSmallKeys;
    uint8_t mItems;  // map, compass, stone beak and the key of the boss, one bit each
};

// The number on an amiibo's chip.
struct AmiiboId {
    uint8_t mId[10];
    uint8_t mLength;
    char _0b[0x15];
};

// Chamber Dungeon part of the save data.
struct PanelSaveData {
    char _0000[0x5000];
    uint8_t mReceived[0x54];   // 0x5000, by dungeon index (length unknown)
    // One bit per thing each.
    uint8_t _5054[2];
    uint8_t _5056[10];
    uint8_t _5060[2];
    uint8_t _5062[10];
    uint8_t _506c[0x26];
    uint8_t _5092[1];
    uint8_t mAmiiboGiftCount;  // 0x5093
    uint8_t _5094[6];
    uint8_t _509a[6];
    uint8_t _50a0[8];
    uint8_t _50a8[0x18];
    AmiiboId mAmiiboGifts[5];  // 0x50c0, the amiibo that gave something
};

// The flags of the Chamber Dungeon point into its part of the save data.
struct PanelData {
    explicit PanelData(PanelSaveData* save);  // 0x0df8d90

    PanelSaveData* mSave;  // 0x000
    LevelFlags _008;
    LevelFlags _030;       // the panel flags
    LevelFlags _058;
    LevelFlags _080;
    LevelFlags _0a8;
    LevelFlags _0d0;
    LevelFlags _0f8;
    LevelFlags _120;
    LevelFlags _148;
    LevelFlags _170;
};
static_assert(sizeof(PanelData) == 0x198, "size");

// Everything the running game remembers, in one global object: the compiler treats the parts as one variable.
struct GameData {
    EventFlags mEventFlags;    // 0x000
    LevelFlags mLevelFlags;    // 0x068
    DungeonState** mDungeonStates;  // 0x090
    char _098[0x10];
    PanelSaveData* mPanelSave;      // 0x0a8, here starts what the constructor of PanelData fills
    LevelFlags _0b0;
    LevelFlags mPanelFlags;         // 0x0d8
    LevelFlags _100[3];
    LevelFlags _178;
    LevelFlags _1a0[4];
    GameClock* mClock;              // 0x240
    PlayerData mSave;              // 0x248
    char _250[0x58];
    uint8_t mCurrentDungeon;        // 0x2a8, 0xff outside dungeons
};
extern GameData gGameData;  // 0x1cc1120 (where it starts and ends is a guess)
static_assert(offsetof(GameData, mSave) == 0x248 && offsetof(GameData, mCurrentDungeon) == 0x2a8, "offset");

enum ItemId {
    ItemId_SecretShell = 0x16,
    ItemId_GoldenLeaf = 0x17,
    ItemId_Bottle = 0x71,
};
constexpr int cBottleBit = 13;
constexpr uint32_t cAllInstruments = 0x7f80;  // eight bits in mItems[1]

// How many bits are set.
inline int bitCount(uint64_t bits) {
    bits = (bits & 0x5555555555555555) + (bits >> 1 & 0x5555555555555555);
    bits = (bits & 0x3333333333333333) + (bits >> 2 & 0x3333333333333333);
    bits = (bits & 0x0707070707070707) + (bits >> 4 & 0x0707070707070707);
    bits = (bits & 0x000f000f000f000f) + (bits >> 8 & 0x000f000f000f000f);
    bits = (bits & 0x0000001f0000001f) + (bits >> 16 & 0x0000001f0000001f);
    return (bits & 0x3f) + (bits >> 32 & 0x3f);
}
inline int bitCount(uint16_t bits) {
    bits = (bits & 0x5555) + (bits >> 1 & 0x5555);
    bits = (bits & 0x3333) + (bits >> 2 & 0x3333);
    bits = (bits & 0x0707) + (bits >> 4 & 0x0707);
    return (bits + (bits >> 8)) & 0x1f;
}
inline int bitCount(uint8_t bits) {
    bits = (bits & 0x55) + (bits >> 1 & 0x55);
    bits = (bits & 0x33) + (bits >> 2 & 0x33);
    return (bits & 0x07) + (bits >> 4);
}

void addItem(uint8_t itemId, int count, int index);  // 0x08d08e0
bool isSavedAtOnce(uint8_t itemId);                  // 0x08d5ad0, whether getting the item saves the game (guess)
void equipNewItem(uint8_t itemId);                   // 0x08d2760, puts the item on a free button
void addBombs(int count);                            // 0x0df85b0
void addArrows(int count);                           // 0x0df8550
void addMagicPowder(int count);                      // 0x0df8610
void setItem(uint8_t item, bool owned);              // 0x0df83c0, the items on the buttons
void setTunic(uint8_t tunic, bool owned);             // 0x0df84a0
bool isAmiiboUsed(const AmiiboId& id);                // 0x0df8f10
bool addAmiibo(const AmiiboId& id);                  // 0x0df8e90, false if it gave something before
bool check124(uint8_t index) noexcept;                // 0x0df8740
bool hasPrize(int prizeType, int count, int unknown);  // 0x0148b10
