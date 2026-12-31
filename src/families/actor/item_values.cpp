// A value set in an item found by its number, if its owner still exists. Names are guesses.
#include "actor/std.h"
#include <vector>
#include <algorithm>

namespace per {
struct Item { int mId; char _4[12]; struct { uint64_t a, b; } mValues[3]; char _40[0x20]; };
struct Items {
    char _0[0x138];
    std::vector<Item> mItems;                                            // 0x138
    Item* find(int id) {
        auto it = std::find_if(mItems.begin(), mItems.end(), [id](const Item& i) { return i.mId == id; });
        return it != mItems.end() ? &*it : nullptr;
    }
};
struct ItemRef {
    int mId;                                                             // -1: none
    std::weak_ptr<Items> mOwner;
    bool exists() const { return mId != -1 && mOwner.lock() != nullptr; }
    template <int WHICH> __attribute__((used)) void set(const uint64_t (&v)[2]) {
        if (!exists()) return;
        if (Item* i = mOwner.lock()->find(mId)) {
            i->mValues[WHICH].b = v[1];
            i->mValues[WHICH].a = v[0];
        }
    }
};
template void ItemRef::set<0>(const uint64_t (&)[2]);
template void ItemRef::set<1>(const uint64_t (&)[2]);
template void ItemRef::set<2>(const uint64_t (&)[2]);
}
// family 0x0fd5880 _ZN3per7ItemRef3setILi0EEEvRA2_Km
// family 0x0fd59d0 _ZN3per7ItemRef3setILi1EEEvRA2_Km
// family 0x0fd5b20 _ZN3per7ItemRef3setILi2EEEvRA2_Km
