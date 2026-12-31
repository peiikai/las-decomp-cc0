// Starts the event of a boss and calls a function when it is over. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
namespace std { inline namespace __1 {}}
#include "actor/Ui.h"

struct Base1 { virtual ~Base1(); };
struct Base2 { virtual ~Base2(); };

namespace per {
struct Player : virtual Base1, virtual Base2, virtual Waitable {};     // guess: two other virtual bases

struct Finish {                                  // a lambda in the game
    Event* mEvent; std::function<void()> mOnEnd;
    __attribute__((used)) void operator()() const { mEvent->finish(mOnEnd); }
};
// not matching with the counts of the other files: 0x015df80 _ZNSt3__18functionIFvvEEC2IN3per6FinishEvEET_

// family 0x015d860 _ZN3per5Event4playERKNSt3__110shared_ptrI5ActorEERKNS1_8functionIFvvEEEi
__attribute__((used)) bool Event::play(const std::shared_ptr<::Actor>& target, const std::function<void()>& onEnd, int mode) {
    if (!isInPlayerGroup()) return false;
    if (!start(target, mode)) {
        if (onEnd) onEnd();
        return false;
    }
    whenEnded(mPlayer, Finish{this, onEnd});
    return true;
}
}
