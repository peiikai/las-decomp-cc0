// Set-up of the signboards. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/SetUpHere.h"
#define USED __attribute__((used))

namespace field {
template <int N> struct Shown : Any<N> { Shown(const NodeArg<Owner<N>>& node, const char* model); };      // its constructor stayed a function

struct Panels { static int sCount, sRead; };                        // 0x1cb9960 and 0x1cb9964, guess
}
// ---- one number for each function
namespace field {
struct Sign72 : Self<72> {
    std::shared_ptr<Shown<72>> mPart;                               // 0x2a8
    int mNumber;                                                    // 0x2b8
    void setUp();
};
// family 0x0c645f0 _ZN5field6Sign725setUpEv
USED void Sign72::setUp() {
    std::shared_ptr<Self<72>> self = selfOf<Self<72>>(weak_from());
    if (mOptions[1].isNumber()) {
        mNumber = mOptions[1].mValue;
        if (Panels::sCount <= 0) {
            Panels::sCount = 1;
            Panels::sRead = 0;
        } else {
            ++Panels::sCount;
        }
    }
    std::shared_ptr<Init<72>> init = addDeferredInit<72>(this, Name("DeferredInit", 12));
    if (mKind == 0xc3) mPart = addHere<72, Shown<72>>(this, Name("Npc", 3), "ObjSignboard");
    else if (mKind == 0x24d) mPart = addHere<72, Shown<72>>(this, Name("Npc", 3), "ObjPanelSignboard");
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<72>>::end(Place<72>::loading(mPart.get()), Begin<72>{self, init});
}
}
