// The player's shared pointer as its manager hands it out: a value that the caller gets in memory, from a function of another source file.
// For lifted functions, which count the owner themselves. Names are guesses; the class is in actor/PlayerManager.h.
#pragma once
struct HeldPlayer {
    void* mObject; void* mOwner;
    HeldPlayer(void* object, void* owner) : mObject(object), mOwner(owner) {}
    HeldPlayer(const HeldPlayer& o) : mObject(o.mObject), mOwner(o.mOwner) {}
};
HeldPlayer heldPlayer(const void* manager);
