// The event (cutscene) of a boss: which file it plays, who takes part and what happens at its end.
// All names are guesses; offsets are from the game (0x0169e80 creates the object and shows every member).
// Include "actor/std.h" first.
#pragma once
#include <string.h>
#include <stdexcept>
#include <unordered_map>
#include <vector>
#include "actor/Callbacks.h"
#include "actor/Resources.h"

struct SoundPlayer { virtual ~SoundPlayer(); virtual void v2(); virtual void v3(); virtual int start(const std::function<void()>& f); virtual void stop(int handle); };
struct SoundManager {                            // see lib/linked.cpp
    SoundManager();                              // 0x081c100
    static void destroy(SoundManager* p);        // 0x081c430
    static SoundManager& instance() {
        if (!sInstance) {
            sInstance.reset(new SoundManager);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    char _0[0x90];
    SoundPlayer* mPlayer;                        // 0x90
    char _98[0x148];
    static std::unique_ptr<SoundManager, void (*)(SoundManager*)> sInstance;         // 0x1cb24d8
};

// Text with a fixed capacity that can grow (the parts of engine/FixedString.h that are used here).
template <size_t N> struct Text {
    Text() : mText(), mLength(0) {}
    Text(const char* s) : mText(), mLength(0) { assign(s, __builtin_strlen(s)); }
    void assign(const char* text, size_t length) {
        if (length >= N) throw std::length_error("Length error.");
        mLength = length;
        if (length) memcpy(mText, text, length);
        mText[mLength] = '\0';
    }
    void assign(const Name& name) {
        size_t length = name.size();
        if (length >= N) throw std::length_error("Length error.");
        mLength = length;
        if (length) memcpy(mText, name.data(), length);
        mText[mLength] = '\0';
    }
    void append(const char* text, size_t length) {
        if (mLength + length >= N) throw std::length_error("Length error.");
        if (length) memcpy(mText + mLength, text, length);
        mLength += length;
        mText[mLength] = '\0';
    }
    template <class... A> void format(const Name& pattern, const A&... a);       // 0x016bb30

    char mText[N];
    size_t mLength;
};

template <size_t N> inline Text<N>& operator<<(Text<N>& a, const Name& b) { a.append(b.data(), b.size()); return a; }

struct Params;
struct DeferredInit : Object {};
struct Part { void* _0; std::weak_ptr<Object> mOwner; };

namespace per {
struct Enemy : Kind<Enemy, Actor> {
    Part*& part(size_t i);                       // 0x0022780
    char _de[0x100 - 0xde];
    std::vector<Part*> mParts;                   // 0x100
};
struct Shown : Kind<Shown, Actor> {              // what the enemy is made of
    char _de[0x4a7 - 0xde];
    bool mIsInEvent;                             // 0x4a7
};
struct Talker : Object {
    char _44[0x310 - 0x44];
    Text<64> mLabel;                             // 0x310
    char _358[0x400 - 0x358];
    std::function<void(int)> mOnStart;           // 0x400
    std::function<void(bool)> mOnEnd;            // 0x430

    void setOnStart(std::function<void(int)> f) { mOnStart = f; }
    void setOnEnd(std::function<void(bool)> f) { mOnEnd = f; }
};
struct Ended; struct Done; struct Visible;       // what the callbacks get, not known
struct Flow; struct Player;
struct EventFile { std::shared_ptr<Flow> mFlow; void* mData; };
extern const std::function<void(Done&)> cNothing;                                    // 0x1cad2f0

struct Event {                                   // 0x1e0 bytes
    void prepare(const std::shared_ptr<Enemy>& actor, const Name& name, const Name& label, const std::shared_ptr<Talker>& talker);
    bool isActorAlive() const;                   // 0x015e2a0, matched in lib/linked.cpp
    bool isOtherAlive() const;                   // 0x015e3a0
    bool isInPlayerGroup() const;                // 0x015d730
    void endAndCall(const std::function<void(Done&)>& whenDone);                                     // 0x0201b10, in enemy_event_done.cpp
    void addOther(unsigned id, const std::weak_ptr<Talker>& other) noexcept;                         // 0x0163d70
    void stopPlaying();                          // 0x015e330, matched in lib/small.cpp
    bool start(const std::shared_ptr<::Actor>& target, int mode);                                    // 0x015dbe0; the mode is stored as a byte
    bool play(const std::shared_ptr<::Actor>& target, const std::function<void()>& onEnd, int mode); // 0x015d860
    void finish(const std::function<void()>& onEnd);
    INL void showBar();
    void showUi(const Params& from);
    static bool areSet(const void* a, const void* b) { return a && b; }
    bool hasFile() const { return areSet(mFile.mFlow.get(), mFile.mData); }
    void onFile(const ResourceHandle& file, DeferredInit* init);

    std::shared_ptr<Enemy> mActor;               // 0x000
    Text<32> mName;                              // 0x010
    std::shared_ptr<Talker> mTalker;             // 0x038
    std::function<void(Ended&)> mOnDead;         // 0x050
    CallbackList<std::function<void(Ended&)>> mOnStart;          // 0x080
    CallbackList<std::function<void(Ended&)>> mOnEnd;            // 0x098
    std::unordered_map<unsigned, std::weak_ptr<Talker>> mOthers; // 0x0b0
    int _d8 = 0;
    std::weak_ptr<Object> _e0;
    int _f0 = 0;
    std::weak_ptr<Object> _f8;
    std::vector<std::weak_ptr<Shown>> mShown;    // 0x108
    int mNumber = 0;                             // 0x120
    std::function<void(Done&)> mOnDone = cNothing;               // 0x130
    bool mIsStarted = false;                     // 0x160
    std::function<void(Visible&)> mOnVisibility; // 0x170
    std::shared_ptr<Player> mPlayer;             // 0x1a0
    EventFile mFile = {};                        // 0x1b0
    std::shared_ptr<Flow> mFlow;                 // 0x1c8
    int mSound = 0;                              // 0x1d8
};
}
