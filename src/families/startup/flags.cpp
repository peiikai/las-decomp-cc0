// The start-up function of a source file that includes StartupFlags.h and owns one object that is deleted at the end.
#include "actor/StartupFlags.h"

namespace per {
struct Owned;
struct Owner {
    constexpr Owner() : mObject(nullptr) {}
    ~Owner();           // deletes the object; one version for each kind of object, see owner.cpp
    Owned* mObject;
};
static Owner sOwner;
__attribute__((used)) Owner* owner() { return &sOwner; }
}
// family 0x00005e0 _GLOBAL__sub_I_flags.cpp
