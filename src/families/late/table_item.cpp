// An item of the item table that lies in a field: what it does when it is made (include/actor/SetUp.h). It goes on when its two files are loaded. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/SetUp.h"
#define USED __attribute__((used))
#define INL __attribute__((always_inline))

KEPT_POINTER(field::Self<97>)
// ---- one number for each function
namespace field {
template <> struct Loaded<97> {};
struct Base97a { virtual ~Base97a(); }; struct Base97b { virtual ~Base97b(); };
struct Data97 : virtual Base97a, virtual Base97b, virtual After<Loaded<97>>::Ending { virtual bool isWhole(); };                    // a loaded file
struct Request97 : virtual Data97 {};                                                                      // one that is still being read
struct Handle97 {
    std::shared_ptr<Data97> any() const { if (mData) return mData; return mRequest; }
    std::shared_ptr<Data97> mData; std::shared_ptr<Request97> mRequest;
};
typedef std::shared_ptr<After<Loaded<97>>::Ending> Ending97;
struct ItemRow97 { const char* mModel; int mLength; };              // guess
struct ItemRef97 {                                                  // a row of the table and what keeps the table there
    ItemRef97() : mRow(nullptr) {}
    ItemRef97(ItemRef97&&);
    ItemRef97& operator=(ItemRef97&& o) noexcept;                                   // 0x0140e90
    std::shared_ptr<void> mTable;
    const ItemRow97* mRow;                                          // 0x10
};
struct Reader97 {
    struct Head { char _0[0x28]; unsigned mCount; };
    void rowInto(NOESCAPE ItemRef97* out, unsigned index) const;
    char _0[0x70];
    Head* mHead;                                                    // 0x70
};
struct Items97 {
    MAKER ItemRef97 row(unsigned index) const { ItemRef97 made; mReader->rowInto(&made, index); return made; }        // 0x0148410
    std::shared_ptr<const Reader97> mReader;
};
struct ItemTables97 {
    static ItemTables97* instance() {
        if (!sInstance) sInstance = std::unique_ptr<ItemTables97>(new ItemTables97());
        return sInstance.get();
    }
    Items97 mItems;
    std::shared_ptr<void> _10[3];
    static std::unique_ptr<ItemTables97> sInstance;                                 // 0x1cacf28
};
void modelInto97(NOESCAPE Handle97* out, const char* name, int length);
MAKER Handle97 modelOf97(const char* name, int length) { Handle97 made; modelInto97(&made, name, length); return made; }          // 0x0140f10
void iconsInto97(NOESCAPE Handle97* out);
MAKER Handle97 icons97() { Handle97 made; iconsInto97(&made); return made; }                                      // 0x0140ff0
struct Both97 : After<Loaded<97>>::Ending {};                       // waits for two others
void firstInto97(NOESCAPE std::shared_ptr<Both97>* out, const Ending97& a);
void addSecond97(NOESCAPE std::shared_ptr<Both97>* out, NOESCAPE const Ending97& b);
MAKER std::shared_ptr<Both97> both97(const Ending97& a, const Ending97& b) {        // 0x00dc880: waits for both. It only reads `b`, the caller knows its pointer afterwards
    std::shared_ptr<Both97> made;
    firstInto97(&made, a);
    Ending97 second(b);
    addSecond97(&made, second);
    return made;
}

struct Item97 : Self<97> {
    ItemRef97 mRow;                                                 // 0x2a8
    void setUp();
};
struct Then97 { Item97* mThis; std::weak_ptr<Self<97>> mSelf; Handle97 mModel; Handle97 mIcons; std::shared_ptr<Init<97>> mInit; void operator()(Loaded<97>) const;
    INL Then97(Item97* t, const std::weak_ptr<Self<97>>& self, const Handle97& model, const Handle97& icons, const std::shared_ptr<Init<97>>& init) : mThis(t), mSelf(self), mModel(model), mIcons(icons), mInit(init) {}
    INL Then97(const Then97&) = default; INL Then97(Then97&&) = default; INL ~Then97() = default;
};
MAKER After<Loaded<97>>::Next next97(Then97 f) { return std::move(f); }                                                      // 0x0141070
// family 0x013fce0 _ZN5field6Item975setUpEv
USED void Item97::setUp() {
    if (ItemTables97::instance()->mItems.mReader->mHead->mCount > unsigned(mOptions[0].mValue)) {
        mRow = ItemTables97::instance()->mItems.row((unsigned char)mOptions[0].mValue);
        std::shared_ptr<Init<97>> init = addDeferredInit<97>(this, Name("DeferredInitComp", 16));
        Handle97 model = modelOf97(mRow.mRow->mModel, mRow.mRow->mLength);
        Handle97 icons = icons97();
        std::shared_ptr<Both97> both = both97(Ending97(model.any()), Ending97(icons.any()));
        std::weak_ptr<Self<97>> self = selfOf<Self<97>>(weak_from());
        After<Loaded<97>>::end(both, next97(Then97{this, self, model, icons, init}));
    } else {
        destroy(this);
    }
}
}
