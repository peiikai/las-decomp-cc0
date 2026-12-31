// The steps of a state (Actor::mSteps in lib/actor.h), for lifted functions.
#pragma once

// The highest step that is still open, 0 if there is none.
inline __attribute__((always_inline)) unsigned char topStep(unsigned short steps) {
    unsigned char top = 0;
    for (int i = 11; i > 0; --i)
        if (steps & 1 << i) { top = i; break; }
    return top;
}
