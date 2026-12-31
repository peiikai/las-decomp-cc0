#include "game/SceneObject.h"

// Names are ours.

// 0x001f970 _ZNK15DerivedTypeInfoI11SceneObjectE9isDerivedEPK8TypeInfo
// 0x003dfb0 _ZNK11SceneObject8priorityEv
// 0x003df40 _ZN11SceneObjectD2Ev
// 0x00379a0 _ZN11SceneObject13activeChangedEv
// 0x0fabb20 _ZN11SceneObjectD0Ev
// 0x0fabf60 _ZNK11SceneObject6isTypeEPK8TypeInfo
// 0x0fabfe0 _ZNK11SceneObject8typeInfoEv

SceneObject::SceneObject() {}

// 0x0fabb30 _ZN11SceneObject6removeEb
void SceneObject::remove(bool now) {
    if (mFlags & FLAG_REMOVED) return;
    bool active = isActive();
    mFlags |= FLAG_REMOVED;
    if (active) activeChanged();
    if (!now) {
        // Finished at the end of the frame.
        ObjectManager& manager = ObjectManager::instance();
        const std::shared_ptr<SceneObject> self = shared_from_this();
        int order = self->priority();
        manager.mFinish.insert(self.get(), [&manager, self]() -> std::unique_ptr<Task> { // functor 0x1c31660
            manager.mFinish.remove(self.get());
            self->finish();
            return nullptr;
        }, order);
    }
    onRemove();
}

inline void ObjectManager::forget(SceneObject* object) {
    mStart.remove(object);
    mUpdate.remove(object);
    mUpdate2.remove(object);
    mList3.remove(object);
    mList4.remove(object);
    mList5.remove(object);
}

// 0x0fabe00 _ZN11SceneObject10leaveListsEv
void SceneObject::leaveLists() noexcept {
    bool active = isActive();
    ObjectManager::instance().forget(this);
    mFlags |= FLAG_FINISHED;
    if (active) activeChanged();
    onFinish();
}

// 0x0fac040 _ZN11SceneObject6removeEv
void SceneObject::remove() {
    if (ObjectManager::instance().mClosing) finish();
    else remove(false);
}
