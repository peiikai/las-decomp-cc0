// Actors that go on when a sound has ended: the forms of lib/sound.cpp for a sound the actor keeps itself and for one that belongs to
// a part that may be gone. All names are guesses; the offsets are parameters.
// build: lto
#include <deque>
#include <memory>
#include "lib/actor.h"

struct KeptSound;                                    // what is played, PlayedSound of lib/sound.cpp (a name of its own for its own counts)
struct Player { bool isPlaying(const std::shared_ptr<KeptSound>& s) noexcept; };           // 0x81aac0
struct Scene {                                         // one entry of the manager's list
    std::shared_ptr<Player> getPlayer() const { return mPlayer; }
    char _0[0x60];
    std::shared_ptr<Player> mPlayer;                   // 0x60
};
struct SoundManager {                                  // see lib/sound.cpp
    SoundManager();                                    // 0x81c100
    static void destroy(SoundManager* p);              // 0x81c430
    static SoundManager& instance() {
        if (!sInstance) {
            sInstance.reset(new SoundManager);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    bool isPlaying(const std::shared_ptr<KeptSound>& s) {
        if (mScenes.empty()) return false;
        return mScenes.front()->getPlayer()->isPlaying(s);
    }
    char _0[0x1a8];
    std::deque<std::shared_ptr<Scene>> mScenes;        // 0x1a8
    char _1d8[8];
    static std::unique_ptr<SoundManager, void (*)(SoundManager*)> sInstance;         // 0x1cb24d8
};

namespace per {
struct Waiting {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b(); virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void onPlayed();                           // 0xc0
    virtual void onLoaded();                           // 0xc8
};
// The actor keeps the sound itself.
template <int AT> struct Humming : Waiting {
    char _8[AT - 8];
    std::shared_ptr<KeptSound> mSound;
    void waitForPlayed(); void waitForLoaded();
};
template <int AT> __attribute__((used)) void Humming<AT>::waitForPlayed() { if (!SoundManager::instance().isPlaying(mSound)) onPlayed(); }
template <int AT> __attribute__((used)) void Humming<AT>::waitForLoaded() { if (!SoundManager::instance().isPlaying(mSound)) onLoaded(); }

// The sound belongs to another object that may be gone, which counts as ended.
struct Voice : Object {
    std::shared_ptr<KeptSound> getSound() const { return mSound; }
    char _44[0x128 - 0x44];
    std::shared_ptr<KeptSound> mSound;               // 0x128
};
inline bool isGone(std::shared_ptr<Voice> p) { return !p || (p->mFlags & 0x40000000); }
template <int N> struct Listening : Waiting {
    char _8[0x2a0];
    std::shared_ptr<Voice> mSpeaker;                 // 0x2a8
    void waitForPlayed(); void waitForLoaded();
};
template <int N> __attribute__((used)) void Listening<N>::waitForPlayed() {
    SoundManager& manager = SoundManager::instance();
    if (isGone(mSpeaker) || !manager.isPlaying(mSpeaker->getSound())) onPlayed();
}
template <int N> __attribute__((used)) void Listening<N>::waitForLoaded() {
    SoundManager& manager = SoundManager::instance();
    if (isGone(mSpeaker) || !manager.isPlaying(mSpeaker->getSound())) onLoaded();
}
template struct Listening<0>;
template struct Humming<0x11e8>;
template struct Humming<0x14e0>;
template struct Humming<0x1648>;
template struct Humming<0x1570>;
template struct Humming<0x16d0>;
template struct Humming<0x2d8>;
template struct Humming<0x500>;
template struct Humming<0x458>;
template struct Humming<0x3b0>;
}
// family 0x0a94be0 _ZN3per9ListeningILi0EE13waitForPlayedEv
// family 0x0a94e10 _ZN3per9ListeningILi0EE13waitForLoadedEv
// family 0x02593a0 _ZN3per7HummingILi4584EE13waitForPlayedEv
// family 0x02594f0 _ZN3per7HummingILi4584EE13waitForLoadedEv
// family 0x05479b0 _ZN3per7HummingILi5344EE13waitForPlayedEv
// family 0x0547b00 _ZN3per7HummingILi5344EE13waitForLoadedEv
// family 0x05fdb50 _ZN3per7HummingILi5704EE13waitForPlayedEv
// family 0x05fdca0 _ZN3per7HummingILi5704EE13waitForLoadedEv
// family 0x0cf0fb0 _ZN3per7HummingILi5488EE13waitForPlayedEv
// family 0x0cf1100 _ZN3per7HummingILi5488EE13waitForLoadedEv
// family 0x0d0a120 _ZN3per7HummingILi5840EE13waitForPlayedEv
// family 0x0039420 _ZN3per7HummingILi728EE13waitForPlayedEv
// family 0x0039560 _ZN3per7HummingILi728EE13waitForLoadedEv
// family 0x0b36080 _ZN3per7HummingILi1280EE13waitForPlayedEv
// family 0x0b361c0 _ZN3per7HummingILi1280EE13waitForLoadedEv
// family 0x0b69bf0 _ZN3per7HummingILi1112EE13waitForPlayedEv
// family 0x0b69d30 _ZN3per7HummingILi1112EE13waitForLoadedEv
// family 0x0cd2100 _ZN3per7HummingILi944EE13waitForPlayedEv
