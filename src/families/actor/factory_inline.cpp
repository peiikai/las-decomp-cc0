// Creates one kind of object and adds it to a world, like factory.cpp, for classes where the pointer's destructor is inlined.
// build: lto
#include "actor/World.h"

namespace per {
template <class T> __attribute__((noinline)) std::shared_ptr<T> make(const Param* param, const NodeArg<World>& node) {        // 0x005a2b0
    CreateArg arg{node, Settings(param)};
    return std::make_shared<T>(arg);
}
}

// The same code at 119 addresses; each number stands for the ones that call one version of create.
template <int N> __attribute__((used)) std::shared_ptr<Object> createMade(const std::shared_ptr<World>& world, const per::Param* param) {
    auto& factory = Factory<per::Made<N>>::instance();
    return factory.create(param, world, Name(per::nameOf(param).name));
}
template std::shared_ptr<Object> createMade<1>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createMade<2>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createMade<3>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createMade<4>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createMade<5>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createMade<6>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createMade<7>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createMade<8>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createMade<9>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createMade<10>(const std::shared_ptr<World>&, const per::Param*);
template std::shared_ptr<Object> createMade<11>(const std::shared_ptr<World>&, const per::Param*);

// family 0x0059e00 _ZN7FactoryIN3per4MadeILi1EEEE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x0991140 _ZN7FactoryIN3per4MadeILi2EEEE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x00c4860 _ZN7FactoryIN3per4MadeILi3EEEE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x09fe770 _ZN7FactoryIN3per4MadeILi4EEEE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x0080270 _ZN7FactoryIN3per4MadeILi5EEEE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x0a7a4d0 _ZN7FactoryIN3per4MadeILi6EEEE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x0b23410 _ZN7FactoryIN3per4MadeILi7EEEE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name
// family 0x0043a60 _Z10createMadeILi1EENSt3__110shared_ptrI6ObjectEERKNS1_I5WorldEEPKN3per5ParamE
// family 0x0043a60 _Z10createMadeILi2EENSt3__110shared_ptrI6ObjectEERKNS1_I5WorldEEPKN3per5ParamE
// family 0x0043a60 _Z10createMadeILi3EENSt3__110shared_ptrI6ObjectEERKNS1_I5WorldEEPKN3per5ParamE
// family 0x0043a60 _Z10createMadeILi4EENSt3__110shared_ptrI6ObjectEERKNS1_I5WorldEEPKN3per5ParamE
// family 0x0043a60 _Z10createMadeILi5EENSt3__110shared_ptrI6ObjectEERKNS1_I5WorldEEPKN3per5ParamE
// family 0x0043a60 _Z10createMadeILi6EENSt3__110shared_ptrI6ObjectEERKNS1_I5WorldEEPKN3per5ParamE
// family 0x0043a60 _Z10createMadeILi7EENSt3__110shared_ptrI6ObjectEERKNS1_I5WorldEEPKN3per5ParamE
