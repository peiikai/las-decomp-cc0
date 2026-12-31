// build: lto
// An object together with the lock that has to be held while it is used. Names are guesses.
#include <memory>
#include <mutex>
#define KEEP __attribute__((used))

namespace per {
struct Resource;
struct LockedObject {
    virtual ~LockedObject() {}
    std::unique_lock<std::recursive_mutex> mLock;    // 0x08
    std::shared_ptr<Resource> mObject;               // 0x18
};
KEEP void construct(void* p) { new (p) LockedObject; }
}
// family 0x00f7800 _ZN3per12LockedObjectD2Ev
// family 0x00f7880 _ZN3per12LockedObjectD0Ev
