// Creating a part of an object and appending it: classes whose constructor is a function of its own. Names are guesses.
// build: lto
#include "actor/Part.h"

namespace per {
struct Setup;                                    // what some constructors get besides the name, not known
template <int N, int cSize> struct alignas(16) MadePart : PartOf<N> {
    MadePart(const NodeArg<ParentOf<N>>& arg);
    MadePart(const NodeArg<ParentOf<N>>& arg, const Setup& setup);
    virtual ~MadePart();
    char _88[cSize - 0x88];
};
template <class T, class... A> __attribute__((noinline)) std::shared_ptr<T> makePart(Node* parent, const Name& name, const A&... a) { return appendPart<T>(parent, name, a...); }
// Some caller; the function is called from two places so that it is not inlined.
template <class T, class... A> __attribute__((used)) void useMakePart(Node* parent, const Name& name, const A&... a) { makePart<T>(parent, name, a...); makePart<T>(parent, name, a...); }

// family 0x0169080 _ZN3per8makePartINS_8MadePartILi1ELi784EEEJNS_5SetupEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
template void useMakePart<MadePart<1, 0x310>>(Node*, const Name&, const Setup&);
// family 0x03d9390 _ZN3per8makePartINS_8MadePartILi2ELi704EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
template void useMakePart<MadePart<2, 0x2c0>>(Node*, const Name&);
// family 0x0602f70 _ZN3per8makePartINS_8MadePartILi3ELi672EEEJEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
template void useMakePart<MadePart<3, 0x2a0>>(Node*, const Name&);
// OPEN: 0x0b11630 _ZN3per8makePartINS_8MadePartILi4ELi752EEEJNS_5SetupEEEENSt3__110shared_ptrIT_EEP4NodeRK4NameDpRKT0_
template void useMakePart<MadePart<4, 0x2f0>>(Node*, const Name&, const Setup&);
}
