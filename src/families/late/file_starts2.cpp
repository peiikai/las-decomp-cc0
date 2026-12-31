// Asks for a file of the owner's, or uses what is there, and goes on when it is loaded. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/After.h"
#define USED __attribute__((used))

namespace files {
template <int N> struct Tag {};
struct Base1 { virtual ~Base1(); }; struct Base2 { virtual ~Base2(); };
template <int N> struct Data : virtual Base1, virtual Base2, virtual After<Tag<N>>::Ending { virtual bool isWhole(); };                     // a loaded file
template <int N> struct Request : virtual Data<N> {};                                                                // one that is still being read
template <int N> struct Handle {
    std::shared_ptr<Data<N>> any() const { if (mData) return mData; return mRequest; }
    std::shared_ptr<Data<N>> mData; std::shared_ptr<Request<N>> mRequest;
};
template <int N> struct Loader {                                    // ResourceLoader once more, with run counts of its own
    Loader();                                                       // 0x0fb9660
    static Loader* instance() {
        if (!sInstance) sInstance = new Loader;
        return sInstance;
    }
    void find(NOESCAPE Handle<N>* out, const Name& path);
    MAKER Handle<N> request(const Name& path) { Handle<N> handle; find(&handle, path); return handle; }              // 0x0fbbe50
    char _0[0x4b8];
    static Loader* sInstance;                                       // 0x1cc6db8
};
template <int N> struct Owner : virtual Object {};
template <int N> void ownerInto(NOESCAPE std::shared_ptr<Owner<N>>* out, Object* p, void* counts);
template <int N> MAKER std::shared_ptr<Owner<N>> ownerOf(Object* p, void* counts) { std::shared_ptr<Owner<N>> made; ownerInto(&made, p, counts); return made; }      // 0x00e70b0
}
// ---- one number for each function
namespace files {
struct Watched21 { char _0[0x43]; unsigned char mFlags; };          // guess
struct Shown21;                                                     // guess: what is ready from before
struct Starter21 {
    static bool isGood(std::shared_ptr<Watched21> p) { return p && !(p->mFlags & 0x40); }
    void start();
    void useCopy(std::shared_ptr<Shown21> p, void* how);
    __attribute__((noinline)) void use(std::shared_ptr<Shown21> p, void* how) { useCopy(p, how); }                // 0x0133980
    void begin();                                                   // 0x01331b0
    void* _0;
    Object* mOwner;                                                 // 0x08
    void* mOwnerCounts;                                             // 0x10
    char _18[0x48 - 0x18];
    std::weak_ptr<Watched21> mWatched;                              // 0x48
    char _58[0x78 - 0x58];
    std::shared_ptr<Shown21> mShown;                                // 0x78
    void* mHow;                                                     // 0x88
    Handle<21> mFile;                                               // 0x90
};
struct Then21 { std::weak_ptr<Owner<21>> mOwner; void operator()(Tag<21>) const; };
// family 0x0132240 _ZN5files9Starter215startEv
USED void Starter21::start() {
    std::shared_ptr<Watched21> watched = mWatched.lock();
    if (!isGood(watched)) return;
    if (!mShown) {
        std::weak_ptr<Owner<21>> owner = ownerOf<21>(mOwner, mOwnerCounts);
        mFile = Loader<21>::instance()->request(Name("actor/CommonFakeShadow.bfres", 28));
        After<Tag<21>>::end(mFile.any(), Then21{owner});
        return;
    }
    use(mShown, mHow);
    begin();
}
}
