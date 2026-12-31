// An item that is shown: asks for its file, makes the model and goes on when both are there. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/After.h"
#define USED __attribute__((used))
namespace shown { template <int N> struct Tag {}; }
// ---- one number for each function
namespace shown {
typedef After<Tag<42>>::Ending Ending42;
struct Base42a { virtual ~Base42a(); }; struct Base42b { virtual ~Base42b(); };
struct Data42 : virtual Base42a, virtual Base42b, virtual Ending42 { virtual bool isWhole(); };                // a loaded file
struct Request42 : virtual Data42 {};                                 // one that is still being read
struct Handle42 {
    std::shared_ptr<Data42> any() const { if (mData) return mData; return mRequest; }
    bool isEmpty() const { return !mData && !mRequest; }
    std::shared_ptr<Data42> mData; std::shared_ptr<Request42> mRequest;
};
struct Loader42 {                                                    // ResourceLoader
    Loader42();                                                      // 0x0fb9660
    static Loader42* instance() {
        if (!sInstance) sInstance = new Loader42;
        return sInstance;
    }
    void find(NOESCAPE Handle42* out, const Name& path);
    MAKER Handle42 request(const Name& path) { Handle42 handle; find(&handle, path); return handle; }        // 0x0fbbe50
    char _0[0x4b8];
    static Loader42* sInstance;                                      // 0x1cc6db8
};
struct Both42 : Ending42 {};                                         // over when both are
void bothInto42(NOESCAPE std::shared_ptr<Both42>* out, std::shared_ptr<Ending42> a, std::shared_ptr<Ending42> b);
MAKER std::shared_ptr<Both42> both42(const std::shared_ptr<Ending42>& a, const std::shared_ptr<Ending42>& b) { std::shared_ptr<Both42> made; bothInto42(&made, a, b); return made; }     // 0x00dc880
struct Owner42 : Object {};
struct Holder42 : Living {};                                         // guess: what the item belongs to
inline std::shared_ptr<Holder42> holderOf42(const std::shared_ptr<Owner42>& p) {      // dynamicPointerCast<Living> with run counts of its own
    Object* o = p.get();
    const Type& type = TypeOf<Living>::get();
    if (o && o->isKindOf(type)) return std::shared_ptr<Holder42>(p, static_cast<Holder42*>(o));
    return std::shared_ptr<Holder42>();
}
inline bool isGood42(std::shared_ptr<Holder42> p) { return p && !(p->mFlags & Object::cDead); }
struct Model42 : virtual Base42a, virtual Base42b, virtual Ending42 {};
struct Item42;
void destroy42(Item42* p);                                            // 0x0fac040
struct Item42 : Object {
    virtual void w0(); virtual void w42(); virtual void w2(); virtual void w3();
    virtual std::shared_ptr<Model42> makeModel(const Name& name, const std::shared_ptr<Object>& self);              // 0xa0
    virtual void* w5() noexcept;
    virtual void* w6() noexcept;
    virtual Name fileName() noexcept;                               // 0xb8
    void setUp();
    std::weak_ptr<Owner42> mParent;                                  // 0x48
    char _58[0x148 - 0x58];
    Handle42 mFile;                                                  // 0x148
    char _168[0x20];
    std::shared_ptr<Model42> mModel;                                 // 0x188
    std::shared_ptr<Ending42> mLoading;                              // 0x198
    void* mA;                                                       // 0x1a8
    void* mB;
};
MAKER std::shared_ptr<Item42> selfOf42(const std::weak_ptr<Object>& p) { return sharedFrom<Item42>(p); }      // 0x00dba00
struct Then42 { std::shared_ptr<Item42> mSelf; void operator()(Tag<42>) const; };
// family 0x00d9690 _ZN5shown6Item425setUpEv
USED void Item42::setUp() {
    std::shared_ptr<Item42> self = selfOf42(weak_from());
    mA = w5();
    mB = w6();
    std::shared_ptr<Holder42> holder = holderOf42(mParent.lock());
    if (!isGood42(holder)) {
        destroy42(this);
        return;
    }
    mFile = Loader42::instance()->request(fileName());
    if (mFile.isEmpty()) {
        destroy42(this);
        return;
    }
    mModel = makeModel(Name("ItemModel", 9), self);
    if (!mModel) {
        destroy42(this);
        return;
    }
    mLoading = both42(mModel, mFile.any());
    After<Tag<42>>::endOf(mLoading, Then42{self});
}
USED void useItem42(Loader42* l, const Name& n, const std::weak_ptr<Object>& w, const std::shared_ptr<Ending42>& e) { l->request(n); selfOf42(w); both42(e, e); }
}
