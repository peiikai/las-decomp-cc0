// build: lto
// flags: -g
// Actor classes put themselves into a list; here the cast to the class and the insertion stayed functions of their own.
#include "lib/actor.h"

#define KEEP __attribute__((used))

namespace per {
template <int N> struct Calls : Kind<Calls<N>, Actor> { ~Calls() override; void update(); void enterLists() override { ObjectManager::instance().enter(sharedFrom<Calls>(this->weak_from())); } };
// The same with the priority that is in the object (0x5b4f0).
template <int N> struct Reads : Kind<Reads<N>, Listed> { ~Reads() override; void update(); void enterLists() override { ObjectManager::instance().enterDefault(sharedFrom<Reads>(this->weak_from())); } };
KEEP void construct(void* p) { new (p) Calls<1>; }
// In these classes the pointer was mostly empty (hardly ever set in the last one).
KEEP void constructRare(void* p) { new (p) Calls<2>; }
KEEP void constructRareReads(void* p) { new (p) Reads<2>; }
KEEP void constructEmpty(void* p) { new (p) Calls<3>; }
KEEP void constructEmptyReads(void* p) { new (p) Reads<3>; }
// A final class with a fixed priority: the call is known.
template <int Priority> struct Fixed final : Kind<Fixed<Priority>, Actor> {
    ~Fixed() override; void update();
    int getListPriority() const noexcept override { return Priority; }
    void enterLists() override { ObjectManager::instance().enter(sharedFrom<Fixed>(this->weak_from())); }
};
KEEP void constructFixed(void* p) { new (p) Fixed<0x440>; }
KEEP void constructReads(void* p) { new (p) Reads<1>; }

// Another list, with a flag of its own (0x66d00).
template <int N> struct Drawn : Kind<Drawn<N>, Actor> { ~Drawn() override; void draw(); };
template <class T> KEEP void addDrawn(ObjectList& list, const std::shared_ptr<T>& p) {
    p->mFlags |= 0x200;
    int priority = p->getListPriority();
    list.insert(p.get(), [p]() -> JobPtr { p->draw(); return JobPtr(); }, priority);
}
template void addDrawn<Drawn<1>>(ObjectList&, const std::shared_ptr<Drawn<1>>&);
}
// family 0x005b260 _ZN3per5ReadsILi1EE10enterListsEv
// family 0x005b4f0 _ZN10ObjectList10addDefaultIN3per5ReadsILi1EEEEEvRKNSt3__110shared_ptrIT_EE
// family 0x00b8120 _ZN10ObjectList3addIN3per5CallsILi1EEEEEvRKNSt3__110shared_ptrIT_EE
// family 0x0066d00 _ZN3per8addDrawnINS_5DrawnILi1EEEEEvR10ObjectListRKNSt3__110shared_ptrIT_EE
// family 0x00b7e90 _ZN3per5CallsILi1EE10enterListsEv
// family 0x00c5e80 _ZN10ObjectList3addIN3per5CallsILi2EEEEEvRKNSt3__110shared_ptrIT_EE
// family 0x00c5bf0 _ZN3per5CallsILi2EE10enterListsEv
// family 0x0130ad0 _ZN10ObjectList3addIN3per5CallsILi3EEEEEvRKNSt3__110shared_ptrIT_EE
// family 0x012feb0 _ZN3per5CallsILi3EE10enterListsEv
// family 0x0731170 _ZN3per5ReadsILi2EE10enterListsEv
// family 0x0733b70 _ZN10ObjectList10addDefaultIN3per5ReadsILi2EEEEEvRKNSt3__110shared_ptrIT_EE
// family 0x0d86cb0 _ZN10ObjectList10addDefaultIN3per5ReadsILi3EEEEEvRKNSt3__110shared_ptrIT_EE
// family 0x0d867d0 _ZN3per5ReadsILi3EE10enterListsEv
// family 0x0e39060 _ZN10ObjectList3addIN3per5FixedILi1088EEEEEvRKNSt3__110shared_ptrIT_EE
// family 0x0e38dd0 _ZN3per5FixedILi1088EE10enterListsEv
