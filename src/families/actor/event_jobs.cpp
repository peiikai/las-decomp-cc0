// Actions of an event that wait for something, and the file of an event. Names are guesses; the texts are from the game.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include <cstring>
#include <stdexcept>
#include "actor/Factory.h"
#include "lib/text_part.h"
#include "ui/After.h"
#define USED __attribute__((used))

struct PlayerManager {
    PlayerManager();                                                // 0x0007370
    static void destroy(PlayerManager* p);                          // 0x001bcf0
    static PlayerManager& instance() {
        if (!sInstance) {
            sInstance.reset(new PlayerManager);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    char _0[0x60];
    struct JobList { char _0[0x4a8 - 0x60]; } mJobs;                // 0x60
    struct Level* mLevel;                                           // 0x4a8
    char _4b0[0x6c0 - 0x4b0];
    static std::unique_ptr<PlayerManager, void (*)(PlayerManager*)> sInstance;       // 0x1c97188
};

namespace act {
template <int N> struct Tag {};                                     // gives the functions run counts of their own
struct Two { virtual void a(); virtual void b(); };
struct Five { virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual void e(); };
struct JobBase { virtual ~JobBase(); };
struct Once : virtual Two, virtual JobBase {};
struct Repeated : virtual Five, virtual JobBase {};
struct Waits { void *mJob = nullptr, *mCount = nullptr, *mOther = nullptr, *mOtherCount = nullptr; };       // two jobs to wait for
typedef std::function<void(Tag<1>)> Run; typedef std::function<bool(Tag<2>)> IsDone; typedef std::function<void(Tag<2>)> OnEnd;
void runInto(NOESCAPE std::shared_ptr<Once>* out, void* jobs, const Run& run, const Waits& after);
MAKER std::shared_ptr<Once> runOnce(void* jobs, const Run& run, const Waits& after) { std::shared_ptr<Once> made; runInto(&made, jobs, run, after); return made; }            // 0x02d7430
void startInto(NOESCAPE std::shared_ptr<Repeated>* out, void* jobs, const IsDone& isDone, const OnEnd& onEnd, int priority, const Waits& after);
MAKER std::shared_ptr<Repeated> startJob(void* jobs, const IsDone& isDone, const OnEnd& onEnd, int priority, const Waits& after) {              // 0x00b03a0
    std::shared_ptr<Repeated> made; startInto(&made, jobs, isDone, onEnd, priority, after); return made;
}

struct Call { void operator()(Tag<1>) const; };                     // 0x0863a00
// The written destructors are empty, but they show: a call while such an object lives has an exception path of its own.
struct IsOver { ~IsOver() {} bool operator()(Tag<2>) const; };      // 0x07f2ce0
struct Finish { ~Finish() {} void operator()(Tag<2>) const; };      // 0x07f2ae0
// family 0x0863840 _ZN3act7callOneEv
__attribute__((noinline)) std::shared_ptr<JobBase> callOne() { return runOnce(&PlayerManager::instance().mJobs, Call(), Waits()); }
// family 0x07f28b0 _ZN3act8waitOverEv
__attribute__((noinline)) std::shared_ptr<JobBase> waitOver() { return startJob(&PlayerManager::instance().mJobs, IsOver(), Finish(), 0, Waits()); }

struct EventData; struct EventRequest;
struct Handle { std::shared_ptr<EventData> mData; std::shared_ptr<EventRequest> mRequest; };
struct Loader {                                                     // ResourceLoader once more, with run counts of its own
    Loader();                                                       // 0x0fb9660
    static Loader* instance() {
        if (!sInstance) sInstance = new Loader;
        return sInstance;
    }
    void find(NOESCAPE Handle* out, const Name& path);
    MAKER Handle request(const Name& path) { Handle handle; find(&handle, path); return handle; }        // 0x0fbbe50
    char _0[0x4b8];
    static Loader* sInstance;                                       // 0x1cc6db8
};
struct Stage;
struct Text64 {                                                     // text with a fixed capacity
    Text64() : mText(), mLength(0) {}
    explicit Text64(const std::shared_ptr<Stage>& stage) noexcept;
    char mText[64];
    size_t mLength;
};
struct Stage { char _0[0x88]; Text64 mName; };
inline Text64::Text64(const std::shared_ptr<Stage>& stage) noexcept : mText(), mLength(0) {
    size_t length = stage->mName.mLength;
    if (length >= sizeof(mText)) throw std::length_error("Length error.");
    mLength = length;
    if (length) memcpy(mText, stage->mName.mText, length);
    mText[mLength] = '\0';
}
void stageInto(NOESCAPE std::shared_ptr<Stage>* out, Level* level);
MAKER std::shared_ptr<Stage> stageOf(Level* level) { std::shared_ptr<Stage> made; stageInto(&made, level); return made; }         // 0x001b730
void writeText(Text64& out, const Name& form, const Text64& text);   // 0x0e0fc00
struct Talker {
    char _0[0x88];
    void* mEvent;                                                   // 0x88: guess
    Handle eventFile() const;
};
// family 0x0e0f9e0 _ZNK3act6Talker9eventFileEv
USED Handle Talker::eventFile() const {
    if (!mEvent) return {};
    Text64 name(stageOf(PlayerManager::instance().mLevel));
    Text64 path;
    writeText(path, Name("event/{0}.bfevfl", 16), name);
    return Loader::instance()->request(Name(path.mText, path.mLength));
}

// Not in the game: other callers, so that the makers do not know their arguments and stay functions.
USED void otherUses(std::shared_ptr<JobBase>* job, std::shared_ptr<Stage>* stage, Handle* file, void* jobs, Level* level, const Name& path, const Run& run, const IsDone& isDone, const OnEnd& onEnd, const Waits& after) {
    job[0] = callOne(); job[1] = callOne(); job[2] = waitOver(); job[3] = waitOver();
    job[4] = runOnce(jobs, run, after);
    job[5] = startJob(jobs, isDone, onEnd, 1, after);
    *stage = stageOf(level);
    *file = Loader::instance()->request(path);
}
}
