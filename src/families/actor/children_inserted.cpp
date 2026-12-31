// Like mid/children_insert.cpp, for classes whose shared_ptr has its destructor as a function of its own.
// build: lto
#include "actor/std.h"

namespace per { template <int N> struct Kid; }
namespace std { inline namespace __1 {
template <> __attribute__((noinline)) inline shared_ptr<per::Kid<70>>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }       // 0x0137dc0
}}
#include "actor/Kid.h"

namespace per {
// family 0x06b2fa0 _ZN3per9insertKidINS_3KidILi70EEEJNS_4MoreILi0EEEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameRKNS6_I6ObjectEEDpRKT0_
template void useInsert<Kid<70>, More<0>>(Node*, const Name&, const std::shared_ptr<Object>&, More<0> const&);
}
