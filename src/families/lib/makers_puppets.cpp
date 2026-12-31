// build: lto puppet.cpp manager.cpp base_object.cpp
// flags: -g
// Functions that make a puppet (lib/puppet.h) and hand it out as a shared pointer, as in makers.cpp. The constructor only reads its arguments, and the compiler has to see that.
// Names are guesses.
#include "lib/puppet.h"

#define KEEP __attribute__((used))

namespace per {
typedef const Behavior::Place& Where;
struct NameOrNone : NameRef { NameOrNone(const char* t) { text = t; length = t ? strlen(t) : 0; } };
NameRef nameOf(const char* text) { return {text, strlen(text)}; }

std::shared_ptr<Puppet> makeBelonging(Where place, const char* model, const std::shared_ptr<Stage>& stage, const std::shared_ptr<User>& user) { return std::shared_ptr<Puppet>(new Puppet(place, NameOrNone(model), NameRef{nullptr, 0}, stage, std::shared_ptr<User>(user))); }     // 0x678820
std::shared_ptr<Puppet> makeShiningTile(Where place, const std::shared_ptr<Stage>& stage) { return std::shared_ptr<Puppet>(new Puppet(place, nameOf("ShiningTile"), NameRef{nullptr, 0}, stage, std::shared_ptr<Visitor>())); }     // 0xc5c660

// Only here so that the makers are called.
template <int N> KEEP __attribute__((minsize)) void callers(void** p, Where place, const char* text, const std::shared_ptr<Stage>& stage, const std::shared_ptr<User>& user) {
    new (p) auto(makeBelonging(place, text, stage, user)); new (p) auto(makeShiningTile(place, stage));
}
template void callers<0>(void**, Where, const char*, const std::shared_ptr<Stage>&, const std::shared_ptr<User>&);
template void callers<1>(void**, Where, const char*, const std::shared_ptr<Stage>&, const std::shared_ptr<User>&);
}
// family 0x0678820 _ZN3per13makeBelongingERKN8Behavior5PlaceEPKcRKNSt3__110shared_ptrINS_5StageEEERKNS7_INS_4UserEEE
// family 0x0c5c660 _ZN3per15makeShiningTileERKN8Behavior5PlaceERKNSt3__110shared_ptrINS_5StageEEE
