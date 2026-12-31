// The work of this thread done at once, with run counts of its own for each function (N). Names are guesses.
#pragma once
#include "engine/WorkQueue.h"
namespace works {
template <int N> struct Objects {                                   // ObjectManager with run counts of its own, 0x6e0 bytes
    Objects();                                                      // 0x0fac140
    static void destroy(Objects* p);                                // 0x0facb00
    static Objects& instance() {
        if (!sInstance) {
            sInstance.reset(new Objects);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    void run();                                                     // 0x0fae1b0
    char _0[0x6e0];
    static std::unique_ptr<Objects, void (*)(Objects*)> sInstance;  // 0x1cc6d98
};
template <int N> inline void workOn(engine::WorkQueue& queue) { while (queue.runOne()) {} }
}
