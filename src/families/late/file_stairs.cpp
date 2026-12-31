// The stairs: asks for their event file and goes on when it is loaded. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/After.h"
#define USED __attribute__((used))

namespace files { template <int N> struct Owner; }
namespace std { inline namespace __1 {                              // the pointer's destructor stayed a function (0x07eae40)
template <> __attribute__((noinline)) inline shared_ptr<files::Owner<22>>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }
} }
namespace files {
template <int N> struct Tag {};
struct Base1 { virtual ~Base1(); }; struct Base2 { virtual ~Base2(); };
template <int N> struct Data : virtual Base1, virtual Base2, virtual After<Tag<N>>::Ending { virtual bool isWhole(); };                     // a loaded file
template <int N> struct Whole : Data<N> {};                                                                           // one that is there
template <int N> struct Request : virtual Data<N> {};                                                                // one that is still being read
template <int N> struct Handle {
    std::shared_ptr<Data<N>> any() const { if (mData) return mData; return mRequest; }
    std::shared_ptr<Whole<N>> mData; std::shared_ptr<Request<N>> mRequest;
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
struct Stairs22 {
    void clear();                                                   // 0x08545c0, guess
    void start();
    void* _0;
    Object* mOwner;                                                 // 0x08
    void* mOwnerCounts;                                             // 0x10
};
struct Then22 { Stairs22* mStairs; std::weak_ptr<Owner<22>> mOwner; Handle<22> mFile; void operator()(Tag<22>) const; };
// family 0x082fac0 _ZN5files8Stairs225startEv
USED void Stairs22::start() {
    clear();
    std::weak_ptr<Owner<22>> owner = ownerOf<22>(mOwner, mOwnerCounts);
    Handle<22> file = Loader<22>::instance()->request(Name("event/Stairs.bfevfl", 19));
    std::shared_ptr<Data<22>> any = file.any();
    After<Tag<22>>::end(any, Then22{this, owner, file});
}
USED void use22(Loader<22>* l, const Name& n, Object* o) { l->request(n); ownerOf<22>(o, o); }
}
