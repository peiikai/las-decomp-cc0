#include "game/GameState.h"
#include "game/ItemData.h"
#include "game/PanelDungeon.h"
#include "util/Messages.h"
#include <string.h>

// What the player owns, kept in the save data.

static bool isOwned(uint8_t item) { return (gGameData.mSave->mItems[0] & 1ul << item) != 0; }

// 0x0df83c0 _Z7setItemhb
void setItem(uint8_t item, bool owned) {
    if (isOwned(item) == owned) return;
    if (owned) {
        gGameData.mSave->mItems[0] |= 1ul << item;
        return;
    }
    gGameData.mSave->mItems[0] &= ~(1ul << item);
    if (gGameData.mSave->mEquippedItems[0] == item) gGameData.mSave->mEquippedItems[0] = 0xff;
    if (gGameData.mSave->mEquippedItems[1] == item) gGameData.mSave->mEquippedItems[1] = 0xff;
    switch (item) {
    case 2:
        gGameData.mSave->mBombs = 0;
        break;
    case 3:
        gGameData.mSave->mArrows = 0;
        break;
    case 8:
        gGameData.mSave->mMagicPowder = 0;
        break;
    default:
        if (item >= 13 && item <= 15) gGameData.mSave->_0c0 &= ~(1 << uint8_t(item - 13));
        break;
    }
}

static bool hasTunic(uint8_t tunic) { return gGameData.mSave->mTunics & 1ul << (tunic - 1ul); }

static void wearTunic(uint8_t tunic) {
    if (hasTunic(tunic)) gGameData.mSave->mTunic = tunic;
}

// 0x0df84a0 _Z8setTunichb
void setTunic(uint8_t tunic, bool owned) {
    if (owned) {
        gGameData.mSave->mTunics |= 1ul << (tunic - 1ul);
        if (gGameData.mSave->mTunic == 0) wearTunic(tunic);
    } else {
        gGameData.mSave->mTunics &= ~(1ul << (tunic - 1ul));
        if (gGameData.mSave->mTunic == tunic) {
            gGameData.mSave->mTunic = 0;
            for (int bit = 0; bit < 3; ++bit) {
                if (gGameData.mSave->mTunics & 1ul << bit) {
                    wearTunic(bit + 1);
                    break;
                }
            }
        }
    }
}

// 0x0df8550 _Z9addArrowsi
void addArrows(int count) {
    PlayerData& save = gGameData.mSave;
    count = save.arrows() + count;
    int limit = save.arrowLimit();
    save->mArrows = count < 0 ? 0 : std::min(count, limit);
}

// 0x0df85b0 _Z8addBombsi
void addBombs(int count) {
    PlayerData& save = gGameData.mSave;
    count = save.bombs() + count;
    int limit = save.bombLimit();
    save->mBombs = count < 0 ? 0 : std::min(count, limit);
}

// 0x0df8610 _Z14addMagicPowderi
void addMagicPowder(int count) {
    PlayerData& save = gGameData.mSave;
    count = save.magicPowder() + count;
    int limit = save.magicPowderLimit();
    save->mMagicPowder = count < 0 ? 0 : std::min(count, limit);
}

inline uint8_t PlayerData::heartContainers() const { return bitCount(mData->mHeartContainers); }
inline uint8_t PlayerData::heartPieces() const { return bitCount(mData->mHeartPieces); }

// 0x0df8260 _ZNK10PlayerData7maxLifeEv
int16_t PlayerData::maxLife() const {
    PanelDungeonManager& panel = PanelDungeonManager::instance();
    if (panel.mIsActive == 2 && panel.mMaxLife != 0) return panel.mMaxLife;
    return (heartContainers() + heartPieces() / 4) * 4 + 12;
}

// 0x0df8740 _Z8check124h
bool check124(uint8_t index) noexcept {
    return reinterpret_cast<const ByteFlags<0x10>&>(gGameData.mSave->_124).check(index);
}

// 0x0df87e0 _Z11findInOrderh
int findInOrder(uint8_t number) {
    const ButtonOrder& order = gGameData.mSave->mButtonOrder;
    for (int i = 0; i < 5; ++i)
        if (order.get(i) == number) return i;
    return -1;
}

// 0x0df8850 _Z12loadSaveDataRK8SaveData
void loadSaveData(const SaveData& data) {
    struct Name { char mText[0x40]; };
    float x = gGameData.mSave->mPosition[0];
    float y = gGameData.mSave->mPosition[1];
    float z = gGameData.mSave->mPosition[2];
    uint8_t direction = gGameData.mSave->_121;
    Name level = (const Name&)gGameData.mSave->mLevelName;
    Name zone = (const Name&)gGameData.mSave->mZoneName;
    *gGameData.mSave.mData = data;
    (Name&)gGameData.mSave->mLevelName = level;
    (Name&)gGameData.mSave->mZoneName = zone;
    gGameData.mSave->mPosition[0] = x;
    gGameData.mSave->mPosition[1] = y;
    gGameData.mSave->mPosition[2] = z;
    gGameData.mSave->_121 = direction & 7;
}

struct WarpPointEntry {
    char _00[0x10];
    int mId;  // 0x10
};
struct WarpPointFound {
    std::shared_ptr<const void> mFile;  // 0x00
    const WarpPointEntry* mRow;         // 0x10
};
struct WarpPointSheet {
    WarpPointFound find(const void* name) const;  // 0x08258b0
};
// The same object as WarpPointData in WarpUi.cpp.
struct WarpPoints {
    static WarpPoints& instance() {
        if (!sInstance) sInstance = new WarpPoints();
        return *sInstance;
    }

    const WarpPointSheet* mSheet;
    void* _08[66];

    static WarpPoints* sInstance;  // 0x1cb24f8
};

// 0x0df8670 _Z13findWarpPointPKv
void findWarpPoint(const void* name) {
    WarpPointFound point = WarpPoints::instance().mSheet->find(name);
    if (point.mRow) gGameData.mSave->mWarpPoints |= 1ul << point.mRow->mId;
}

// 0x0df8950 _Z14copyShownItemsR10PlayerDataRKS_
void copyShownItems(PlayerData& to, const PlayerData& from) {
    to->mShownItems = 0;
    to->mShownUpgrades = 0;
    to->mShownOthers = 0;
    if (from->mItems[0] & 0x1) to->mShownItems |= 0x1;
    if (from->mItems[0] & 0x2) to->mShownItems |= 0x2;
    if (from->mItems[0] & 0x4) to->mShownItems |= 0x4;
    if (from->mItems[0] & 0x8) to->mShownItems |= 0x8;
    if (from->mItems[0] & 0x10) to->mShownItems |= 0x10;
    if (from->mItems[0] & 0x20) to->mShownItems |= 0x20;
    if (from->mItems[0] & 0x40) to->mShownItems |= 0x40;
    if (from->mItems[0] & 0x80) to->mShownItems |= 0x80;
    if (from->mItems[0] & 0x100) to->mShownItems |= 0x100;
    if (from->mItems[0] & 0x200) to->mShownItems |= 0x200;
    if (from->mItems[0] & 0x400) to->mShownItems |= 0x400;
    if (from->mItems[0] & 0x800) to->mShownItems |= 0x800;
    if (from->mItems[0] & 0x1000) to->mShownItems |= 0x1000;
    if (from->mItems[0] & 0x2000) to->mShownItems |= 0x2000;
    if (from->mItems[0] & 0x4000) to->mShownItems |= 0x4000;
    if (from->mItems[0] & 0x8000) to->mShownItems |= 0x8000;
    for (int i = 0; i < 8; ++i)
        if (from->mUpgrades & 1 << i) to->mShownUpgrades |= 1 << i;
    if (from->mTunics & 0x1) to->mShownOthers |= 0x20;
    if (from->mTunics & 0x2) to->mShownOthers |= 0x40;
    if (from->mTunics & 0x4) to->mShownOthers |= 0x80;
    if (from->mItems[1] & 0x1) to->mShownOthers |= 0x10;
    if (from->mItems[1] & 0x2) to->mShownOthers |= 0x8;
    if (from->mItems[0] & 0x2000 && from->_0c0 & 0x1) to->mShownOthers |= 0x1;
    if (from->mItems[0] & 0x4000 && from->_0c0 & 0x2) to->mShownOthers |= 0x2;
    if (from->mItems[0] & 0x8000 && from->_0c0 & 0x4) to->mShownOthers |= 0x4;
}

// 0x0df8d90 _ZN9PanelDataC1EP13PanelSaveData
PanelData::PanelData(PanelSaveData* save)
    : mSave(save), _008(save->_5054, 13), _030((uint8_t(&)[7])save->_5056, 51), _058(save->_5060, 13),
      _080((uint8_t(&)[7])save->_5062, 51), _0a8(save->_506c, 304), _0d0(save->_5092, 8), _0f8(save->_5094, 48),
      _120(save->_509a, 48), _148((uint8_t(&)[6])save->_50a8, 48), _170((uint8_t(&)[7])save->_50a0, 49) {}

// 0x0df8e90 _Z9addAmiiboRK8AmiiboId
bool addAmiibo(const AmiiboId& id) {
    size_t count = gGameData.mPanelSave->mAmiiboGiftCount;
    if (count >= 5) return false;
    if (isAmiiboUsed(id)) return false;
    gGameData.mPanelSave->mAmiiboGifts[count] = id;
    ++gGameData.mPanelSave->mAmiiboGiftCount;
    return true;
}

static bool operator==(const AmiiboId& a, const AmiiboId& b) {
    return b.mLength == a.mLength && memcmp(a.mId, b.mId, b.mLength) == 0;
}

// 0x0df8f10 _Z12isAmiiboUsedRK8AmiiboId
bool isAmiiboUsed(const AmiiboId& id) {
    const PanelSaveData* save = gGameData.mPanelSave;
    for (size_t i = 0; i < save->mAmiiboGiftCount; ++i)
        if (save->mAmiiboGifts[i] == id) return true;
    return false;
}

// 0x0df8fa0 _Z16amiiboGiftNumberv
int amiiboGiftNumber() {
    return gGameData.mPanelSave->mAmiiboGiftCount + gGameData._178.check(5);
}
