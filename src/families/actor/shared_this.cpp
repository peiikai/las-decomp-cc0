// build: lto ../lib/types.cpp
// The object itself as the class it is known to be; it must already belong to a shared pointer. The name is a guess.
#include "lib/actor.h"
#define KEEP __attribute__((used))

namespace per {
template <int N> struct Class : Kind<Class<N>, Scenery> {};
template <class T> std::shared_ptr<T> sharedThis(Object& o) { return dynamicPointerCast<T>(o.shared_from_this()); }
template <int N> struct Listable : Kind<Listable<N>, Listed> { ~Listable() override; void update(); void enterLists() override; };
template <int N> KEEP void Listable<N>::enterLists() { ObjectManager::instance().enterDefault(sharedThis<Listable>(*this)); }          // 0x1fba20
template struct Listable<0>;
KEEP void listToo(Object& a, Object& b) { ObjectManager::instance().enterDefault(sharedThis<Listable<0>>(a)); ObjectManager::instance().enterDefault(sharedThis<Listable<0>>(b)); }       // so that both parts stay functions
KEEP void useThis(std::shared_ptr<Class<4>>& r, Object& a, Object& b, Object& c) { r = sharedThis<Class<4>>(a); r = sharedThis<Class<4>>(b); r = sharedThis<Class<4>>(c); }
KEEP void castListable(std::shared_ptr<Listable<0>>& r, const std::shared_ptr<Object>& p) { r = dynamicPointerCast<Listable<0>>(p); }
KEEP void castFourthToo(std::shared_ptr<Class<4>>& r, const std::shared_ptr<Object>& p) { r = dynamicPointerCast<Class<4>>(p); }
}
// family 0x01fc280 _ZN3per10sharedThisINS_5ClassILi4EEEEENSt3__110shared_ptrIT_EER6Object
// family 0x01fba20 _ZN3per8ListableILi0EE10enterListsEv
