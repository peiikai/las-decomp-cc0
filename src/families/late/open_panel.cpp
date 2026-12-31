// Opens a screen that the caller names: the same as families/lib/open_amiibo.cpp (classes in open_panel.h), with the screen as an argument.
// Names are guesses.
// build: lto ../lib/types.cpp
#include "open_panel.h"
namespace per {
namespace {
struct Opened1 { void operator()() const {} };
struct Opened2 { void operator()(Task*) const {} };
struct Quiet3 { void operator()() const {} };
struct Last { void operator()(Task*) const {} };
}
inline std::shared_ptr<Task> panelOpened(int screen) { return whenOpen(Panels::instance().open(screen), Opened1()); }
__attribute__((noinline)) std::shared_ptr<TaskChain> openAnyPanel(int screen) {
    std::shared_ptr<Task> opened = panelOpened(screen);
    std::shared_ptr<TaskChain> made = chain(opened, Opened2(), Last());
    whenSilent(Tones::instance().current(), Quiet3());
    return made;
}
__attribute__((used)) void usePanel(Panels& other, int kind) { openAnyPanel(kind); openAnyPanel(kind + 1); other.open(kind); }
__attribute__((used)) void useTasks(std::deque<TaskFunction>& waiting) { waiting.clear(); waiting.clear(); }
}
// family 0x07eb110 _ZN3per12openAnyPanelEi
