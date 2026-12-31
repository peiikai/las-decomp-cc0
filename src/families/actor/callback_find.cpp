// Playing a named event, in the classes where more than one function does so.
// build: lto
// level: O3 (as in component/callbacks.cpp; the find function gets the parts of its arguments one by one, which clang 7 does only at -O3)
#define PLAY_ATTRIBUTE __attribute__((used))
#define PLAY_NAMED playNamed
#define EVENT_STEP EventStep
#include "actor/EventStep.h"
// family 0x015d2f0 _ZN3perL4findERK12CallbackListINSt3__18functionIFvvEEEERK4Name
// family 0x015d570 _ZN3per5Event9playNamedERK4Namei
// family 0x015cd20 _ZN3per9EventStep5beginEv
