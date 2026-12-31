// Things that can be waited for: they own the signal for their end and are made as shared pointers. Names are guesses.
// build: lto
#include <memory>
#include "engine/Signal.h"

namespace per {
struct Outcome;                                                            // what the functions of the signal get, type not known
struct EndSignal : engine::Signal<void(Outcome*)> {                      // has a table of its own
    EndSignal() : Signal(cMode_Once) {}
    ~EndSignal() override {}
};
struct Endable {
    virtual ~Endable() {}
    EndSignal mEnded;                                                    // 0x08
};
template <int N> struct Work : Endable {
    int mState;                                                          // 0x60
    Work() : mState(0) {}
    ~Work() override {}
};
template <int N> __attribute__((noinline)) std::shared_ptr<Work<N>> makeWork() { return std::make_shared<Work<N>>(); }
__attribute__((used)) void useWork(std::shared_ptr<Endable>& p) { p = makeWork<1>(); p = makeWork<1>(); }
}
// family 0x085b930 _ZN3per8makeWorkILi1EEENSt3__110shared_ptrINS_4WorkIXT_EEEEEv
// family 0x085bb00 _ZNSt3__120__shared_ptr_emplaceIN3per4WorkILi1EEENS_9allocatorIS3_EEED2Ev
