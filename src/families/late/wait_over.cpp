// Does the work of this thread until something is over. Names are guesses.
// build: lto
#include "engine/WorkQueue.h"
#include "actor/std.h"
#include "ui/After.h"
#define USED __attribute__((used))
namespace overs {
template <int N> struct Tag {};
template <int N> inline void workOn(engine::WorkQueue& queue) { while (queue.runOne()) {} }
template <int N> inline int tellAt(const std::shared_ptr<typename After<Tag<N>>::Ending>& w, const typename After<Tag<N>>::Next& f) { return w->ended().mListeners->add(f); }
struct Wake55 { void operator()(Tag<55>) const; };
// family 0x0de9c90 _ZN5overs8waitOverERKNSt3__110shared_ptrIN5AfterINS_3TagILi55EEEE6EndingEEE
USED void waitOver(const std::shared_ptr<After<Tag<55>>::Ending>& w) {
    if (!w || w->isOver()) {
        workOn<55>(engine::WorkQueue::current());
        return;
    }
    if (tellAt<55>(w, Wake55())) {
        do {
            engine::WorkQueue& queue = engine::WorkQueue::current();
            queue.wait();
            workOn<55>(queue);
        } while (!w->isOver());
    } else {
        workOn<55>(engine::WorkQueue::current());
    }
}
USED void otherWait() { engine::WorkQueue::current().wait(); }
}
