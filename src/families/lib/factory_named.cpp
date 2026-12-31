// Creates one kind of object whose constructor also gets the name of its class: one C++ class serves several of them.
// build: lto
#include "lib/factory_named.h"
namespace per { extern const char cClassName[13], cOtherName[13]; }        // each creator has its own, like "NpcMadBatter"

__attribute__((used)) std::shared_ptr<Object> createNamed(const std::shared_ptr<World>& world, const per::Param* param) {
    auto& factory = Factory<per::Npc>::instance();
    return factory.createWith(param, world, Name(per::nameOf(param).name), per::cClassName);
}
__attribute__((used)) std::shared_ptr<Object> createOther(const std::shared_ptr<World>& world, const per::Param* param) {
    auto& factory = Factory<per::Npc>::instance();
    return factory.createWith(param, world, Name(per::nameOf(param).name), per::cOtherName);
}
// family 0x0a009d0 _Z11createNamedRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x0a00fd0 _ZN3per8makeWithINS_3NpcEJRA13_KcEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpOT0_
// family 0x0a00b10 _ZN7FactoryIN3per3NpcEE10createWithIJRA13_KcEEENSt3__110shared_ptrIS1_EERKPKNS0_5ParamERKNS8_I5WorldEERK4NameDpOT_
// family 0x0a01080 _ZNSt3__110shared_ptrIN3per3NpcEE11make_sharedIJRNS1_9PlacedArgERA13_KcEEES3_DpOT_
