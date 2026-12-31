#include "game/ActorFactory.h"

// Names are ours.

// 0x0fae3a0 _ZN13ObjectManager5startENSt3__110shared_ptrI11SceneObjectEE
void ObjectManager::start(std::shared_ptr<SceneObject> object) {
    ++mStarted;
    int priority = object->priority();
    const std::shared_ptr<SceneObject>& ref = object;
    mStart.insert(object.get(), [this, ref]() -> std::unique_ptr<Task> { // functor 0x1c31618
        mStart.remove(ref.get());
        SceneObject* o = ref.get();
        if (!(o->mFlags & (SceneObject::FLAG_READY | SceneObject::FLAG_REMOVED))) {
            o->onReady();
            o->mFlags |= SceneObject::FLAG_READY;
            if (o->isActive()) o->activeChanged();
        }
        return nullptr;
    }, priority);
}

// 0x0fab540 _ZN13ObjectManager7startedERKNSt3__110shared_ptrI11SceneObjectEE
void ObjectManager::started(const std::shared_ptr<SceneObject>& object) {
    instance().start(object);
}
