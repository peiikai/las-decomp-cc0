// The tables that the game looks its values up in by number.
#include "game/ParamTable.h"
#include "util/FixedString.h"

struct FieldParam;  // the table at 0x1cb24f8, a guess

// 0x0825970 _ZNK10ParamTableI10FieldParamLj64EE4findEi
template struct ParamTable<FieldParam, 64>;

// 0x0825550 _ZNK15GlobalFlagTable4findEi
TableEntry<GlobalFlagParam> GlobalFlagTable::find(int index) const {
    if (unsigned(index) >= 2048) return TableEntry<GlobalFlagParam>();
    size_t i = index;
    return TableEntry<GlobalFlagParam>(mSheet, mEntries[i]);
}

// 0x08252f0 _ZN15GlobalFlagTable4loadERKNSt3__110shared_ptrIK15GlobalFlagSheetEE
void GlobalFlagTable::load(const std::shared_ptr<const GlobalFlagSheet>& sheet) {
    memset(mEntries, 0, sizeof(mEntries));
    mSheet = sheet;
    if (!mSheet) return;
    unsigned count = mSheet->mLines->mCount;
    for (unsigned i = 0; i < count; ++i) {
        TableEntry<GlobalFlagParam> line = mSheet->at(i);
        int index = line.mEntry->mIndex;
        if (unsigned(index) >= 2048 || mEntries[index] != nullptr) continue;
        mEntries[index] = line.mEntry;
    }
}

// 0x08256f0 _ZN14WarpPointTable4loadERKNSt3__110shared_ptrIK14WarpPointSheetEE
void WarpPointTable::load(const std::shared_ptr<const WarpPointSheet>& sheet) {
    memset(mEntries, 0, sizeof(mEntries));
    mCount = 0;
    mSheet = sheet;
    if (!mSheet) return;
    unsigned count = mSheet->mLines->mCount;
    for (unsigned i = 0; i < count; ++i) {
        TableEntry<WarpPointParam> line = mSheet->at(i);
        int index = line.mEntry->mIndex;
        if (unsigned(index) >= 64 || mEntries[index] != nullptr) continue;
        mEntries[index] = line.mEntry;
        if (line.mEntry->mIsCounted) ++mCount;
    }
}

// 0x0823120 _ZN11FixedStringILm128EEaSERKN3ore10StringViewE
template FixedString<128>& FixedString<128>::operator=(const ore::StringView& text);
