// build: lto
// Hands a shared pointer on to a receiver that may be gone. Names are guesses.
#include <memory>
#define KEEP __attribute__((used))

namespace per {
struct Sent { virtual ~Sent(); };
struct Receiver { virtual ~Receiver(); virtual void accept(std::shared_ptr<Sent> value); virtual void refuse(std::shared_ptr<Sent> value); };   // 0x10, 0x18
template <int AT, int GAP> struct Sender {
    char _0[AT];
    std::shared_ptr<Sent> mValue;                // AT
    char _10[GAP];
    std::weak_ptr<Receiver> mReceiver;           // AT + 0x10 + GAP
    KEEP void accept() const { if (auto r = mReceiver.lock()) r->accept(mValue); }
    KEEP void refuse() const { if (auto r = mReceiver.lock()) r->refuse(mValue); }
};
template struct Sender<0x70, 0>;
template struct Sender<0x148, 8>;
template struct Sender<0x148, 0>;
}
// family 0x104c1f0 _ZNK3per6SenderILi112ELi0EE6acceptEv
// family 0x104c360 _ZNK3per6SenderILi112ELi0EE6refuseEv
// family 0x1050de0 _ZNK3per6SenderILi328ELi8EE6refuseEv
// family 0x105b160 _ZNK3per6SenderILi328ELi0EE6refuseEv
