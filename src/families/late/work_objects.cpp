// Runs all objects once and then does the work of this thread. Names are guesses.
// build: lto ../lib/types.cpp
#include <atomic>
#include "actor/std.h"
#include "engine/WorkQueue.h"
#include "engine/Signal.h"
#include "ui/After.h"
#include "ui/WorkHere.h"
#define USED __attribute__((used))
// ---- one number for each function
namespace works {
// family 0x0018930 _ZN5works8runAll51Ev
USED void runAll51() {
    Objects<51>::instance().run();
    workOn<51>(engine::WorkQueue::current());
}
}
