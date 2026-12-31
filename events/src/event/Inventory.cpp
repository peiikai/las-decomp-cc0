// "Inventory" event system: giving, taking and checking items.
#include "event/EventArgs.h"
#include "event/Handlers.h"
#include "game/GameState.h"
#include "game/Hud.h"
#include "game/ItemData.h"
#include "game/World.h"

namespace event {

// The item types of the event editor are not the item ids of the game.
// The game kept the part of setTunic for a new tunic although no call of it is left: something like this called it (guess).
void giveTunic(uint8_t tunic) { setTunic(tunic, true); }

// 0x07e16a0 _ZN5event12itemTypeToIdEh
uint8_t itemTypeToId(uint8_t itemType) {
    switch (itemType) {
    case 0x0: case 0x1: case 0x2: case 0x3: case 0x4: case 0x5: return itemType;
    case 0x6: return 0x3c;
    case 0x7: return 0x6;
    case 0x8: return 0x7;
    case 0x9: return 0x8;
    case 0xa: return 0x9;
    case 0xb: return 0xa;
    case 0xc: return 0xb;
    case 0xd: return 0xc;
    case 0xe: return 0xd;
    case 0xf: return 0xe;
    case 0x10: return 0xf;
    case 0x11: return 0x10;
    case 0x12: return 0x11;
    case 0x13: return 0x12;
    case 0x14: return 0x13;
    case 0x15: return 0x14;
    case 0x16: return 0x15;
    case 0x17: return 0x16;
    case 0x18: return 0x17;
    case 0x19: return 0x18;
    case 0x1a: return 0x19;
    case 0x1b: return 0x1a;
    case 0x1c: return 0x1b;
    case 0x1d: return 0x1c;
    case 0x1e: return 0x1d;
    case 0x1f: return 0x1e;
    case 0x20: return 0x1f;
    case 0x21: return 0x20;
    case 0x22: return 0x21;
    case 0x23: return 0x22;
    case 0x24: return 0x23;
    case 0x25: return 0x24;
    case 0x26: return 0x25;
    case 0x27: return 0x26;
    case 0x28: return 0x27;
    case 0x29: return 0x28;
    case 0x2b: return 0x2a;
    case 0x2c: return 0x2b;
    case 0x2d: return 0x32;
    case 0x2e: return 0x33;
    case 0x2f: return 0x34;
    case 0x30: return 0x35;
    case 0x31: return 0x36;
    case 0x32: return 0x37;
    case 0x33: return 0x38;
    case 0x34: return 0x39;
    case 0x35: return 0x78;
    case 0x36: return 0x79;
    case 0x37: return 0x7a;
    case 0x38: return 0x7b;
    case 0x39: return 0x7c;
    case 0x3a: return 0x7d;
    case 0x3b: return 0x30;
    case 0x3c: return 0x31;
    case 0x3d: return 0x2d;
    case 0x3e: return 0x2c;
    case 0x3f: return 0x2f;
    case 0x40: return 0x71;
    case 0x41: return 0x6e;
    case 0x42: return 0x74;
    default: return 0x7f;
    }
}

// 0x07e18b0 _ZN5event8giveItemEhiib
void giveItem(uint8_t itemId, int count, int index, bool autoEquip) {
    if (isSavedAtOnce(itemId)) {
        std::shared_ptr<PostEffects> level = World::instance().mScene->findPostEffects();
        if (level) level->mAutoSave.request(3, false);
    }
    addItem(itemId, count, index);
    if (autoEquip) equipNewItem(itemId);
}

// 0x07e1a30 _ZN5event12AddItemByKeyERKNS_9ActionArgE
ActionResult AddItemByKey(const ActionArg& arg) {
    ore::StringView key = arg.params().getString("itemKey");
    int count = arg.params().getInt("count");
    int index = arg.params().getInt("index");
    bool autoEquip = arg.params().getBool("autoEquip");
    std::shared_ptr<const ItemRow> row = ItemData::instance().mItems->find(key);
    if (!row) return {};
    giveItem(row->mItemId, count, index, autoEquip);
    return {};
}

enum class ItemType : uint8_t {};

// 0x07e1d40 _ZN5event10RemoveItemERKNS_9ActionArgE
ActionResult RemoveItem(const ActionArg& arg) {
    ItemType itemType = ItemType(arg.params().getInt("itemType"));
    LockedScreen<HudScreen> hud = ScreenManager::instance().find<HudScreen>(0);
    uint8_t dungeon = gGameData.mCurrentDungeon;
    switch (itemType) {
    case ItemType(0x0):
        setItem(0, false);
        break;
    case ItemType(0x1):
        gGameData.mSave->mUpgrades &= ~0x1;
        break;
    case ItemType(0x2):
        setItem(1, false);
        break;
    case ItemType(0x3):
        gGameData.mSave->mUpgrades &= ~0x2;
        break;
    case ItemType(0x4):
        setItem(2, false);
        break;
    case ItemType(0x5):
        setItem(3, false);
        break;
    case ItemType(0x7):
        setItem(4, false);
        break;
    case ItemType(0x8):
        setItem(5, false);
        break;
    case ItemType(0x9):
        setItem(6, false);
        break;
    case ItemType(0xa):
        setItem(7, false);
        break;
    case ItemType(0xb):
        gGameData.mSave->mItems[1] &= ~0x8000;
        break;
    case ItemType(0xc):
        setItem(8, false);
        break;
    case ItemType(0xd):
        setItem(9, false);
        break;
    case ItemType(0xe):
        setItem(10, false);
        break;
    case ItemType(0xf):
        gGameData.mSave->mUpgrades &= ~0x4;
        break;
    case ItemType(0x10):
        setItem(11, false);
        break;
    case ItemType(0x11):
        setItem(12, false);
        break;
    case ItemType(0x13):
        gGameData.mSave->mUpgrades &= ~0x40;
        break;
    case ItemType(0x14):
        gGameData.mSave->mUpgrades &= ~0x80;
        break;
    case ItemType(0x15):
        gGameData.mSave->mItems[1] &= ~0x1;
        break;
    case ItemType(0x16):
        gGameData.mSave->mItems[1] &= ~0x2;
        hud.get()->setMapEnabled(false);
        break;
    case ItemType(0x19):
        gGameData.mSave->mItems[1] &= ~0x4;
        break;
    case ItemType(0x1a):
        gGameData.mSave->mItems[1] &= ~0x8;
        break;
    case ItemType(0x1b):
        gGameData.mSave->mItems[1] &= ~0x10;
        break;
    case ItemType(0x1c):
        gGameData.mSave->mItems[1] &= ~0x20;
        break;
    case ItemType(0x1d):
        gGameData.mSave->mItems[1] &= ~0x40;
        break;
    case ItemType(0x2d):
        gGameData.mSave->mItems[1] &= ~0x80;
        break;
    case ItemType(0x2e):
        gGameData.mSave->mItems[1] &= ~0x100;
        break;
    case ItemType(0x2f):
        gGameData.mSave->mItems[1] &= ~0x200;
        break;
    case ItemType(0x30):
        gGameData.mSave->mItems[1] &= ~0x400;
        break;
    case ItemType(0x31):
        gGameData.mSave->mItems[1] &= ~0x800;
        break;
    case ItemType(0x32):
        gGameData.mSave->mItems[1] &= ~0x1000;
        break;
    case ItemType(0x33):
        gGameData.mSave->mItems[1] &= ~0x2000;
        break;
    case ItemType(0x34):
        gGameData.mSave->mItems[1] &= ~0x4000;
        break;
    case ItemType(0x35):
        setTunic(1, false);
        break;
    case ItemType(0x36):
        setTunic(2, false);
        break;
    case ItemType(0x37):
        setTunic(3, false);
        break;
    case ItemType(0x38):
        gGameData.mSave->mUpgrades &= ~0x8;
        addMagicPowder(0);
        break;
    case ItemType(0x39):
        gGameData.mSave->mUpgrades &= ~0x10;
        addBombs(0);
        break;
    case ItemType(0x3a):
        gGameData.mSave->mUpgrades &= ~0x20;
        addArrows(0);
        break;
    case ItemType(0x3c):
        if (dungeon != 0xff) gGameData.mDungeonStates[dungeon]->mItems &= ~0x8;
        break;
    case ItemType(0x3d):
        if (dungeon != 0xff) gGameData.mDungeonStates[dungeon]->mItems &= ~0x2;
        break;
    case ItemType(0x3e):
        if (dungeon != 0xff) gGameData.mDungeonStates[dungeon]->mItems &= ~0x1;
        break;
    case ItemType(0x3f):
        if (dungeon != 0xff) gGameData.mDungeonStates[dungeon]->mItems &= ~0x4;
        break;
    case ItemType(0x40):
    case ItemType(0x41):
        return nullptr;
    }
    return nullptr;
}

// 0x07e2b10 _ZN5event7HasItemERKNS_8QueryArgE
int HasItem(const QueryArg& arg) {
    uint8_t itemType = arg.params().getInt("itemType");
    int count = arg.params().getInt("count");
    if (count < 1) return true;
    uint8_t dungeon = gGameData.mCurrentDungeon;
    switch (itemType) {
    case 0x0: return (gGameData.mSave->mItems[0] & 0x1) != 0;
    case 0x1: return (gGameData.mSave->mItems[0] & 0x1) != 0 && (gGameData.mSave->mUpgrades & 0x1) != 0;
    case 0x2: return (gGameData.mSave->mItems[0] & 0x2) != 0;
    case 0x3: return (gGameData.mSave->mItems[0] & 0x2) != 0 && (gGameData.mSave->mUpgrades & 0x2) != 0;
    case 0x4: return count <= gGameData.mSave.bombs();
    case 0x5: return (gGameData.mSave->mItems[0] & 0x8) != 0;
    case 0x6: return count <= gGameData.mSave.arrows();
    case 0x7: return (gGameData.mSave->mItems[0] & 0x10) != 0;
    case 0x8: return (gGameData.mSave->mItems[0] & 0x20) != 0;
    case 0x9: return (gGameData.mSave->mItems[0] & 0x40) != 0;
    case 0xa: return (gGameData.mSave->mItems[0] & 0x80) != 0;
    case 0xb: return (gGameData.mSave->mItems[1] & 0x8000) != 0;
    case 0xc: return count <= gGameData.mSave.magicPowder();
    case 0xd: return (gGameData.mSave->mItems[0] & 0x200) != 0;
    case 0xe: return (gGameData.mSave->mItems[0] & 0x400) != 0;
    case 0xf: return (gGameData.mSave->mItems[0] & 0x400) != 0 && (gGameData.mSave->mUpgrades & 0x4) != 0;
    case 0x10: return (gGameData.mSave->mItems[0] & 0x800) != 0;
    case 0x11: return (gGameData.mSave->mItems[0] & 0x1000) != 0;
    case 0x12: return true;
    case 0x13: return (gGameData.mSave->mUpgrades & 0x40) != 0;
    case 0x14: return (gGameData.mSave->mUpgrades & 0x80) != 0;
    case 0x15: return (gGameData.mSave->mItems[1] & 0x1) != 0;
    case 0x16: return (gGameData.mSave->mItems[1] & 0x2) != 0;
    case 0x17: return count <= bitCount(gGameData.mSave->mSecretShells);
    case 0x18: return count <= bitCount(gGameData.mSave->mGoldenLeaves);
    case 0x19: return (gGameData.mSave->mItems[1] & 0x4) != 0;
    case 0x1a: return (gGameData.mSave->mItems[1] & 0x8) != 0;
    case 0x1b: return (gGameData.mSave->mItems[1] & 0x10) != 0;
    case 0x1c: return (gGameData.mSave->mItems[1] & 0x20) != 0;
    case 0x1d: return (gGameData.mSave->mItems[1] & 0x40) != 0;
    case 0x1e: return gGameData.mSave->mWarashibeItem == 1;
    case 0x1f: return gGameData.mSave->mWarashibeItem == 2;
    case 0x20: return gGameData.mSave->mWarashibeItem == 3;
    case 0x21: return gGameData.mSave->mWarashibeItem == 4;
    case 0x22: return gGameData.mSave->mWarashibeItem == 5;
    case 0x23: return gGameData.mSave->mWarashibeItem == 6;
    case 0x24: return gGameData.mSave->mWarashibeItem == 7;
    case 0x25: return gGameData.mSave->mWarashibeItem == 8;
    case 0x26: return gGameData.mSave->mWarashibeItem == 9;
    case 0x27: return gGameData.mSave->mWarashibeItem == 10;
    case 0x28: return gGameData.mSave->mWarashibeItem == 11;
    case 0x29: return gGameData.mSave->mWarashibeItem == 12;
    case 0x2b: return gGameData.mSave->mWarashibeItem == 13;
    case 0x2c: return gGameData.mSave->mWarashibeItem == 14;
    case 0x2d: return (gGameData.mSave->mItems[1] & 0x80) != 0;
    case 0x2e: return (gGameData.mSave->mItems[1] & 0x100) != 0;
    case 0x2f: return (gGameData.mSave->mItems[1] & 0x200) != 0;
    case 0x30: return (gGameData.mSave->mItems[1] & 0x400) != 0;
    case 0x31: return (gGameData.mSave->mItems[1] & 0x800) != 0;
    case 0x32: return (gGameData.mSave->mItems[1] & 0x1000) != 0;
    case 0x33: return (gGameData.mSave->mItems[1] & 0x2000) != 0;
    case 0x34: return (gGameData.mSave->mItems[1] & 0x4000) != 0;
    case 0x35: return (gGameData.mSave->mTunics & 0x1) != 0;
    case 0x36: return (gGameData.mSave->mTunics & 0x2) != 0;
    case 0x37: return (gGameData.mSave->mTunics & 0x4) != 0;
    case 0x38: return (gGameData.mSave->mUpgrades & 0x8) != 0;
    case 0x39: return (gGameData.mSave->mUpgrades & 0x10) != 0;
    case 0x3a: return (gGameData.mSave->mUpgrades & 0x20) != 0;
    case 0x3b: return dungeon != 0xff && count <= gGameData.mDungeonStates[dungeon]->mSmallKeys;
    case 0x3c: return dungeon != 0xff && (gGameData.mDungeonStates[dungeon]->mItems & 0x8) != 0;
    case 0x3d: return dungeon != 0xff && (gGameData.mDungeonStates[dungeon]->mItems & 0x2) != 0;
    case 0x3e: return dungeon != 0xff && (gGameData.mDungeonStates[dungeon]->mItems & 0x1) != 0;
    case 0x3f: return dungeon != 0xff && (gGameData.mDungeonStates[dungeon]->mItems & 0x4) != 0;
    case 0x40: {
        uint32_t items = gGameData.mSave->mItems[0];
        return count <= int((items >> 13 & 1) + (items >> 14 & 1) + (items >> 15 & 1));
    }
    case 0x41: return count <= bitCount(gGameData.mSave->_0c0);
    }
    return false;
}

// 0x07e15a0 _ZN5event7AddItemERKNS_9ActionArgE
ActionResult AddItem(const ActionArg& arg) {
    uint8_t itemType = arg.params().getInt("itemType");
    int count = arg.params().getInt("count");
    bool autoEquip = arg.params().getBool("autoEquip");
    if (count <= 0) return {};
    switch (itemType) {
    // These have handlers of their own.
    case 0x17: case 0x18:
        return {};
    case 0x1e: case 0x1f: case 0x20: case 0x21: case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27:
    case 0x28: case 0x29:
        return {};
    case 0x2b: case 0x2c:
        return {};
    case 0x40: case 0x41:
        return {};
    }
    giveItem(itemTypeToId(itemType), count, -1, autoEquip);
    return {};
}

// Same code as std::bitset: the bit number is reduced modulo 64.
static inline bool testBit(uint64_t bits, int index) { return (bits & 1ul << (index % 64u)) != 0; }

// 0x07e26d0 _ZN5event13DecrementBombERKNS_9ActionArgE
ActionResult DecrementBomb(const ActionArg& arg) {
    int count = arg.params().getInt("count");
    if (count <= 0) return {};
    addBombs(-count);
    return {};
}

// 0x07e2730 _ZN5event14DecrementArrowERKNS_9ActionArgE
ActionResult DecrementArrow(const ActionArg& arg) {
    int count = arg.params().getInt("count");
    if (count <= 0) return {};
    addArrows(-count);
    return {};
}

// 0x07e2790 _ZN5event15DecrementPowderERKNS_9ActionArgE
ActionResult DecrementPowder(const ActionArg& arg) {
    int count = arg.params().getInt("count");
    if (count <= 0) return {};
    addMagicPowder(-count);
    return {};
}

// 0x07e27f0 _ZN5event17DecrementSmallKeyERKNS_9ActionArgE
ActionResult DecrementSmallKey(const ActionArg& arg) {
    int count = arg.params().getInt("count");
    if (count <= 0) return {};
    if (gGameData.mCurrentDungeon == 0xff) return {};
    gGameData.mDungeonStates[gGameData.mCurrentDungeon]->addSmallKeys(-count);
    return {};
}

// 0x07e2890 _ZN5event14AddSecretShellERKNS_9ActionArgE
ActionResult AddSecretShell(const ActionArg& arg) {
    int index = arg.params().getInt("index");
    if (!testBit(gGameData.mSave->mSecretShells, index)) addItem(ItemId_SecretShell, 1, uint8_t(index));
    return {};
}

// 0x07e2910 _ZN5event13AddGoldenLeafERKNS_9ActionArgE
ActionResult AddGoldenLeaf(const ActionArg& arg) {
    int index = arg.params().getInt("index");
    if (!testBit(gGameData.mSave->mGoldenLeaves, index)) addItem(ItemId_GoldenLeaf, 1, uint8_t(index));
    return {};
}

// 0x07e2990 _ZN5event9AddBottleERKNS_9ActionArgE
ActionResult AddBottle(const ActionArg& arg) {
    int index = arg.params().getInt("index");
    if (!(gGameData.mSave->mItems[0] & 1ul << (index + cBottleBit))) addItem(ItemId_Bottle, 1, uint8_t(index));
    return {};
}

// 0x07e2a10 _ZN5event16SetWarashibeItemERKNS_9ActionArgE
ActionResult SetWarashibeItem(const ActionArg& arg) {
    uint8_t itemType = arg.params().getInt("itemType");
    int itemId;
    switch (itemType) {
    case 0: gGameData.mSave->mWarashibeItem = 0; return {};
    case 1: itemId = 0x1d; break;
    case 2: itemId = 0x1e; break;
    case 3: itemId = 0x1f; break;
    case 4: itemId = 0x20; break;
    case 5: itemId = 0x21; break;
    case 6: itemId = 0x22; break;
    case 7: itemId = 0x23; break;
    case 8: itemId = 0x24; break;
    case 9: itemId = 0x25; break;
    case 10: itemId = 0x26; break;
    case 11: itemId = 0x27; break;
    case 12: itemId = 0x28; break;
    case 14: itemId = 0x2a; break;
    case 15: itemId = 0x2b; break;
    default: return {};
    }
    addItem(itemId, 1, -1);
    return {};
}

// 0x07e3310 _ZN5event9EquipItemERKNS_8QueryArgE
int EquipItem(const QueryArg& arg) {
    int itemType = arg.params().getInt("itemType");
    if (itemType == 8) return false;
    uint8_t slotItem = itemType > 7 ? itemType - 1 : itemType;
    if (slotItem == 0xff) return false;
    return gGameData.mSave->mEquippedItems[0] == slotItem || gGameData.mSave->mEquippedItems[1] == slotItem;
}

// 0x07e3240 _ZN5event17HasAllInstrumentsERKNS_8QueryArgE
int HasAllInstruments(const QueryArg&) {
    return (gGameData.mSave->mItems[1] & cAllInstruments) == cAllInstruments;
}

// 0x07e33b0 _ZN5event9HasBottleERKNS_8QueryArgE
int HasBottle(const QueryArg& arg) {
    int index = arg.params().getInt("index");
    return (gGameData.mSave->mItems[0] & 1ul << (index + cBottleBit)) != 0;
}

// 0x07e3260 _ZN5event8HasPrizeERKNS_8QueryArgE
int HasPrize(const QueryArg& arg) {
    int prizeType = arg.params().getInt("prizeType");
    int count = arg.params().getInt("count");
    if (count < 1) return true;
    return hasPrize(uint8_t(prizeType) < 0x15 ? prizeType : -1, count, -1);
}

int prizeTypeFromKey(const ore::StringView& key);    // 0x0148820
void addPrize(int prizeType, int count, int index);  // 0x01489c0

// 0x07e1c70 _ZN5event13AddPrizeByKeyERKNS_9ActionArgE
ActionResult AddPrizeByKey(const ActionArg& arg) {
    ore::StringView prizeKey = arg.params().getString("prizeKey");
    int count = arg.params().getInt("count");
    int index = arg.params().getInt("index");
    addPrize(prizeTypeFromKey(prizeKey), count, index);
    return {};
}

}  // namespace event
