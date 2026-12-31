// Classes that put themselves into two of the manager's lists. Names are guesses.
// build: lto ../lib/types.cpp
#include "lib/actor.h"

enum : unsigned { cListedFourth = 0x800 };       // the flag of the fourth list

// The same as ObjectList::add, with the flag of the list and the function it calls as parameters.
template <unsigned Flag, class T, void (T::*Call)()> inline void addTo(ObjectList& list, const std::shared_ptr<T>& p) {
    enum : unsigned { cReady = 0x40000017 | Flag };
    p->mFlags |= Flag;
    int priority = p->getListPriority();
    list.insert(p.get(), [p]() -> JobPtr { if ((p->mFlags & cReady) == (0x17 | Flag)) (p.get()->*Call)(); return JobPtr(); }, priority);
}

namespace per {
template <int N, unsigned First, unsigned Second, int A, int B> struct Both : Kind<Both<N, First, Second, A, B>, Actor> {
    ~Both() override;
    void update(); void draw();
    __attribute__((used)) void enterLists() override {
        ObjectManager& manager = ObjectManager::instance();
        std::shared_ptr<Both> self = sharedFrom<Both>(this->weak_from());
        addTo<First, Both, &Both::update>(manager.mLists[A], self);
        addTo<Second, Both, &Both::draw>(manager.mLists[B], self);
    }
};
template <class T> __attribute__((used)) std::shared_ptr<T> again(T& o) { return sharedFrom<T>(o.weak_from()); }
using UpdatedAndLate = Both<0, Object::cListed, Object::cListedLate, 1, 2>;
using LateAndFourth = Both<1, Object::cListedLate, cListedFourth, 2, 4>;
template std::shared_ptr<UpdatedAndLate> again(UpdatedAndLate&);
template std::shared_ptr<LateAndFourth> again(LateAndFourth&);
__attribute__((used)) void construct(void* a, void* b) { new (a) UpdatedAndLate; new (b) LateAndFourth; }
}
// family 0x09262b0 _ZN3per4BothILi0ELj256ELj512ELi1ELi2EE10enterListsEv
