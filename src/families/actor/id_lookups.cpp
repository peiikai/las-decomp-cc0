// Things found by a number, in an owner that may be gone. Names are guesses.
// build: lto
#include "actor/std.h"
#define FOUR(n) virtual void a##n(); virtual void b##n(); virtual void c##n(); virtual void d##n();

namespace per {
struct Message {                                                         // goes to several receivers
    FOUR(0) virtual void a1(); virtual void b1(); virtual void c1();
    virtual unsigned receiver(int i) const;                              // 0x38
    virtual size_t receivers() const;                                    // 0x40
};
struct Located {
    FOUR(0) virtual void a1(); virtual void b1();
    virtual void receive(const Message& m);                              // 0x30
    char _8[0x301 - 8];
    bool mActive;                                                        // 0x301
};
struct Receivers {
    FOUR(0) FOUR(1) FOUR(2)
    virtual std::weak_ptr<Located> find(unsigned id) const;             // 0x60
};
template <int N> struct Sender {
    void* _0;
    Receivers* mReceivers;
    __attribute__((used)) void send(const Message& m) {
        for (size_t i = 0; m.receivers() > i; i++) {
            auto r = mReceivers->find(m.receiver(i)).lock();
            if (r && r->mActive) r->receive(m);
        }
    }
};
template struct Sender<0>;
}
// family 0x10100e0 _ZN3per6SenderILi0EE4sendERKNS_7MessageE
