// build: lto
// The actor classes that did run in the profiling session put themselves into the second list like those in actor_small.cpp, but everything is
// inlined into one function (0x35030; 0x3e390 for the classes whose list function is empty).
#include "lib/actor.h"

#define KEEP __attribute__((used))

namespace per {
template <int N> struct Enters : Kind<Enters<N>, Actor> { ~Enters() override; void update(); void enterLists() override { ObjectManager::instance().enter(sharedFrom<Enters>(this->weak_from())); } };
template <int N> struct EntersNone : Kind<EntersNone<N>, Actor> { ~EntersNone() override; void update(); void enterLists() override { ObjectManager::instance().enterNone(sharedFrom<EntersNone>(this->weak_from())); } };
// The same with the cast kept as a function (0x74f80, 0x86600): with a priority of its own (0x85290) and with the default one (0x74d10).
template <int N> struct EntersCast : Kind<EntersCast<N>, Actor> { ~EntersCast() override; void update(); void enterLists() override { ObjectManager::instance().enter(sharedFrom<EntersCast>(this->weak_from())); } };
template <int N> struct EntersDefault : Kind<EntersDefault<N>, Listed> { ~EntersDefault() override; void update(); void enterLists() override { ObjectManager::instance().enterDefault(sharedFrom<EntersDefault>(this->weak_from())); } };
// An empty list function with the cast kept as a function (0x70b80).
template <int N> struct EntersNoneCast : Kind<EntersNoneCast<N>, Actor> { ~EntersNoneCast() override; void update(); void enterLists() override { ObjectManager::instance().enterNone(sharedFrom<EntersNoneCast>(this->weak_from())); } };
KEEP void constructNone(void* p) { new (p) EntersNoneCast<1>; }
KEEP void construct(void* p, void* q, void* r, void* s) { new (p) Enters<1>; new (q) EntersNone<1>; new (r) EntersCast<1>; new (s) EntersDefault<1>; }
KEEP void constructInlined(void* p) { new (p) EntersDefault<2>; }                 // the default priority with everything in one function (0x89df0)
}

// Matched against the game

// Matched against the game (one address of each family):
// family 0x0035030 _ZN3per6EntersILi1EE10enterListsEv
// family 0x003e390 _ZN3per10EntersNoneILi1EE10enterListsEv
// family 0x0085290 _ZN3per10EntersCastILi1EE10enterListsEv
// family 0x0074d10 _ZN3per13EntersDefaultILi1EE10enterListsEv
// family 0x0089df0 _ZN3per13EntersDefaultILi2EE10enterListsEv
// family 0x0fd38f0 _ZNSt3__110__function6__funcIZN10ObjectList3addIN3per6EntersILi1EEEEEvRKNS_10shared_ptrIT_EEEUlvE_NS_9allocatorISC_EEF6JobPtrvEE18destroy_deallocateEv
// family 0x0070b80 _ZN3per14EntersNoneCastILi1EE10enterListsEv
