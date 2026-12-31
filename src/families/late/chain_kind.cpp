// Opens the screen for what the game does now (a kind), goes on in steps when it is there, and waits for the sound that plays now.
// Names are guesses.
// build: lto ../lib/types.cpp
#define PANELS panels38
#include "open_panel.h"
#define USED __attribute__((used))
namespace panels38 {
struct Doings {                                                     // 0x1f0 bytes
    static Doings& instance() {
        if (!sInstance) sInstance.reset(new Doings);
        return *sInstance;
    }
    Doings() { for (int& i : _1c) i = 0; }
    static int kind();                                              // 0x0ede240
    void* _0[3] = {};
    unsigned char _18 = 0xff;
    int _1c[45];
    std::function<void()> mCalls[6];                                // 0xd0
    static std::unique_ptr<Doings> sInstance;                       // 0x1cc3228
};
}
namespace panels38 {
void usedKind38(int kind);
struct Then38 { int mKind; void operator()() const; };
namespace {
struct Go38 { int mKind; void operator()(Task*) const { usedKind38(mKind); } };
struct Last38 { void operator()(Task*) const {} };
struct Opened38 { void operator()() const {} };
}
inline std::shared_ptr<Task> kindOpened38(int kind) { return whenOpen(Panels::instance().open(kind), Opened38()); }
// family 0x07e8ec0 _ZN8panels3811openKnown38Ev
__attribute__((noinline)) std::shared_ptr<TaskChain> openKnown38() {
    Doings::instance();
    int kind = Doings::kind();
    std::shared_ptr<Task> opened = kindOpened38(kind);
    std::shared_ptr<TaskChain> made = chain(opened, Go38{kind}, Last38());
    whenSilent(Tones::instance().current(), Then38{kind});
    return made;
}
USED void useKnown38(Panels& s, int kind) { openKnown38(); openKnown38(); s.open(kind); }
USED void useTasks38(std::deque<TaskFunction>& waiting) { waiting.clear(); waiting.clear(); }
}
