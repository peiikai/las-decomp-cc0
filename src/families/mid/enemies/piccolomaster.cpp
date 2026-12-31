// The actor "PiccoloMaster" sets itself up: no parts that hurt, but an event at its end. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY piccolomaster
#include "actor/EnemySetUp.h"
#include <stdexcept>
#include <string.h>

namespace std { inline namespace __1 {
template <> __attribute__((noinline)) inline shared_ptr<per::piccolomaster::Self>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }          // 0x058ba80
}}
namespace per {
namespace ENEMY {
bool isDone(struct Done* what, long index) noexcept;                // 0x0023490
void remove(Object* object) noexcept;                               // 0x0fac040
struct Cutscene;
}}
namespace std { inline namespace __1 {
template <> __attribute__((noinline)) inline shared_ptr<per::piccolomaster::Cutscene>::~shared_ptr() { if (__cntrl_) __cntrl_->__release_shared(); }      // 0x058cbd0
}}
namespace per {
namespace ENEMY {
// The event, as in actor/BossEvent.h.
struct Talker; struct Called; struct Ended; struct Began;           // what the functions get, not known
typedef std::function<bool(Began&)> Ask;
typedef std::function<void(Called&)> OnCall;
typedef std::function<void(Ended&)> OnEnd;
struct Cutscene {
    void prepare(const std::shared_ptr<Self>& actor, const Name& name, const Name& label, const std::shared_ptr<Talker>& talker);         // 0x0593f20
    void prepare(const std::shared_ptr<Self>& actor, const Name& name, const std::shared_ptr<Talker>& talker) { prepare(actor, name, name, talker); }
    void setOnCall(OnCall call);                                    // 0x0594a10
    void setOnEnd(OnEnd call);                                      // 0x058ccc0
};
void ask(Talker* talker, Ask first, Ask second);                    // 0x0283c90
struct ShortText {                                                  // up to 31 characters, stored in place
    char mText[0x20] = {};
    size_t mLength = 0;                                             // 0x20
    ShortText(const Name& name) {
        if (name.size() >= sizeof(mText)) throw std::length_error("Length error.");
        mLength = name.size();
        if (mLength) memcpy(mText, name.data(), mLength);
        mText[mLength] = '\0';
    }
};
struct EventName { ShortText mName; bool mFlag = false; EventName(const Name& name) : mName(name) {} };
struct DeadEvent;                                                   // the state that waits for the end of the event
void expect(DeadEvent* state, const EventName& name, const std::shared_ptr<Cutscene>& event);         // 0x0594a50
void appendTalkerInto(NOESCAPE std::shared_ptr<Talker>* out, Node* parent, const Name& name, const char* const& label, const std::shared_ptr<File>& file, const std::shared_ptr<Clips>& clips);
MAKER std::shared_ptr<Talker> appendTalker(Node* parent, const Name& name, const char* const& label, const std::shared_ptr<File>& file, const std::shared_ptr<Clips>& clips) {          // 0x0200a30
    std::shared_ptr<Talker> made; beforeClip(); appendTalkerInto(&made, parent, name, label, file, clips); return made;
}
void makeCutsceneInto(NOESCAPE std::shared_ptr<Cutscene>* out);
MAKER std::shared_ptr<Cutscene> makeCutscene() { std::shared_ptr<Cutscene> made; beforeClip(); makeCutsceneInto(&made); return made; }          // 0x0593c20
void sharedThisInto(NOESCAPE std::shared_ptr<Self>* out, Object* self);
MAKER std::shared_ptr<Self> sharedThis(Object* self) { std::shared_ptr<Self> made; beforeClip(); sharedThisInto(&made, self); return made; }      // 0x05914f0
struct Asked : Object {};                                           // stands for Object, so that its counts are its own
void castInto(NOESCAPE std::shared_ptr<Self>* out, Object* object);
MAKER std::shared_ptr<Self> cast(const std::shared_ptr<Asked>& object) { std::shared_ptr<Self> made; beforeClip(); castInto(&made, object.get()); return made; }          // 0x0591950: dynamicPointerCast

bool isAsked(const std::weak_ptr<Self>&, Began&); bool isAnswered(const std::weak_ptr<Self>&, Began&);
void called(const std::weak_ptr<Self>&, Called&); void ended(const std::weak_ptr<Self>&, Ended&);

struct Manager {                                                    // that of ModelParts.h once more, with run counts of its own
    Manager(); static void destroy(Manager* p);
    static Manager& instance() { if (!sInstance) { sInstance.reset(new Manager); sInstance.get_deleter() = destroy; } return *sInstance; }
    char _0[0x540]; std::weak_ptr<Object> mWorld; char _550[0x6c0 - 0x550];
    static std::unique_ptr<Manager, void (*)(Manager*)> sInstance;
};
struct Self : EnemyBase {
    static const Type& type() { return TypeOf<Self>::get(); }
    void setUp();
#define X(S) void enter##S(unsigned char previous); void run##S();
    X(Wait) X(Call) X(Start) X(Order) X(Laugh) X(EnterEvent) X(Restart)
#undef X
    States<8> mMachine;                                             // 0x0ff0
    char _1210[8];
    std::shared_ptr<Model> mModel;                                  // 0x1218
    std::shared_ptr<Clips> mClips;                                  // 0x1228
    std::shared_ptr<Tailor> mTailor;                                // 0x1238
    std::shared_ptr<Materials> mMaterials;                          // 0x1248
    std::shared_ptr<Motion> mMotions[5];                            // 0x1258
    std::shared_ptr<Cutscene> mEvent;                               // 0x12a8
    char mDeadEvent[0x40];                                          // 0x12b8
};
static_assert(__builtin_offsetof(Self, mModel) == 0x1218 && __builtin_offsetof(Self, mDeadEvent) == 0x12b8, "");
extern const char* const cMotions[5];                               // 0x1b9bd98: "attack_order" and others

// family 0x058eb40 _ZN3per13piccolomaster4Self5setUpEv
__attribute__((used)) void Self::setUp() {
    if (isDone(at<Done*>(this, 0x250), 0)) { remove(this); return; }
    std::shared_ptr<File> file = mFile;
    std::weak_ptr<Self> self = sharedThis(this);
    {
        MODEL("SkeletalModelCom", "PiccoloMaster")
        mClips = makeClips(this, NAME("SkeletalAnimationCom"), mModel);
    }
    for (size_t i = 0; i < 5; i++) mMotions[i] = makeMotion(findMotion(file.get(), cMotions[i]), mClips->bones());
    mMaterials = makeMaterials(this, NAME("MaterialAnimation"), mModel);
    mMachine.setOwner(this);
    mMachine.set(0, "Wait", &Self::enterWait, &Self::runWait);
    mMachine.set(1, "Call", &Self::enterCall, &Self::runCall);
    mMachine.set(2, "AttackOrderStart", &Self::enterStart, &Self::runStart);
    mMachine.set(3, "AttackOrder", &Self::enterOrder, &Self::runOrder);
    mMachine.set(4, "Laugh", &Self::enterLaugh, &Self::runLaugh);
    mMachine.set(5, "EnterEvent", &Self::enterEnterEvent, &Self::runEnterEvent);
    mMachine.set(6, "mDeadEventReactionState", mDeadEvent);
    mMachine.set(7, "RestartEvent", &Self::enterRestart, &Self::runRestart);
    mTailor = makeTailor(this, mPlayer, mClips, MACHINE, NAME("ActorTailorPlayer"));
    {
        std::shared_ptr<File> texts = mFile;
        std::shared_ptr<Self> actor = cast(std::shared_ptr<Asked>(as<std::weak_ptr<Asked>>(weak_from())));
        const char* const label = "PiccoloMaster";
        std::shared_ptr<Talker> talker = appendTalker(this, NAME("EventChar"), label, texts, mClips);
        ask(talker.get(), [self](Began& info) { return isAsked(self, info); }, [self](Began& info) { return isAnswered(self, info); });
        mEvent = makeCutscene();
        mEvent->prepare(actor, NAME("PiccoloMaster"), talker);
        mEvent->setOnCall([self](Called& info) { called(self, info); });
        mEvent->setOnEnd([self](Ended& info) { ended(self, info); });
        expect((DeadEvent*)mDeadEvent, EventName(NAME("PiccoloMasterEnd")), mEvent);
    }
    {
        int inner = 0; (void)&inner;                                // guess: something lived here; it gives the two calls a landing pad of their own
        more();
        ready();
    }
}
__attribute__((used)) inline void otherTalker(std::shared_ptr<Talker>* out, Node* e, const Name& name, const char* const& label, const std::shared_ptr<File>& file, const std::shared_ptr<Clips>& clips) { *out = appendTalker(e, name, label, file, clips); }
}
}
