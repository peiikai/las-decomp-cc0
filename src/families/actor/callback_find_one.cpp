// Playing a named event, in the classes where only EventStep does so, always in mode 3.
// build: lto
// level: O3 (as in component/callbacks.cpp; the find function gets the parts of its arguments one by one, which clang 7 does only at -O3)
#define PLAY_ATTRIBUTE __attribute__((noinline))
#define PLAY_NAMED playNamedOnce
#define EVENT_STEP LoneEventStep
#include "actor/EventStep.h"
// family 0x01f6a40 _ZN3per5Event13playNamedOnceERK4Namei
// family 0x01f61a0 _ZN3per13LoneEventStep5beginEv
