// A pedestal for an item: what it does when it is made (include/actor/SetUp.h). It goes on when the pedestal and the item's file are loaded. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/SetUp.h"
#define USED __attribute__((used))
#define INL __attribute__((always_inline))

KEPT_POINTER(field::Self<98>)
KEPT_POINTER(field::Part<98>)
// ---- one number for each function
namespace field {
template <> struct Loaded<98> {};
struct Base98a { virtual ~Base98a(); }; struct Base98b { virtual ~Base98b(); };
struct Data98 : virtual Base98a, virtual Base98b, virtual After<Loaded<98>>::Ending { virtual bool isWhole(); };                    // a loaded file
struct Request98 : virtual Data98 {};                                                                      // one that is still being read
struct Handle98 {
    std::shared_ptr<Data98> any() const { if (mData) return mData; return mRequest; }
    std::shared_ptr<Data98> mData; std::shared_ptr<Request98> mRequest;
};
struct ItemName98 { ItemName98() {} ItemName98(const ItemName98& o) : mText(o.mText), mLength(o.mLength) {} const char* mText; size_t mLength; };
typedef std::shared_ptr<After<Loaded<98>>::Ending> Ending98;
int kindOf98(const ItemName98& name);                               // 0x0148820
void itemNameInto98(NOESCAPE ItemName98* out, Field* p);
MAKER ItemName98 itemName98(Field* p) { ItemName98 made; itemNameInto98(&made, p); return made; }                 // 0x0c29f10
void fileInto98(NOESCAPE Handle98* out, const ItemName98& name);
MAKER Handle98 fileOf98(const ItemName98& name) { Handle98 made; fileInto98(&made, name); return made; }          // 0x014a580
struct Both98 : After<Loaded<98>>::Ending {};                       // waits for two others
void firstInto98(NOESCAPE std::shared_ptr<Both98>* out, const Ending98& a);
void addSecond98(NOESCAPE std::shared_ptr<Both98>* out, NOESCAPE const Ending98& b);
MAKER std::shared_ptr<Both98> both98(const Ending98& a, const Ending98& b) {        // 0x00dc880: waits for both. It only reads `b`, the caller knows its pointer afterwards
    std::shared_ptr<Both98> made;
    firstInto98(&made, a);
    Ending98 second(b);
    addSecond98(&made, second);
    return made;
}

struct Pedestal98 : Self<98> {
    std::shared_ptr<PartBase<98>> mPart;                              // 0x2a8
    char _2b8[0x30];
    signed char mItem;                                              // 0x2e8
    void setUp();
};
struct Then98 { Pedestal98* mThis; std::weak_ptr<Self<98>> mSelf; Handle98 mFile; std::shared_ptr<Init<98>> mInit; void operator()(Loaded<98>) const;
    INL Then98(Pedestal98* t, const std::weak_ptr<Self<98>>& self, const Handle98& file, const std::shared_ptr<Init<98>>& init) : mThis(t), mSelf(self), mFile(file), mInit(init) {}
    INL Then98(const Then98&) = default; INL Then98(Then98&&) = default; INL ~Then98() = default;
};
MAKER After<Loaded<98>>::Next next98(Then98 f) { return std::move(f); }                                                      // 0x0c2a250
// family 0x0c291e0 _ZN5field10Pedestal985setUpEv
USED void Pedestal98::setUp() {
    mItem = kindOf98(itemName98(this));
    if (mItem == -1) {
        destroy(this);
        return;
    }
    std::shared_ptr<Init<98>> init = addDeferredInit<98>(this, Name("DeferredInitComp", 16));
    mPart = addPart<Part<98>>(this, Name("PedestalComp", 12));
    if (!mPart) {
        destroy(this);
        return;
    }
    Handle98 file = fileOf98(itemName98(this));
    std::shared_ptr<Both98> both = both98(Ending98(mPart->mLoading), Ending98(file.any()));
    std::weak_ptr<Self<98>> self = selfOf<Self<98>>(weak_from());
    After<Loaded<98>>::end(both, next98(Then98{this, self, file, init}));
}
}
