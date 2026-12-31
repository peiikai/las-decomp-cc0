// Taking ownership of a new object: the shared pointer is also stored in the object itself.
// build: lto
#include <memory>

// The front of Object (lib/actor.h) as the constructor of shared_ptr must see it. The game's copies come in two shapes that
// differ only in how rarely the object already had an owner, so there were at least two such base classes: 1 and 2.
template <int N> struct Shared : std::enable_shared_from_this<Shared<N>> { virtual int v0(); virtual void v1(); virtual ~Shared(); };
namespace per { template <int N> struct Class : Shared<N> {}; }

// family 0x0058c40 _ZNSt3__110shared_ptrIN3per5ClassILi1EEEEC2IS3_EEPT_NS_9enable_ifIXsr14is_convertibleIS7_PS3_EE5valueENS4_5__natEE4typeE
template __attribute__((used)) std::shared_ptr<per::Class<1>>::shared_ptr(per::Class<1>*, __nat);
// family 0x00b7a50 _ZNSt3__110shared_ptrIN3per5ClassILi2EEEEC2IS3_EEPT_NS_9enable_ifIXsr14is_convertibleIS7_PS3_EE5valueENS4_5__natEE4typeE
template __attribute__((used)) std::shared_ptr<per::Class<2>>::shared_ptr(per::Class<2>*, __nat);
