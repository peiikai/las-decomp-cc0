// Goes on when a file is loaded, or when it is known that it will not be. Names are guesses.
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
}
// ---- one number for each function
namespace files {
MAKER void whenLoaded32(const Handle<32>& file, const After<Tag<32>>::Next& next);
// family 0x003c170 _ZN5files12whenLoaded32ERKNS_6HandleILi32EEERKNSt3__18functionIFvNS_3TagILi32EEEEEE
USED void whenLoaded32(const Handle<32>& file, const After<Tag<32>>::Next& next) { After<Tag<32>>::end(file.any(), next); }
}
