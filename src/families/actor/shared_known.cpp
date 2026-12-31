// std::shared_ptr<T>(p, deleter) for objects that know their own shared pointer (std::enable_shared_from_this): see shared_deleters.cpp.
// build: lto
#include <memory>
#include "actor/Way.h"
#include "actor/shared_ends.h"

namespace per {
template <int N> struct Known : std::enable_shared_from_this<Known<N>> { virtual void v0(); virtual void v1(); virtual ~Known(); };
template <int N> struct Ended final : std::enable_shared_from_this<Ended<N>> { virtual void v0(); ~Ended(); };          // its destructor is not virtual
template <int N> struct Simple : std::enable_shared_from_this<Simple<N>> { ~Simple(); };
}
#define SHARED(T, D) template __attribute__((used)) std::shared_ptr<T>::shared_ptr(T*, D, __nat);
// family 0x10b0320 _ZNSt3__110shared_ptrIN3per5KnownILi1EEEEC2IS3_6EndsUiEEPT_T0_NS_9enable_ifIXsr14is_convertibleIS8_PS3_EE5valueENS4_5__natEE4typeE
SHARED(per::Known<1>, EndsUi)
SHARED(per::Known<2>, Keeps)
// family 0x10b01d0 _ZNSt3__110shared_ptrIN3per5EndedILi1EEEEC2IS3_6EndsUiEEPT_T0_NS_9enable_ifIXsr14is_convertibleIS8_PS3_EE5valueENS4_5__natEE4typeE
SHARED(per::Ended<1>, EndsUi)
// family 0x10c5c00 _ZNSt3__110shared_ptrIN3per6SimpleILi1EEEEC2IS3_6EndsUiEEPT_T0_NS_9enable_ifIXsr14is_convertibleIS8_PS3_EE5valueENS4_5__natEE4typeE
SHARED(per::Simple<1>, EndsUi)
// family 0x10c69b0 _ZNSt3__110shared_ptrIN3per5EndedILi2EEEEC2IS3_6EndsUiEEPT_T0_NS_9enable_ifIXsr14is_convertibleIS8_PS3_EE5valueENS4_5__natEE4typeE
SHARED(per::Ended<2>, EndsUi)
