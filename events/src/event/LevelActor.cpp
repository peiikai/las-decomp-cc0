// flags: -g
// What the level file says about an object.
#include "event/EventActor.h"

namespace event {

// 0x00760c0 _ZNK5event10LevelActor11targetLevelEv
ore::StringView LevelActor::targetLevel() const { return text(mArguments[0]); }
// 0x0076150 _ZNK5event10LevelActor13targetLocatorEv
ore::StringView LevelActor::targetLocator() const { return text(mArguments[1]); }

}  // namespace event
