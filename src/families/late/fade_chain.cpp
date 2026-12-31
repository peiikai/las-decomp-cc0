// Starts a fade and goes on in two steps when it is over; what still ran before is brought to its end first. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/After.h"
#define USED __attribute__((used))
namespace fades { template <int N> struct Tag {}; template <int N> struct Step {}; template <int N> struct Last {}; }
// ---- one number for each function
namespace fades {
typedef After<Tag<41>>::Ending Ending41;
typedef After<Tag<41>>::Next Next41;
typedef std::function<void(Step<41>)> NextStep41; typedef std::function<void(Last<41>)> NextLast41;        // guess: they get other things
struct Base41a { virtual ~Base41a(); }; struct Base41b { virtual ~Base41b(); };
struct Running41 : virtual Base41a, virtual Base41b, virtual Ending41 {};
struct Follower41 : Running41 {};                                     // guess: what runs the last step
struct Fade41 : virtual Base41a, virtual Base41b, virtual Ending41 {};
struct Told41 { virtual ~Told41(); };
struct Waiting41 : Told41 {
    MAKER void waitFor(const std::shared_ptr<Ending41>& w) { waitForCopy(w); }
    void waitForCopy(std::shared_ptr<Ending41> w);
};       // 0x0861da0, chain_told.cpp
void waitingInto41(NOESCAPE std::shared_ptr<Waiting41>* out, const NextStep41& f);
MAKER std::shared_ptr<Waiting41> waiting41(const NextStep41& f) { std::shared_ptr<Waiting41> made; waitingInto41(&made, f); return made; }                // 0x086c3e0
inline std::shared_ptr<Told41> then41(const std::shared_ptr<Ending41>& first, NextStep41 f) {
    std::shared_ptr<Waiting41> made = waiting41(f);
    made->waitFor(first);
    return made;
}
void lastInto41(NOESCAPE std::shared_ptr<Follower41>* out, const std::shared_ptr<Told41>& before, const NextLast41& f);
MAKER std::shared_ptr<Follower41> last41(const std::shared_ptr<Told41>& before, const NextLast41& f) { std::shared_ptr<Follower41> made; lastInto41(&made, before, f); return made; }      // 0x0dfd740
inline std::shared_ptr<Running41> lastOf41(const std::shared_ptr<Told41>& before, const NextLast41& f) { return last41(before, f); }
void finish41(const std::shared_ptr<Running41>& w);                   // 0x0dfd3f0
struct Scene41 {
    std::shared_ptr<Running41> start();
    void fadeInto(NOESCAPE std::shared_ptr<Fade41>* out);
    MAKER std::shared_ptr<Fade41> fade() { std::shared_ptr<Fade41> made; fadeInto(&made); return made; }     // 0x0e04940
    char _0[0x6638];
    std::shared_ptr<Running41> mRunning;                             // 0x6638
    char _6648[0x6e];
    bool mIsDone;                                                   // 0x66b6
};
struct FirstOver41 { Scene41* mScene; std::shared_ptr<Fade41> mFade; void operator()(Tag<41>) const; };
struct Next41a { Scene41* mScene; std::shared_ptr<Fade41> mFade; void operator()(Step<41>) const; };
struct Last41 { Scene41* mScene; void operator()(Last<41>) const; };
// family 0x0e042e0 _ZN5fades7Scene415startEv
__attribute__((noinline)) std::shared_ptr<Running41> Scene41::start() {
    mIsDone = false;
    if (mRunning && !mRunning->isOver()) finish41(mRunning);
    std::shared_ptr<Fade41> fade = this->fade();
    After<Tag<41>>::end(fade, FirstOver41{this, fade});
    std::shared_ptr<Told41> made = then41(fade, Next41a{this, fade});
    mRunning = lastOf41(made, Last41{this});
    return mRunning;
}
USED void useScene41(Scene41& s, Waiting41& w, const std::shared_ptr<Ending41>& e, const NextStep41& f, const NextLast41& g, const std::shared_ptr<Told41>& t) { s.start(); s.start(); s.fade(); waiting41(f); last41(t, g); w.waitFor(e); }
}
