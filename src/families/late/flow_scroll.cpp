// The screen rolls into white: runs that event of the file, tells it the direction and goes on when it has ended. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/Factory.h"
#include "engine/FixedString.h"
#include "ui/FlowRun.h"
#define USED __attribute__((used))
// ---- one number for each function
namespace std { inline namespace __1 {                              // the pointer's destructor stayed a function (0x07eae40)
template <> __attribute__((noinline)) inline shared_ptr<run::Owner<37>>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }
} }
namespace run {
struct Values37 { void setInt(const char* name, size_t length, int value); };            // 0x10a0330: what the event is told
void valuesInto37(NOESCAPE std::shared_ptr<Values37>* out, int count);
MAKER std::shared_ptr<Values37> newValues37(int count) { std::shared_ptr<Values37> made; valuesInto37(&made, count); return made; }                   // 0x109fe70
struct Flow37 : Flow<37> { char _0[0x180]; bool mIsSet; };          // guess
struct Screen37 { char _0[0x2e0]; int mFrom, mTo; bool mIsOver; };  // guess
struct Scroller37 {
    virtual ~Scroller37();
    void start(int direction);
    Object* mOwner;
    void* mOwnerCounts;                                             // 0x10
    char _18[0x208 - 0x18];
    Screen37* mScreen;                                              // 0x208
    char _210[0x200];
    std::shared_ptr<File<37>> mFile;                                // 0x410
    std::shared_ptr<After<Tag<37>>::Ending> mPlaying;               // 0x420
};
struct Then37 { std::weak_ptr<Owner<37>> mOwner; void operator()(Tag<37>) const; };
// family 0x082f140 _ZN3run10Scroller375startEi
USED void Scroller37::start(int direction) {
    if (!mFile || (mPlaying && !mPlaying->isOver())) return;
    Screen37* screen = mScreen;
    screen->mFrom = 0x3d323c;
    screen->mTo = 0x3d323c;
    engine::FixedString<0x20> entry("RunScrollWhiteLv09");
    std::shared_ptr<Flow<37>> flow = makeFlow<37>(mFile, Name(entry.mText, entry.mLength));
    if (!flow) return;
    static_cast<Flow37*>(flow.get())->mIsSet = true;
    flow->load();
    std::shared_ptr<Values37> values = newValues37(1);
    values->setInt("direction", 9, direction);
    mPlaying = Flows<37>::instance().playWith(flow, values);
    if (!mPlaying) return;
    screen->mIsOver = false;
    std::weak_ptr<Owner<37>> owner = ownerOf<37>(mOwner, mOwnerCounts);
    After<Tag<37>>::endOf(mPlaying, Then37{owner});
}
USED void useStart37(Flows<37>& f, const std::shared_ptr<File<37>>& file, const Name& n, const std::shared_ptr<Flow<37>>& flow, Object* o) {
    makeFlow<37>(file, n); f.playWith(flow, newValues37(2)); ownerOf<37>(o, o);
}
}
