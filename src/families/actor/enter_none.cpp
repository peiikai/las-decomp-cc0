// build: lto
// An actor class with an empty list function, as EntersNone in families/lib/enter.cpp, but its objects were alive in the profiling session.
#include "lib/actor.h"

namespace per {
template <int N> struct EntersEmpty : Kind<EntersEmpty<N>, Actor> {
    ~EntersEmpty() override;
    void enterLists() override { ObjectManager::instance().enterNone(sharedFrom<EntersEmpty>(this->weak_from())); }
};
__attribute__((used)) void construct(void* p) { new (p) EntersEmpty<1>; }
}
// family 0x0254e90 _ZN3per11EntersEmptyILi1EE10enterListsEv
