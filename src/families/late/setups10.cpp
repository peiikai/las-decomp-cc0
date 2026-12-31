// Set-up of the fairy: it looks at the mood of the stage and starts its music. In a file of its own, because the exception paths
// of the functions in setups4.cpp come out in another order with it there. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/SetUp.h"
#define USED __attribute__((used))

namespace field {
struct Stage { virtual ~Stage(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual unsigned char mood(); };
struct Holder { char _0[0x208]; Stage* mStage; };
struct Level;
void holderOf(NOESCAPE std::shared_ptr<Holder>* out, Level* level);                // 0x001b730
MAKER std::shared_ptr<Holder> holderOf(Level* level) { std::shared_ptr<Holder> made; holderOf(&made, level); return made; }
struct Sound { char _0[0xf0]; unsigned char mGroup; };
struct Players {                                                    // PlayerManager once more, with run counts of its own
    Players();                                                      // 0x0007370
    static void destroy(Players* p);                                // 0x001bcf0
    static Players& instance() {
        if (!sInstance) {
            sInstance.reset(new Players);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    char _0[0x4a8];
    Level* mLevel;                                                  // 0x4a8
    char _4b0[0x6c0 - 0x4b0];
    static std::unique_ptr<Players, void (*)(Players*)> sInstance;  // 0x1c97188
};
struct Sounds {
    Sounds();                                                       // 0x009d3b0
    ~Sounds();                                                      // 0x009d220
    static Sounds& instance() {
        static Sounds sounds;                                       // 0x1ca1d70, guard 0x1cab240
        return sounds;
    }
    Sound* playMusic(const Name& name, float fade, bool a, bool b, int c);         // 0x009fd60
    char _0[0x64d0];
};
struct Fairy44 : Self<44> {
    std::shared_ptr<Part<44>> mPart;                                // 0x2a8
    bool mIsHappy;                                                  // 0x2b8
    void setUp();
};
// family 0x09c9b20 _ZN5field7Fairy445setUpEv
USED void Fairy44::setUp() {
    std::shared_ptr<Init<44>> init = addDeferredInit<44>(this, Name("DeferredInit", 12));
    mPart = addPart<Part<44>>(this, Name("Npc", 3));
    if (!mPart) {
        destroy(this);
        return;
    }
    std::shared_ptr<After<Loaded<44>>::Ending> loading = mPart->mLoading;
    After<Loaded<44>>::endOf(loading, Ready<44>{init});
    Stage* stage = holderOf(Players::instance().mLevel)->mStage;
    mIsHappy = stage->mood() == 3;
    if (mIsHappy) {
        Sound* sound = Sounds::instance().playMusic(Name("BGM_FAIRY", 9), 0.0f, false, false, 0);
        if (sound) sound->mGroup = 4;
    }
}
}
