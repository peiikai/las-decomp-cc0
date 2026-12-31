// The accessor of the object manager (see lib/manager.cpp) for ends of nodes that stand in a clean-up. It has a name of its own because of its run counts:
// with the count of the other one these very rare blocks fall below the smallest frequency the compiler can hold, and it lays them out differently.
#include "lib/actor.h"

struct ManagerHolder {                           // as in lib/manager.cpp
    ObjectManager* mObject;
    void (*mDestroy)(ObjectManager*);
    void set(ObjectManager* made) noexcept {
        ObjectManager* old = mObject;
        mObject = made;
        if (old) mDestroy(old);
    }
};
ObjectManager& nodeManager() {
    ManagerHolder& holder = reinterpret_cast<ManagerHolder&>(ObjectManager::sInstance);
    if (!holder.mObject) {
        holder.set(new ObjectManager);
        holder.mDestroy = ObjectManager::destroy;
    }
    return *holder.mObject;
}
