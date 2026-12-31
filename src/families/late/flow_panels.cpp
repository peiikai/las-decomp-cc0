// The panels of the fourth dungeon shine: runs that event with all of them taking part. Names are guesses.
// build: lto ../lib/types.cpp
#include <vector>
#include "actor/std.h"
#include "actor/Factory.h"
#include "ui/FlowRun.h"
#define USED __attribute__((used))
// ---- one number for each function
struct Panel44;
namespace std { inline namespace __1 {                              // the pointer's destructor stayed a function (0x0c588a0)
template <> __attribute__((noinline)) inline shared_ptr<Panel44>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }
} }
namespace run {
struct Node44;
void panelInto44(NOESCAPE std::shared_ptr<Panel44>* out, Node44* node);
MAKER std::shared_ptr<Panel44> panelOf44(Node44* node) { std::shared_ptr<Panel44> made; panelInto44(&made, node); return made; }                      // 0x0c5c020
void talkerInto44(NOESCAPE std::shared_ptr<Talker<44>>* out, Panel44* panel);
MAKER std::shared_ptr<Talker<44>> talkerOf44(Panel44* panel) { std::shared_ptr<Talker<44>> made; talkerInto44(&made, panel); return made; }         // 0x00fd850
void shineInto44(NOESCAPE std::shared_ptr<Flow<44>>* out, const std::shared_ptr<File<44>>& file, const Name& entry);
MAKER std::shared_ptr<Flow<44>> newFlow44(const std::shared_ptr<File<44>>& file, const Name& entry) noexcept { std::shared_ptr<Flow<44>> made; shineInto44(&made, file, entry); return made; }        // 0x080d580
struct Panels44 {
    void start();
    Node44*& at(size_t i);                                          // 0x0022780
    void hide();                                                    // 0x0c5c130, guess
    char _0[0x100];
    std::vector<Node44*> mNodes;                                    // 0x100
    char _118[0x530 - 0x118];
    std::shared_ptr<Talker<44>> mTalker;                            // 0x530
    std::shared_ptr<Playing<44>> mPlaying;                          // 0x540
    std::shared_ptr<File<44>> mFile;                                // 0x550
    char _560[8];
    std::shared_ptr<Flow<44>> mFlow;                                // 0x568
    bool mIsOver;                                                   // 0x578
};
struct Entry44 : Name { using Name::Name; ~Entry44() {} };          // guess: a name with a destructor that does nothing
struct Then44 { Panels44* mPanels; void operator()(Tag<44>) const; };
// family 0x0c5bac0 _ZN3run8Panels445startEv
USED void Panels44::start() {
    Flows<44>& flows = Flows<44>::instance();
    Entry44 entry("Panel4_ShiningPanel", 19);
    mFlow = newFlow44(mFile, entry);
    if (!mFlow) return;
    mFlow->load();
    mFlow->add(mTalker);
    for (size_t i = 0, count = mNodes.size(); count > i; ++i) {
        std::shared_ptr<Panel44> panel = panelOf44(at(i));
        if (!panel) continue;
        std::shared_ptr<Talker<44>> talker = talkerOf44(panel.get());
        if (talker) mFlow->add(talker);
    }
    mPlaying = flows.play(mFlow);
    if (!mPlaying) return;
    After<Tag<44>>::end(mPlaying, Then44{this});
    mIsOver = false;
    hide();
}
USED void usePanels44(Flows<44>& f, const std::shared_ptr<Flow<44>>& flow, const std::shared_ptr<Talker<44>>& t, Node44* n, Panel44* p, const std::shared_ptr<File<44>>& file, const Name& name) {
    f.play(flow); flow->add(t); panelOf44(n); talkerOf44(p); newFlow44(file, name);
}
}
