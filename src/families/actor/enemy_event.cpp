// Prepares the event (cutscene) of an enemy: names its talker, requests the event file and connects the callbacks.
// Every enemy class with such an event has its own copy. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"

namespace per { struct Enemy; struct Shown; }
namespace std { inline namespace __1 {
template <> __attribute__((noinline)) inline shared_ptr<per::Enemy>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }   // 0x0159170
template <> __attribute__((noinline)) inline shared_ptr<per::Shown>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }   // 0x016bf80
}}
#include "actor/Event.h"

namespace per { struct Stopped; }                // see actor/enemy_sound.cpp
typedef std::function<void(per::Stopped&)> OnStop;
struct EndPlayer { virtual ~EndPlayer(); virtual void v2(); virtual void v3(); virtual int start(const OnStop& f); };   // SoundPlayer of Event.h
inline int startSound(const OnStop& f) { return ((EndPlayer*)SoundManager::instance().mPlayer)->start(f); }

void onLoaded(ResourceHandle& handle, std::function<void()> f);          // 0x003c170
void addInto(std::shared_ptr<DeferredInit>* out, Object* parent, const Name& name);
__attribute__((noinline)) inline std::shared_ptr<DeferredInit> addDeferredInit(Object* parent, const Name& name) {        // 0x003b920, body not written here
    std::shared_ptr<DeferredInit> made;
    addInto(&made, parent, name);
    return made;
}

namespace per {
__attribute__((noinline)) std::shared_ptr<Shown> shownOf(const Part* part) { return sharedFrom<Shown>(part->mOwner); }  // 0x016bdc0

// The functions that the event registers. The game probably has lambdas here; as types with a name they can have counts in config/profile.csv.
struct OnFile { Event* mEvent; ResourceHandle mFile; std::shared_ptr<DeferredInit> mInit; void operator()() const { mEvent->onFile(mFile, mInit.get()); } };
struct OnStart { Event* mEvent; void operator()(int) const {} };
struct OnEnd { Event* mEvent; void operator()(bool) const {} };
struct OnSound { Event* mEvent; void operator()(Stopped&) const {} };

// family 0x016a180 _ZN3per5Event7prepareERKNSt3__110shared_ptrINS_5EnemyEEERK4NameS9_RKNS2_INS_6TalkerEEE
__attribute__((used)) void Event::prepare(const std::shared_ptr<Enemy>& actor, const Name& name, const Name& label, const std::shared_ptr<Talker>& talker) {
    mActor = actor;
    mName.assign(name);
    mTalker = talker;
    if (!isActorAlive() || !isOtherAlive()) return;
    {
        Text<64> text;
        text.format(Name("Talker:Enemy{0}", 15), label);
        mTalker->mLabel.assign(text.mText, text.mLength);
    }
    {
        auto init = addDeferredInit(mActor.get(), Name("DeferredInit", 12));
        Text<64> path("event/");
        path << name << Name(".bfevfl", 7);
        auto file = ResourceLoader::instance()->request(Name(path.mText, path.mLength));
        onLoaded(file, OnFile{this, file, init});
    }
    for (size_t i = 0; i < mActor->mParts.size(); i++) {
        auto shown = shownOf(mActor->part(i));
        if (shown) {
            shown->mIsInEvent = true;
            mShown.push_back(shown);
        }
    }
    mTalker->setOnStart(OnStart{this});
    mTalker->setOnEnd(OnEnd{this});
    mSound = startSound(OnSound{this});
}
}
