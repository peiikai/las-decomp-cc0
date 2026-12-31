// build: lto
// Actions of the player while he fishes: each one starts his clip and gives the rod and the line their own steps. Names are guesses.
#include "actor/std.h"
#include "actor/World.h"
#include "actor/Mover.h"
#include "util/StringView.h"
#define KEEP __attribute__((used))
struct Motions { void play(int clip, float blend, bool again); };   // 0x0ded130
struct Tackle : per::Middle {};
struct Rod : Tackle { char _44[0x790 - 0x44]; int mStep; };    // 0x790
struct Line : Tackle { char _44[0x760 - 0x44]; int mStep; };   // 0x760
struct Player {
    const Vector3f& position() const { if (mBody) return mBody->position(); return cOrigin; }
    char _0000[0x80];
    const Component* mBody;                                         // 0x80
    char _0088[0x1568 - 0x88];
    Motions* mMotions;                                              // 0x1568
};
struct SoundPlayer {                                                // 0x1ca1d70, nothing of it is read here
    SoundPlayer();                                                  // 0x009d3b0
    ~SoundPlayer();                                                 // 0x009d220
    static SoundPlayer& instance() { static SoundPlayer sInstance; return sInstance; }
    static void playAt(const ore::StringView& name, const Vector3f& where, void* handle, float volume, float pitch);     // 0x00a5c70
    void play(const ore::StringView& name, const Vector3f& where, void* handle) { playAt(name, where, handle, 1.0f, 1.0f); }
};
inline bool isThere(std::shared_ptr<Tackle> p) { return p && !(p->mFlags & Object::cDead); }
struct Fishing {
    template <int CLIP, int LINE, int ROD> KEEP void start() {
        mPlayer->mMotions->play(CLIP, 1.0f / 15, false);
        std::shared_ptr<Line> line = mLine.lock();
        if (isThere(line)) line->mStep = LINE;
        std::shared_ptr<Rod> rod = mRod.lock();
        if (isThere(rod)) rod->mStep = ROD;
    }
    template <int CLIP, int LINE, int ROD, class REEL> KEEP void startReel() {
        mPlayer->mMotions->play(CLIP, 1.0f / 15, false);
        std::shared_ptr<Line> line = mLine.lock();
        if (isThere(line)) line->mStep = LINE;
        std::shared_ptr<Rod> rod = mRod.lock();
        if (isThere(rod)) rod->mStep = ROD;
        SoundPlayer::instance().play(REEL::name(), mPlayer->position(), mSound);
    }
    char _000[0x30];
    std::weak_ptr<Rod> mRod;                                        // 0x30
    std::weak_ptr<Line> mLine;                                      // 0x40
    char _050[0x10];
    char mSound[0x4c8 - 0x60];                                      // 0x60
    Player* mPlayer;                                                // 0x4c8
};
struct Slow { static ore::StringView name() { return "SE_PL_FISHING_REEL_SPEED1"; } };
struct Fast { static ore::StringView name() { return "SE_PL_FISHING_REEL_SPEED2"; } };
template void Fishing::start<0x124, 4, 4>(); template void Fishing::start<0x124, 5, 4>(); template void Fishing::start<0x12a, 14, 12>();
template void Fishing::start<0x12c, 14, 13>(); template void Fishing::start<0x12f, 14, 14>();
template void Fishing::startReel<291, 6, 6, Slow>();
template void Fishing::startReel<290, 7, 5, Fast>();
template void Fishing::startReel<297, 12, 11, Slow>();
template void Fishing::startReel<296, 13, 10, Fast>();
// family 0x0db33e0 _ZN7Fishing5startILi292ELi4ELi4EEEvv
// family 0x0db36a0 _ZN7Fishing5startILi292ELi5ELi4EEEvv
// family 0x0db4ff0 _ZN7Fishing5startILi298ELi14ELi12EEEvv
// family 0x0db5380 _ZN7Fishing5startILi300ELi14ELi13EEEvv
// family 0x0db56e0 _ZN7Fishing5startILi303ELi14ELi14EEEvv
// family 0x0db3960 _ZN7Fishing9startReelILi291ELi6ELi6E4SlowEEvv
// family 0x0db3cb0 _ZN7Fishing9startReelILi290ELi7ELi5E4FastEEvv
// family 0x0db49b0 _ZN7Fishing9startReelILi297ELi12ELi11E4SlowEEvv
// family 0x0db4cd0 _ZN7Fishing9startReelILi296ELi13ELi10E4FastEEvv
