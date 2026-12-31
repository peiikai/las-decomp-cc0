// build: lto types.cpp
// Plays an animation of a model by name; the caller can get a job that ends together with it. Names are guesses.
#include <stdexcept>
#include <string.h>
#include "lib/actor.h"
#include "lib/states.h"
#include "actor/Factory.h"

#define KEEP __attribute__((used))

struct PlayerManager {
    PlayerManager();                                // 0x7370
    static void destroy(PlayerManager* p);          // 0x1bcf0
    static PlayerManager& instance() {
        if (!sInstance) {
            sInstance.reset(new PlayerManager);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    char _0[0x60];
    struct JobList { char _[0x660]; } mJobs;        // 0x60
    static std::unique_ptr<PlayerManager, void (*)(PlayerManager*)> sInstance;       // 0x1c97188
};

// Text with a fixed capacity, made from a name.
struct Text64 {
    __attribute__((always_inline)) Text64(const Name& name) : mText(), mLength(0) {
        size_t n = name.size();
        if (!name.data()) n = 0;
        set(name.data(), n);
    }
    __attribute__((always_inline)) void set(const char* text, size_t length) {
        if (length >= 64) throw std::length_error("Length error.");
        mLength = length;
        if (length) memcpy(mText, text, length);
        mText[mLength] = '\0';
    }
    char mText[64];
    size_t mLength;
};

struct Skeleton;
struct ResFile;                                     // the file of the model
struct AnimFile;                                    // the part of it with the animations
struct Animation {                                  // keeps its file alive
    std::shared_ptr<AnimFile> mFile;                // 0x00
    void* mData;                                    // 0x10
};
struct AnimPlayer { char _[0x28]; };
// The bodies of these functions are not written yet. What is here tells the compiler which kind of function it calls.
void prepare();                     // the real functions call others before they read their arguments
std::shared_ptr<AnimFile> fileOf(const ResFile* file);
void* findData(const ResFile* file, const char* name);
__attribute__((noinline)) Animation findAnimation(const ResFile* file, const Text64& name) {                    // 0x1046840
    prepare();
    void* data = findData(file, name.mText);
    return {fileOf(file), data};
}
AnimPlayer* makePlayer(AnimFile* file, void* data, Skeleton* skeleton);
__attribute__((noinline)) std::shared_ptr<AnimPlayer> createPlayer(Animation animation, Skeleton* skeleton) {      // 0xfe7170
    prepare();
    return std::shared_ptr<AnimPlayer>(makePlayer(animation.mFile.get(), animation.mData, skeleton));
}

struct AnimationNames {                             // the animations of a model by default
    char _0[0x10];
    const char* mFirst; int mFirstLength;           // 0x10
    const char* mSecond; int mSecondLength;         // 0x20
    void* mOthers; int mOtherCount;                 // 0x30
    int count() const { return (mFirstLength != 0) + (mSecondLength != 0) + mOtherCount; }
};
struct AnimBody : Object { char _44[0xac]; AnimationNames* mNames; };       // 0xf0
struct AnimModel : Object {
#define FOUR(n) virtual void a##n(); virtual void b##n(); virtual void c##n(); virtual void d##n();
    FOUR(0) FOUR(1) FOUR(2) virtual void e(); virtual void f(); virtual void g();
    virtual Skeleton* getSkeleton();                // 0xf8
};
void start(AnimModel* model, int index, AnimPlayer* player, float blend);
__attribute__((noinline)) void play(AnimModel* model, int index, std::shared_ptr<AnimPlayer> player, float blend) { prepare(); start(model, index, player.get(), blend); }      // 0x1055830

struct Five { virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual void e(); };
struct JobBase { virtual ~JobBase(); };
struct AnimJob : virtual Five, virtual JobBase { };
struct After { void *mJob = nullptr, *mCount = nullptr, *mOther = nullptr, *mOtherCount = nullptr; };      // two jobs to wait for
struct FunctionJobPtr : std::shared_ptr<AnimJob> { };
void startJob(FunctionJobPtr* out, void* jobs, const std::function<bool()>& isDone, const std::function<void()>& onEnd, int priority, const After& after);
// 0x00b03a0, the body is not written yet
__attribute__((noinline)) FunctionJobPtr startJob(void* jobs, const std::function<bool()>& isDone, const std::function<void()>& onEnd, int priority, const After& after) {
    FunctionJobPtr job;
    startJob(&job, jobs, isDone, onEnd, priority, after);
    return job;
}

namespace per {
struct Animated {
    std::shared_ptr<AnimBody> body() const { return mBody; }
    std::shared_ptr<ResFile> file() const { return mFile; }
    __attribute__((noinline)) std::shared_ptr<JobBase> play(const Name& name, bool isOnlyStarted);

    char _0[0x198];
    std::shared_ptr<AnimBody> mBody;                    // 0x198
    char _1a8[0x10];
    std::shared_ptr<AnimModel> mModel;                  // 0x1b8
    char _1c8[0x20];
    std::shared_ptr<ResFile> mFile;                 // 0x1e8
};
bool isDone(const AnimModel*, const AnimPlayer*, int);
void end(const AnimModel*, int);

// isAlive again, for the body only: here there is often none.
inline bool hasBody(std::shared_ptr<Object> body) { return body && !(body->mFlags & ObjectFlags::cDead); }

std::shared_ptr<JobBase> Animated::play(const Name& name, bool isOnlyStarted) {
    int index = hasBody(mBody) ? body()->mNames->count() : 0;
    std::shared_ptr<AnimModel> model = mModel;
    if (!isAlive(model)) return {};
    Text64 text(name);
    Animation animation = findAnimation(file().get(), text);
    void* data = animation.mData;
    if (!data) return {};
    std::shared_ptr<AnimPlayer> player = createPlayer({animation.mFile, data}, model->getSkeleton());
    if (!player) return {};
    ::play(model.get(), index, player, 0.0f);
    if (isOnlyStarted) return {};
    return startJob(&PlayerManager::instance().mJobs, [model, player, index] { return isDone(model.get(), player.get(), index); }, [model, index] { end(model.get(), index); }, 0, After());
}
// Some callers. Others of play pass a time for the change, others of startJob a priority.
KEEP FunctionJobPtr startJobFirst(void* jobs, const std::function<bool()>& isDone, const std::function<void()>& onEnd, const After& after) { return startJob(jobs, isDone, onEnd, 1, after); }
KEEP void playSlowly(AnimModel* model, int index, const std::shared_ptr<AnimPlayer>& player) { ::play(model, index, player, 1.0f); }
KEEP std::shared_ptr<JobBase> start(Animated* a, const Name& name) { return a->play(name, true); }
KEEP std::shared_ptr<JobBase> startWithJob(Animated* a, const Name& name) { return a->play(name, false); }
}
// family 0x09c1b30 _ZN3per8Animated4playERK4Nameb
