#pragma once
#include <stddef.h>
#include <stdint.h>
#include "util/Singleton.h"

// Placeholder names; offsets are exact. Chamber dungeon ("panel") and amiibo state.
struct PanelDungeonInfo { int mIndex; int _4; };

class PanelDungeonManager : public Singleton<PanelDungeonManager> {
public:
    PanelDungeonManager();   // 0x0cdf1c0
    ~PanelDungeonManager();  // 0x0cdf010

    char _0000[0x15e0];
    uint8_t mIsActive;              // 0x15e0
    char _15e1[0x7f];
    PanelDungeonInfo* mInfosBegin;  // 0x1660
    PanelDungeonInfo* mInfosEnd;    // 0x1668
    char _1670[0x288];
    int mRetireResult;              // 0x18f8
    uint8_t mRetryReason;           // 0x18fc
    char _18fd[0x23];

    static std::unique_ptr<PanelDungeonManager> sInstance;  // 0x1cb9fb8
};
static_assert(sizeof(PanelDungeonManager) == 0x1920, "size");
static_assert(offsetof(PanelDungeonManager, mRetireResult) == 0x18f8, "offset");

int getAmiiboGiftResult();        // 0x0ce8680
bool isSpecialAmiiboGift();       // 0x0ce85c0
bool canAddStone(int index);      // 0x0ce52d0
void endAdventure(PanelDungeonManager*);  // 0x0ce33a0
