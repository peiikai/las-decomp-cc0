// The next number of the game's random number generator, and the start of a timer; both are always put in at the place of the call. Names are guesses.
#pragma once
#include "util/Random.h"
inline __attribute__((always_inline)) unsigned randomNext() { return gRandom.next(); }
struct FrameTimer {
    float mStep;                                 // 0x0: one frame as a part of the whole
    short mFrame, mFrames;                       // 0x4, 0x6
    void start(short frames) { mFrames = frames; mStep = frames != 0 ? 1.0f / frames : 0.0f; mFrame = 0; }
};
inline __attribute__((always_inline)) void timerStart(void* timer, short frames) { static_cast<FrameTimer*>(timer)->start(frames); }
