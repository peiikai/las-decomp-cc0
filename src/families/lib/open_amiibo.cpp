// The screens for amiibo that an event opens: opens the screen, goes on when it is there, and waits for the sound that plays now.
// The same as families/mid/open_screens.cpp, but here `next` was inlined. Names are guesses.
// build: lto ../lib/types.cpp
#include <atomic>
#include <deque>
#include "actor/Factory.h"
#include "actor/std.h"
#include "ui/Later.h"
#include "engine/Signal.h"

namespace per {
struct ToneBase1 { virtual ~ToneBase1(); }; struct ToneBase2 { virtual ~ToneBase2(); };
struct Silent { virtual ~Silent(); virtual Signal& ended(); };              // Waitable (actor/Ui.h) with run counts of its own
struct Tone : virtual ToneBase1, virtual ToneBase2, virtual Silent {};
struct Tones {                                   // the SoundManager of actor/Event.h
    Tones();                                     // 0x081c100
    static void destroy(Tones* p);               // 0x081c430
    static Tones& instance() {
        if (!sInstance) {
            sInstance.reset(new Tones);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    std::shared_ptr<Tone> current() const {
        if (mPlaying.empty()) return {};
        return mPlaying.front();
    }
    char _0[0x1a8];
    std::deque<std::shared_ptr<Tone>> mPlaying;                     // 0x1a8
    char _1d8[8];
    static std::unique_ptr<Tones, void (*)(Tones*)> sInstance;      // 0x1cb24d8
};
inline void whenSilent(std::shared_ptr<Silent> w, std::function<void()> f) {
    if (w) {
        if (!w->ended().mListeners->add(f)) LaterQueue::instance().add(f);
    } else {
        LaterQueue::instance().add(f);
    }
}

struct Task;                                     // what is still to be done
typedef std::function<void(Task*)> TaskFunction;
struct TaskSignal : engine::Signal<void(Task*)> { TaskSignal() : Signal(cMode_Once) {} };        // has a table of its own
struct Endable { virtual ~Endable() {} virtual engine::SignalBase<void(Task*)>::State& ended(); virtual bool hasEnded() const; };
struct Stoppable { virtual ~Stoppable() {} virtual void stop(); virtual bool isStopped() const; };
struct Task : virtual Endable, virtual Stoppable { ~Task() override; };
// Functions that run one after the other, the first one when a task has ended. Table 0x1bbc170.
struct TaskChain : virtual Endable, virtual Stoppable, std::enable_shared_from_this<TaskChain> {        // size 0xc0
    template <class Last> TaskChain(TaskFunction f, Last last) { add(f, last); }
    ~TaskChain() override;                                          // 0x07e77d0
    engine::SignalBase<void(Task*)>::State& ended() override;       // 0x07e76d0
    bool hasEnded() const override;                                 // 0x07e76e0
    void stop() override;                                           // 0x07e7700
    bool isStopped() const override;                                // 0x07e7750
    void start(const std::shared_ptr<Task>& first);                 // 0x07e6040
    template <class Last> void add(TaskFunction f, Last last) { mWaiting.push_back(std::move(f)); mWaiting.push_back(last); }

    std::deque<TaskFunction> mWaiting;                              // 0x18
    std::shared_ptr<Task> mFirst;                                   // 0x48
    TaskSignal mEnded;                      // 0x58
    std::atomic<bool> mIsStopped{false};                            // 0xb0
};
static_assert(sizeof(TaskChain) == 0xc0, "");

struct Panel { virtual ~Panel(); };
struct OpenPanel : Panel {};                     // Screens and Opened of ui/Later.h with run counts of their own
struct Panels {
    Panels();                                    // 0x0ecc6e0
    ~Panels();                                   // 0x0ec04b0
    static Panels& instance() {
        static Panels panels;                    // 0x1c971c0
        return panels;
    }
    MAKER std::shared_ptr<OpenPanel> open(int kind) { std::shared_ptr<OpenPanel> made; openInto(&made, kind); return made; }     // 0x0ed9c00
    void openInto(NOESCAPE std::shared_ptr<OpenPanel>* out, int kind);
    char _0[0x980];
};
std::shared_ptr<Task> newTask();
void addTask(Task* out, Panel* w, const std::function<void()>& f);
__attribute__((noinline)) std::shared_ptr<Task> whenOpen(std::shared_ptr<Panel> w, std::function<void()> f) {        // 0x07e57a0, body not written here
    std::shared_ptr<Task> made = newTask();
    addTask(made.get(), w.get(), f);
    return made;
}
template <class Last> std::shared_ptr<TaskChain> chain(const std::shared_ptr<Task>& first, TaskFunction f, Last last) {
    std::shared_ptr<TaskChain> made = std::make_shared<TaskChain>(f, last);
    made->start(first);
    return std::move(made);
}
namespace {
template <int cScreen> struct Opened1 { void operator()() const {} };
template <int cScreen> struct Opened2 { void operator()(Task*) const {} };
template <int cScreen> struct Quiet3 { void operator()() const {} };
template <int cScreen> struct Last { void operator()(Task*) const {} };
}
template <int cScreen> inline std::shared_ptr<Task> panelOpened() { return whenOpen(Panels::instance().open(cScreen), Opened1<cScreen>()); }
template <int cScreen> __attribute__((noinline)) std::shared_ptr<TaskChain> openPanel() {
    std::shared_ptr<Task> opened = panelOpened<cScreen>();
    std::shared_ptr<TaskChain> made = chain(opened, Opened2<cScreen>(), Last<cScreen>());
    whenSilent(Tones::instance().current(), Quiet3<cScreen>());
    return made;
}
template <int cScreen> __attribute__((used)) void usePanel(Panels& other, int kind) { openPanel<cScreen>(); openPanel<cScreen>(); other.open(kind); }
template void usePanel<4>(Panels&, int);
template void usePanel<3>(Panels&, int);
__attribute__((used)) void useTasks(std::deque<TaskFunction>& waiting) { waiting.clear(); waiting.clear(); }
}
// family 0x07eeca0 _ZN3per9openPanelILi4EEENSt3__110shared_ptrINS_9TaskChainEEEv
// family 0x07ec960 _ZN3per9openPanelILi3EEENSt3__110shared_ptrINS_9TaskChainEEEv
