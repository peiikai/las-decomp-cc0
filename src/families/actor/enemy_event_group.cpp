// build: lto ../lib/types.cpp
// Whether a boss event concerns the player. The same code as in lib/linked.cpp, here for the class of the other enemy files; in a file of its
// own because the game calls isActorAlive here and does not inline it.
#include "actor/std.h"
namespace std { inline namespace __1 {}}
#include "actor/Event.h"
#include "actor/PlayerManager.h"

namespace per {
inline int groupOf(const ::Actor& a) { return *(const int*)((const char*)&a + 0xb0); }                              // as in lib/linked.cpp
// family 0x015d730 _ZNK3per5Event15isInPlayerGroupEv
__attribute__((used)) bool Event::isInPlayerGroup() const {
    if (!isActorAlive()) return false;
    auto player = PlayerManager::instance().player();
    if (player && (groupOf(*mActor) == -1 || groupOf(*mActor) == groupOf(*player))) return true;
    return false;
}
}
