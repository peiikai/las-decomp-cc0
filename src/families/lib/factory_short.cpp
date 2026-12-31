// The factory of factory_named.cpp for names of eight letters, with everything inlined.
// build: lto
#define CREATE_APART
#define MAKE_APART
#include "lib/factory_named.h"
namespace per { extern const char cShortName[9], cOtherShortName[9]; }     // each creator has its own, like "NpcMoosh"

__attribute__((used)) std::shared_ptr<Object> createShort(const std::shared_ptr<World>& world, const per::Param* param) {
    auto& factory = Factory<per::Npc>::instance();
    return factory.createWith(param, world, Name(per::nameOf(param).name), per::cShortName);
}
__attribute__((used)) std::shared_ptr<Object> createOtherShort(const std::shared_ptr<World>& world, const per::Param* param) {
    auto& factory = Factory<per::Npc>::instance();
    return factory.createWith(param, world, Name(per::nameOf(param).name), per::cOtherShortName);
}
// family 0x0a01c70 _ZN7FactoryIN3per3NpcEE10createWithIJRA9_KcEEENSt3__110shared_ptrIS1_EERKPKNS0_5ParamERKNS8_I5WorldEERK4NameDpOT_
// family 0x0a01b30 _Z11createShortRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
