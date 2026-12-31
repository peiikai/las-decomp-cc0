// The fox and Marin's song: runs the event for what happens now. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/FlowRun.h"
#define USED __attribute__((used))
// ---- one number for each function
namespace run {
struct States26 { void change(int state) noexcept; };                       // 0x09ad820
struct Fox26 {
    void talk();
    void* _0;
    Object* mOwner;                                                 // 0x08
    void* mOwnerCounts;                                             // 0x10
    char _18[0x230 - 0x18];
    std::shared_ptr<File<26>> mFile;                                // 0x230
    char _240[0x10d0 - 0x240];
    std::shared_ptr<Talker<26>> mTalker;                            // 0x10d0
    char _10e0[0x1140 - 0x10e0];
    States26 mStates;                                               // 0x1140
    char _1141[0xc];
    unsigned char mKind;                                            // 0x114d
};
struct Then26 { std::shared_ptr<Owner<26>> mOwner; bool mSong; void operator()(Tag<26>) const; };
// family 0x09b04a0 _ZN3run5Fox264talkEv
USED void Fox26::talk() {
    Flows<26>& flows = Flows<26>::instance();
    std::shared_ptr<Owner<26>> owner = ownerOf<26>(mOwner, mOwnerCounts);
    bool song = mKind == 1;
    const char* entry = song ? "Fox_Marinsong" : "talk";
    std::shared_ptr<File<26>> file = mFile;
    if (!file) return;
    auto name = [&] { Name n(entry, 0); n.mLength = strlen(entry); return n; };
    std::shared_ptr<Flow<26>> flow = makeFlow<26>(file, name());
    if (!flow) return;
    Flow<26>* running = flow.get();
    running->load();
    running->setUp();
    if (running->isLate()) running->skip();
    running->add(mTalker);
    std::shared_ptr<Playing<26>> playing = flows.play(flow);
    if (!playing) return;
    mStates.change(4);
    After<Tag<26>>::end(playing, Then26{owner, song});
}
USED void other26(Flow<26>* f, const std::shared_ptr<Talker<26>>& t) { f->add(t); }
}
