// Which objects a part of an enemy looks for. Names are guesses.
#include "event/EventActor.h"
#include "game/SceneObject.h"
#include <functional>

// 0x07d8490 _ZNSt3__110__function6__funcIZ10kindFiltervE3$_0NS_9allocatorIS2_EEFbRKNS_10shared_ptrI11SceneObjectEEEEclES9_
std::function<bool(const std::shared_ptr<SceneObject>&)> kindFilter() {
    return [](const std::shared_ptr<SceneObject>& object) {
        std::shared_ptr<event::LevelObject> actor = pointerCast<event::LevelObject>(object);
        return actor && (actor->mKind == 0x185 || actor->mKind == 0x186);
    };
}
