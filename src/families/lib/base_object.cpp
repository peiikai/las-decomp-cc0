// The constructor of the common base of engine objects (lib/behavior.h). Its own file: the others only see it at link time. Names are guesses.
#include "lib/behavior.h"

BaseObject::BaseObject(const Place& place) : mFlags(5) {
    mName.assign(place.name);
    setActive(place.active);
}
int BaseObject::getListPriority() const noexcept { return 0; }       // 0x3dfb0, the same code as many others

