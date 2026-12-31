// build: lto ../lib/types.cpp
// Two lists of calls (include/engine/CallList.h, late/call_lists.cpp) that are made one after the other. Names are guesses.
#include "engine/CallList.h"

struct TwoCalls {
    void run();
    void ended();
    void* _0; char mFirst[0x5d0]; char mSecond[0x100]; bool mRuns;
};
void runList(void* list);                                            // 0xfacb80
// family 0x0fae1b0 _ZN8TwoCalls3runEv
__attribute__((used)) void TwoCalls::run() {
    runList(mFirst); mRuns = true; engine::ScopeExit atEnd([this] { ended(); }); runList(mSecond);
}
