// Starts one of an actor's parts on something that is shared, and a timer with it. Names are guesses.
// build: lto
#include <memory>
#include "util/Random.h"

namespace per {
struct Clip;
struct Channel {
#define FOUR(n) virtual void a##n(); virtual void b##n(); virtual void c##n(); virtual void d##n();
    FOUR(0) FOUR(1) FOUR(2) FOUR(3) virtual void a4();
    virtual void play(std::shared_ptr<Clip> clip, float blend, float time);     // 0x88
};
struct Timer {
    float mStep;                                 // 0x0: one frame of the whole
    short mFrame, mFrames;                       // 0x4, 0x6
    void start(short frames) { mStep = 1.0f / frames; mFrame = 0; mFrames = frames; }
};
inline int between(int least, int most) { return least + (int)((uint64_t)gRandom.next() * (most - least) >> 32); }
// The numbers are the clip's offset and the shortest and longest time in frames (the same in all four copies).
template <int CLIP, int SHORTEST, int LONGEST> struct Waiter {
    template <class T> T& at(int offset) { return *(T*)((char*)this + offset); }
    __attribute__((used)) void start() {
        at<Channel*>(0x1000)->play(at<std::shared_ptr<Clip>>(CLIP), 0.1f, 0);
        at<float>(0x15e4) = 0;
        at<float>(0x15e8) = 0.25f;
        at<Timer>(0x15a0).start(between(SHORTEST, LONGEST));
    }
};
template struct Waiter<0x1110, 90, 90>;
template struct Waiter<0x10a0, 30, 30>;
template struct Waiter<0x10c0, 90, 90>;
template struct Waiter<0x10c0, 30, 30>;
// One of several clips, by its number. The number is where the channel is; the clips follow it.
template <int CHANNEL> struct Chooser {
    char _0[CHANNEL];
    std::shared_ptr<Channel> mChannel;
    std::shared_ptr<Clip> mClips[8];                                    // how many is not known
    __attribute__((used)) void start(unsigned char which, float blend) noexcept {
        if (mClips[which]) mChannel->play(mClips[which], blend, 0);
    }
};
template struct Chooser<0x1020>;
template struct Chooser<0x1058>;
template struct Chooser<0x1060>;
template struct Chooser<0x1018>;
template struct Chooser<0x1010>;
// The numbers are member offsets and the length in frames.
template <int CHANNEL, int CLIP, int TIMER, int FRAMES> struct Starter {
    template <class T> T& at(int offset) { return *(T*)((char*)this + offset); }
    __attribute__((used)) void start() {
        at<Channel*>(CHANNEL)->play(at<std::shared_ptr<Clip>>(CLIP), 0.1f, 0);
        at<Timer>(TIMER).start(FRAMES);
    }
};
template struct Starter<0x13e8, 0x1468, 0x13d0, 120>;
template struct Starter<0x1690, 0x16e0, 0x1900, 18>;
template struct Starter<0x1410, 0x1020, 0x1490, 60>;
template struct Starter<0x1228, 0x1268, 0x1210, 30>;
template struct Starter<0x1540, 0x1620, 0x1520, 30>;
}
// family 0x01cc5a0 _ZN3per7StarterILi5096ELi5224ELi5072ELi120EE5startEv
// family 0x021a040 _ZN3per7StarterILi5776ELi5856ELi6400ELi18EE5startEv
// family 0x0517f00 _ZN3per7StarterILi5136ELi4128ELi5264ELi60EE5startEv
// family 0x0592fc0 _ZN3per7StarterILi4648ELi4712ELi4624ELi30EE5startEv
// family 0x06aa5a0 _ZN3per7StarterILi5440ELi5664ELi5408ELi30EE5startEv
// family 0x038fa80 _ZN3per6WaiterILi4368ELi90ELi90EE5startEv
// family 0x03905f0 _ZN3per6WaiterILi4256ELi30ELi30EE5startEv
// family 0x0390860 _ZN3per6WaiterILi4288ELi90ELi90EE5startEv
// family 0x03910f0 _ZN3per6WaiterILi4288ELi30ELi30EE5startEv
// family 0x019dac0 _ZN3per7ChooserILi4128EE5startEhf
// family 0x0328520 _ZN3per7ChooserILi4184EE5startEhf
// family 0x0562f10 _ZN3per7ChooserILi4192EE5startEhf
// family 0x0613b70 _ZN3per7ChooserILi4120EE5startEhf
// family 0x07a8d10 _ZN3per7ChooserILi4112EE5startEhf
