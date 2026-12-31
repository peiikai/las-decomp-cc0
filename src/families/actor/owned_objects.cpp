// Shared pointers to objects that are deleted in a special way. Names are guesses.
// build: lto
#include "actor/std.h"

namespace per {
template <int N> struct Counted : std::enable_shared_from_this<Counted<N>> { virtual ~Counted(); };
// Deletes the object and counts it out.
struct CountOut {
    int* mCount;
    template <class T> void operator()(T* p) const { if (p) { delete p; --*mCount; } }
};
void freeMemory(void* p);                                                // 0x0fee220
template <int N> struct Pooled : std::enable_shared_from_this<Pooled<N>> { virtual void a(); virtual void b(); virtual void destroy(); };
struct PoolFree { template <class T> void operator()(T* p) const { p->destroy(); freeMemory(p); } };
void keep(void*);
template <class T, class D> __attribute__((used)) void own(T* p, D d) { std::shared_ptr<T> a(p, d); keep(&a); std::shared_ptr<T> b(p, d); keep(&b); }
template void own(Counted<1>*, CountOut);
template void own(Counted<2>*, CountOut);
template void own(Pooled<1>*, PoolFree);
}
// family 0x000c6a0 _ZNSt3__110shared_ptrIN3per7CountedILi1EEEEC2IS3_NS1_8CountOutEEEPT_T0_NS_9enable_ifIXsr14is_convertibleIS8_PS3_EE5valueENS4_5__natEE4typeE
// family 0x083d690 _ZNSt3__110shared_ptrIN3per7CountedILi2EEEEC2IS3_NS1_8CountOutEEEPT_T0_NS_9enable_ifIXsr14is_convertibleIS8_PS3_EE5valueENS4_5__natEE4typeE
// family 0x0018ed0 _ZNSt3__110shared_ptrIN3per6PooledILi1EEEEC2IS3_NS1_8PoolFreeEEEPT_T0_NS_9enable_ifIXsr14is_convertibleIS8_PS3_EE5valueENS4_5__natEE4typeE
