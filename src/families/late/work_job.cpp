// A job that remembers the queue of the thread that made it. Names are guesses.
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
struct Flags54 { bool a = true, b = false, c = false; void* p; };
struct Ran54 {                                                      // guess: flags that are also used as one word
    Ran54() : mAll(1) { for (char& x : mRest) x = 0; }
    union { size_t mAll; struct { bool mFirst; char mRest[7]; }; };
};
struct Job54 {                                                       // guess: a job that belongs to the thread that made it
    USED Job54() : mQueue(&engine::WorkQueue::current()), _10(nullptr), _28(nullptr), _30(nullptr), _38() { new (&_18) Flags54(); }      // the flags are set last
    virtual ~Job54(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    engine::WorkQueue* mQueue;
    void* _10;
    Flags54 _18;
    void* _28; void* _30;
    Ran54 _38;
};
// family 0x1048c20 _ZN5works5Job54C2Ev
USED void useJob54(void* p) { new (p) Job54; }
}
