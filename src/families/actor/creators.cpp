// Creates one kind of object and adds it to a world, like factory_inline.cpp, for classes with a single creator: the factory,
// make_shared and the constructor of the class all end up in one function.
// build: lto
#include "actor/Creator.h"

namespace per {
struct Target;
template <int N, int Traits> struct Plain : Resident<> {
    Plain(const LevelArg& arg) : Resident<>(arg) { mTraits |= Traits; }
    ~Plain() override;
    std::shared_ptr<Target> mTarget;                            // 0x2a8
};
}

template std::shared_ptr<Object> createOnly<per::Plain<1, 0x801>>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createOnly<per::Plain<2, 0x1000>>(const std::shared_ptr<World>&, const per::Param*);
// family 0x0a05ea0 _Z10createOnlyIN3per5PlainILi1ELi2049EEEENSt3__110shared_ptrI6ObjectEERKNS4_I5WorldEEPKNS0_5ParamE
// family 0x0ac60f0 _Z10createOnlyIN3per5PlainILi2ELi4096EEEENSt3__110shared_ptrI6ObjectEERKNS4_I5WorldEEPKNS0_5ParamE
