// The area object that starts an event makes its part, the one of the "Npc" kind (npc_parts.cpp), when it is set up. Names are guesses.
// build: lto
#include "actor/Part.h"

namespace per {
template <int N> struct BasePart : PartOf<N> {
    BasePart(const NodeArg<ParentOf<N>>& arg, __attribute__((noescape)) const View& name, __attribute__((noescape)) const View& other);         // 0x0943e90
    virtual ~BasePart();                         // 0x0944b50
    char _88[0x2e0 - 0x88];
};
template <int N> struct AreaPart : BasePart<N> {                        // vtable 0x1c233e8
    AreaPart(const NodeArg<ParentOf<N>>& arg) : BasePart<N>(arg, "TagAreaEventTrigger", View(nullptr, 0)) {}
    ~AreaPart() {}
    // This manager takes the shared_ptr by reference, the ones of the parts put in front take it by value.
    __attribute__((noinline)) static void enterNew(typename BasePart<N>::Manager& m, const std::shared_ptr<EntryOf<N, Node>>& o) { BasePart<N>::count(m); BasePart<N>::enterObject(m, o.get()); }
};
template <class T> struct Area : Node { void setUp(); };
template <class T> __attribute__((used)) void Area<T>::setUp() { appendPart<T>(this, Name("Npc", 3)); }
// family 0x0e0eb10 _ZN3per4AreaINS_8AreaPartILi141EEEE5setUpEv
template void Area<AreaPart<141>>::setUp();
}
