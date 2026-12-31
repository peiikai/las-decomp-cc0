// Creates a component with the constructor that is only told its place (NodeArg), once for each object size in the game.
// build: lto
#include "actor/std.h"
#include "actor/Component.h"

namespace per {
template <size_t SIZE> struct Sized : Class { Sized(const NodeArg<Parent>&); char _more[SIZE - sizeof(Class)]; };

// family 0x063fda0 _ZN3per4makeILm336EEENSt3__110shared_ptrINS_5ClassEEERK7NodeArgINS_6ParentEE
// family 0x0a66f00 _ZN3per4makeILm352EEENSt3__110shared_ptrINS_5ClassEEERK7NodeArgINS_6ParentEE
// family 0x096bd70 _ZN3per4makeILm736EEENSt3__110shared_ptrINS_5ClassEEERK7NodeArgINS_6ParentEE
// family 0x09b88e0 _ZN3per4makeILm752EEENSt3__110shared_ptrINS_5ClassEEERK7NodeArgINS_6ParentEE
// family 0x0983470 _ZN3per4makeILm768EEENSt3__110shared_ptrINS_5ClassEEERK7NodeArgINS_6ParentEE
// family 0x0a1c970 _ZN3per4makeILm784EEENSt3__110shared_ptrINS_5ClassEEERK7NodeArgINS_6ParentEE
// family 0x098c520 _ZN3per4makeILm800EEENSt3__110shared_ptrINS_5ClassEEERK7NodeArgINS_6ParentEE
// family 0x0a49fd0 _ZN3per4makeILm816EEENSt3__110shared_ptrINS_5ClassEEERK7NodeArgINS_6ParentEE
// family 0x0a71740 _ZN3per4makeILm832EEENSt3__110shared_ptrINS_5ClassEEERK7NodeArgINS_6ParentEE
// family 0x08a2800 _ZN3per4makeILm1152EEENSt3__110shared_ptrINS_5ClassEEERK7NodeArgINS_6ParentEE
// family 0x0d474a0 _ZN3per4makeILm1312EEENSt3__110shared_ptrINS_5ClassEEERK7NodeArgINS_6ParentEE
template <size_t SIZE> __attribute__((noinline)) std::shared_ptr<Class> make(const NodeArg<Parent>& node) { return std::shared_ptr<Class>(static_cast<Class*>(new Sized<SIZE>(node))); }

template <size_t... SIZES> void makeAll(const NodeArg<Parent>& node) { std::shared_ptr<Class> all[] = {make<SIZES>(node)..., make<SIZES>(node)...}; }
__attribute__((used)) void makeAll(const NodeArg<Parent>& node) {
    makeAll<0x150, 0x160, 0x2e0, 0x2f0, 0x300, 0x310, 0x320, 0x330, 0x340, 0x480, 0x520>(node);
}
}
