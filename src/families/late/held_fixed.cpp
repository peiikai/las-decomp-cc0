// A character that holds up one of two items: which one, a flag of the save data says. See held_items.cpp. Names are guesses.
// build: lto ../lib/types.cpp
#include "held_items.h"

struct Flags {                                                      // guess: the flags of the save data by name
    static Flags* sInstance;
    template <int N> static Flags* instance() { if (!sInstance) sInstance = new Flags; return sInstance; }
    __attribute__((noinline)) bool get(const Name& name, Object* who);  // 0x0f9dd40
    void *_0 = nullptr, *_8 = nullptr;
};
// ---- one number for each function
namespace held {
template <> struct Holder<82> : Node {
    char _88[0xd8 - 0x88];
    std::shared_ptr<Resources<82>> mResources;                        // 0xd8
    char _e8[0x2e0 - 0xe8];
    std::shared_ptr<Model<82>> mModel;                              // 0x2e0
    std::shared_ptr<Resources<82>> resources() const { return mResources; }
    std::shared_ptr<End<82>> create();
    bool foundMushroom() const { return Flags::instance<82>()->get(Name("TarinMushroom", 13), ownerOf<Owner<82>>(this).get()); }
    std::shared_ptr<End<82>> createItem(int item) {
        std::shared_ptr<Holder> self = selfOf<Holder>(weak_from());
        mModel = makeModel<82>(ownerOf<Owner<82>>(this), Name("ItemModel", 9), resources(), item);
        After<Tag<82>>::end(mModel, ReadyOne<82>{self});
        return mModel;
    }
};
// family 0x0a45900 _ZN4held6HolderILi82EE6createEv
USED std::shared_ptr<End<82>> Holder<82>::create() { return createItem(foundMushroom() ? 10 : 0x21); }
}
