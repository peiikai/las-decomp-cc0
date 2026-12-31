// The accessor of the object manager as a function of its own: files that only see the declaration get its body at link time (see
// object_end.cpp). It was never seen without a manager, so nothing says that there is none to delete. Names are guesses.
#include "lib/actor.h"

struct ManagerHolder {                           // what std::unique_ptr<ObjectManager, void (*)(ObjectManager*)> consists of
    ObjectManager* mObject;
    void (*mDestroy)(ObjectManager*);
    void set(ObjectManager* made) noexcept {
        ObjectManager* old = mObject;
        mObject = made;
        if (old) mDestroy(old);
    }
};

ObjectManager& objectManager() {
    ManagerHolder& holder = reinterpret_cast<ManagerHolder&>(ObjectManager::sInstance);
    if (!holder.mObject) {
        holder.set(new ObjectManager);
        holder.mDestroy = ObjectManager::destroy;
    }
    return *holder.mObject;
}
