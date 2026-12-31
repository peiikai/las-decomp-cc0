// build: lto
// Classes that put themselves into a list like those in enter.cpp, but adding is a function of its own because it is called from a second place as well.
#include "lib/actor.h"

#define KEEP __attribute__((used))

namespace per {
template <int N> struct EnteredLate : Kind<EnteredLate<N>, Actor> { ~EnteredLate() override; void update(); void enterLists() override { ObjectManager::instance().enterLate(sharedFrom<EnteredLate>(this->weak_from())); } };
template <int N> struct EnteredDefault : Kind<EnteredDefault<N>, Listed> { ~EnteredDefault() override; void update(); void enterLists() override { ObjectManager::instance().enterDefault(sharedFrom<EnteredDefault>(this->weak_from())); } };
KEEP void again(ObjectList& l, const Object& o) {
    l.addLate(sharedFrom<EnteredLate<1>>(o.weak_from()));
    l.addDefault(sharedFrom<EnteredDefault<1>>(o.weak_from()));
}
KEEP void construct(void* q, void* r) { new (q) EnteredLate<1>; new (r) EnteredDefault<1>; }
}

// Matched against the game (one address of each family):
// family 0x005b4f0 _ZN10ObjectList10addDefaultIN3per14EnteredDefaultILi1EEEEEvRKNSt3__110shared_ptrIT_EE
// family 0x0066a50 _ZN3per11EnteredLateILi1EE10enterListsEv
// family 0x0fd38f0 _ZNSt3__110__function6__funcIZN10ObjectList7addLateIN3per11EnteredLateILi1EEEEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISC_EEF6JobPtrvEE18destroy_deallocateEv
