#pragma once
#include <stddef.h>
#include <stdint.h>
#include <vector>
#include "util/Singleton.h"

// Placeholder names; offsets are exact. Chamber dungeon ("panel") and amiibo state.
struct PanelDungeonInfo { unsigned mIndex; int _4; };

class PanelDungeonMap {
public:
    const char* startLocator() const;  // 0x0cdbd80

    char _0000[0x15d8];
};

class PanelDungeonManager : public Singleton<PanelDungeonManager> {
public:
    PanelDungeonManager();   // 0x0cdf1c0
    ~PanelDungeonManager();  // 0x0cdf010

    char _0000[8];
    PanelDungeonMap mMap;           // 0x0008, type is a guess
    uint8_t mIsActive;              // 0x15e0
    char _15e1;
    uint8_t _15e2;
    uint8_t _15e3;
    char _15e4[0x7c];
    std::vector<PanelDungeonInfo> mInfos;  // 0x1660
    char _1678[0x22c];
    uint16_t mMaxLife;              // 0x18a4, 0 if the dungeon does not limit it (guess)
    char _18a6[2];
    bool _18a8;
    char _18a9[3];
    uint8_t mMusic;                 // 0x18ac
    char _18ad[0x4b];
    int mRetireResult;              // 0x18f8
    uint8_t mRetryReason;           // 0x18fc
    char _18fd[0x23];

    static std::unique_ptr<PanelDungeonManager> sInstance;  // 0x1cb9fb8
};
static_assert(sizeof(PanelDungeonManager) == 0x1920, "size");
static_assert(offsetof(PanelDungeonManager, mRetireResult) == 0x18f8, "offset");

void playPanelDungeonMusic(uint8_t kind);  // 0x0ce9020
bool hasNewPanelReward();         // 0x0ce5ed0
int getAmiiboGiftResult();        // 0x0ce8680
bool isSpecialAmiiboGift();       // 0x0ce85c0
bool canAddStone(int index);      // 0x0ce52d0
void restartPanelDungeon(PanelDungeonManager*);  // 0x0ce34b0
void endAdventure(PanelDungeonManager*);  // 0x0ce33a0
