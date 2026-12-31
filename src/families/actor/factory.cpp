// Creates one kind of object and adds it to a world.
// build: lto
#include "actor/World.h"

namespace std { inline namespace __1 {
template <> __attribute__((noinline)) inline shared_ptr<per::Class>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }   // kept as a function
}}

namespace per {
template <> __attribute__((noinline)) inline std::shared_ptr<Class> make<Class>(const Param* param, const NodeArg<World>& node) {       // 0x0031060
    CreateArg arg{node, Settings(param)};
    return std::make_shared<Class>(arg);
}
}
// family 0x0030bd0 _ZN7FactoryIN3per5ClassEE6createERKPKNS0_5ParamERKNSt3__110shared_ptrI5WorldEERK4Name

// family 0x0030a80 _Z11createClassRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
__attribute__((used)) std::shared_ptr<Object> createClass(const std::shared_ptr<World>& world, const per::Param* param) {
    auto& factory = Factory<per::Class>::instance();
    return factory.create(param, world, Name(per::nameOf(param).name));
}
