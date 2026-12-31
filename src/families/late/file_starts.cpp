// Asks for a file of the owner's and goes on when it is loaded. Names are guesses.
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
struct Starter20 {
    void start();
    void* _0;
    Object* mOwner;                                                 // 0x08
    void* mOwnerCounts;                                             // 0x10
    char _18[0x58 - 0x18];
    Handle<20> mFile;                                               // 0x58
};
struct Then20 { std::weak_ptr<Owner<20>> mOwner; void operator()(Tag<20>) const; };
// family 0x00e6780 _ZN5files9Starter205startEv
USED void Starter20::start() {
    std::weak_ptr<Owner<20>> owner = ownerOf<20>(mOwner, mOwnerCounts);
    mFile = Loader<20>::instance()->request(Name("actor/CommonDamage.bfres", 24));
    After<Tag<20>>::end(mFile.any(), Then20{owner});
}
}
