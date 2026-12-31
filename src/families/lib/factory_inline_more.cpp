// Creates one kind of object and adds it to a world, like actor/factory_inline.cpp: three more versions of the same template.
// build: lto
#include "actor/World.h"

namespace per {
template <class T> __attribute__((noinline)) std::shared_ptr<T> make(const Param* param, const NodeArg<World>& node) {        // 0x005a2b0
    CreateArg arg{node, Settings(param)};
    return std::make_shared<T>(arg);
}
}

template <int N> __attribute__((used)) std::shared_ptr<Object> createMade(const std::shared_ptr<World>& world, const per::Param* param) {
    auto& factory = Factory<per::Made<N>>::instance();
    return factory.create(param, world, Name(per::nameOf(param).name));
}
template std::shared_ptr<Object> createMade<12>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createMade<13>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createMade<14>(const std::shared_ptr<World>&, const per::Param*);
// family 0x0bc74a0 _ZN7FactoryIN3per4MadeILi13EEEE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x0a869f0 _ZN7FactoryIN3per4MadeILi12EEEE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x0d83880 _ZN7FactoryIN3per4MadeILi14EEEE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x0bc7370 _Z10createMadeILi13EENSt3__110shared_ptrI6ObjectEERKNS1_I5WorldEEPKN3per5ParamE
// family 0x0a868c0 _Z10createMadeILi12EENSt3__110shared_ptrI6ObjectEERKNS1_I5WorldEEPKN3per5ParamE
// family 0x0d83750 _Z10createMadeILi14EENSt3__110shared_ptrI6ObjectEERKNS1_I5WorldEEPKN3per5ParamE
