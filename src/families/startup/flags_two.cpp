#include "actor/StartupFlags.h"
#include "actor/StartupObjects.h"
static per::Deleted sFirst, sSecond;
__attribute__((used)) void* use() { return &sFirst; }
__attribute__((used)) void* use2() { return &sSecond; }
// family 0x0000880 _GLOBAL__sub_I_flags_two.cpp
