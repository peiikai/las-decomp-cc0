// "Inventory" event system: giving, taking and checking items.
#include "event/EventArgs.h"
#include "game/GameState.h"

namespace event {

// Same code as std::bitset: the bit number is reduced modulo 64.
static inline bool testBit(uint64_t bits, int index) { return (bits & 1ul << (index % 64u)) != 0; }

// The handlers below keep the block order of the original (the taken branch after the exit), hence the gotos.
// 0x07e26d0 _ZN5event13DecrementBombEPNSt3__110shared_ptrINS_10ActionTaskEEERKNS_9ActionArgE
void DecrementBomb(ActionResult* out, const ActionArg& arg) {
    int count = arg.params().getInt("count");
    if (count > 0) goto take;
done:
    finishImmediately(out);
    return;
take:
    addBombs(-count);
    goto done;
}

// 0x07e2730 _ZN5event14DecrementArrowEPNSt3__110shared_ptrINS_10ActionTaskEEERKNS_9ActionArgE
void DecrementArrow(ActionResult* out, const ActionArg& arg) {
    int count = arg.params().getInt("count");
    if (count > 0) goto take;
done:
    finishImmediately(out);
    return;
take:
    addArrows(-count);
    goto done;
}

// 0x07e2790 _ZN5event15DecrementPowderEPNSt3__110shared_ptrINS_10ActionTaskEEERKNS_9ActionArgE
void DecrementPowder(ActionResult* out, const ActionArg& arg) {
    int count = arg.params().getInt("count");
    if (count > 0) goto take;
done:
    finishImmediately(out);
    return;
take:
    addMagicPowder(-count);
    goto done;
}

// 0x07e27f0 _ZN5event17DecrementSmallKeyEPNSt3__110shared_ptrINS_10ActionTaskEEERKNS_9ActionArgE
void DecrementSmallKey(ActionResult* out, const ActionArg& arg) {
    DungeonState* dungeon;
    int keys;
    int count = arg.params().getInt("count");
    if (count > 0) goto take;
done:
    finishImmediately(out);
    return;
take:
    if (gCurrentDungeon == 0xff) goto done;
    dungeon = gDungeonStates[gCurrentDungeon];
    keys = dungeon->mSmallKeys - count;
    keys = keys < 0xff ? keys : 0xff;
    if (keys > 0) goto store;
    keys = 0;
store:
    dungeon->mSmallKeys = keys;
    goto done;
}

// 0x07e2890 _ZN5event14AddSecretShellEPNSt3__110shared_ptrINS_10ActionTaskEEERKNS_9ActionArgE
void AddSecretShell(ActionResult* out, const ActionArg& arg) {
    int index = arg.params().getInt("index");
    if (!testBit(gGameState.mSave->mSecretShells, index)) addItem(ItemId_SecretShell, 1, uint8_t(index));
    finishImmediately(out);
}

// 0x07e2910 _ZN5event13AddGoldenLeafEPNSt3__110shared_ptrINS_10ActionTaskEEERKNS_9ActionArgE
void AddGoldenLeaf(ActionResult* out, const ActionArg& arg) {
    int index = arg.params().getInt("index");
    if (!testBit(gGameState.mSave->mGoldenLeaves, index)) addItem(ItemId_GoldenLeaf, 1, uint8_t(index));
    finishImmediately(out);
}

// 0x07e2990 _ZN5event9AddBottleEPNSt3__110shared_ptrINS_10ActionTaskEEERKNS_9ActionArgE
void AddBottle(ActionResult* out, const ActionArg& arg) {
    int index = arg.params().getInt("index");
    if (!(gGameState.mSave->mItems[0] & 1ul << (index + cBottleBit))) addItem(ItemId_Bottle, 1, uint8_t(index));
    finishImmediately(out);
}

// 0x07e3240 _ZN5event17HasAllInstrumentsERKNS_8QueryArgE
int HasAllInstruments(const QueryArg&) {
    return (gGameState.mSave->mItems[1] & cAllInstruments) == cAllInstruments;
}

// 0x07e33b0 _ZN5event9HasBottleERKNS_8QueryArgE
int HasBottle(const QueryArg& arg) {
    int index = arg.params().getInt("index");
    return (gGameState.mSave->mItems[0] & 1ul << (index + cBottleBit)) != 0;
}

// 0x07e3260 _ZN5event8HasPrizeERKNS_8QueryArgE
int HasPrize(const QueryArg& arg) {
    int prizeType = arg.params().getInt("prizeType");
    int count = arg.params().getInt("count");
    if (__builtin_expect(count < 1, 0)) return true;
    return hasPrize(uint8_t(prizeType) < 0x15 ? prizeType : -1, count, -1);
}

int prizeTypeFromKey(const ore::StringView& key);    // 0x0148820
void addPrize(int prizeType, int count, int index);  // 0x01489c0

// 0x07e1c70 _ZN5event13AddPrizeByKeyEPNSt3__110shared_ptrINS_10ActionTaskEEERKNS_9ActionArgE
void AddPrizeByKey(ActionResult* out, const ActionArg& arg) {
    ore::StringView prizeKey;
    evfl::getString(&prizeKey, arg.params(), "prizeKey");
    int count = arg.params().getInt("count");
    int index = arg.params().getInt("index");
    addPrize(prizeTypeFromKey(prizeKey), count, index);
    finishImmediately(out);
}

}  // namespace event
