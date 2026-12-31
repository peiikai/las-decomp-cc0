// A std::function whose lambda passes the object it is given on to a member function that does not look at it. Names are guesses.
// build: lto
#include <functional>
#include <memory>

struct Object;
namespace per {
struct Owner {
    void react();
    void onEvent(std::shared_ptr<Object>) { react(); }
    void listen() { mOnEvent = [this](std::shared_ptr<Object> object) { onEvent(object); }; }
    std::function<void(std::shared_ptr<Object>)> mOnEvent;
};
__attribute__((used)) void start(Owner* o) { o->listen(); }
}
// family 0x07d1f70 _ZNSt3__128__invoke_void_return_wrapperIvE6__callIJRZN3per5Owner6listenEvEUlNS_10shared_ptrI6ObjectEEE_S7_EEEvDpOT_
