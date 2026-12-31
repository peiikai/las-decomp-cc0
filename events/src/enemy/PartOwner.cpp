// From a part of an enemy to the actor that it belongs to. Names are guesses.
#include "enemy/EnemyParts.h"
#include "event/EventActor.h"

// What keeps the part (an attack, a guess).
struct PartHolder {
    std::weak_ptr<SceneObject> part() const { return mPart; }
    char _000[0x438];
    std::weak_ptr<SceneObject> mPart;  // 0x438
};

// The object that a part hangs on: the weak pointer at 0x48, which SceneObject has no name for yet.
struct PartParent {
    std::shared_ptr<SceneObject> lock() const { return mParent.lock(); }
    char _00[0x48];
    std::weak_ptr<SceneObject> mParent;  // 0x48
};

// 0x0825f10 _Z6partOfPK10PartHolder
std::shared_ptr<Type_1cab328> partOf(const PartHolder* holder) { return pointerCast<Type_1cab328>(holder->part().lock()); }

// 0x0825cd0 _Z7ownerOfPK10PartHolder
std::shared_ptr<event::LevelObject> ownerOf(const PartHolder* holder) {
    if (holder != nullptr) {
        std::shared_ptr<Type_1cab328> part = partOf(holder);
        if (part) return pointerCast<event::LevelObject>(reinterpret_cast<const PartParent*>(part.get())->lock());
    }
    return nullptr;
}
