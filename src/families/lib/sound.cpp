// build: lto
// Actors that wait for a sound or a piece of music to end. All names are guesses.
#include <deque>
#include <memory>

#define KEEP __attribute__((used))

struct PlayedSound;                                    // what is played
struct Player {
    bool isPlaying(const std::shared_ptr<PlayedSound>& s) noexcept;      // 0x81aac0
};
struct Scene {                                   // one entry of the manager's list
    std::shared_ptr<Player> getPlayer() const { return mPlayer; }
    char _0[0x60];
    std::shared_ptr<Player> mPlayer;             // 0x60
};
struct SoundManager {
    SoundManager();                              // 0x81c100
    static void destroy(SoundManager* p);        // 0x81c430
    static SoundManager& instance() {
        if (!sInstance) {
            sInstance.reset(new SoundManager);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    bool isPlaying(std::shared_ptr<PlayedSound> s) {
        if (mScenes.empty()) return false;
        return mScenes.front()->getPlayer()->isPlaying(s);
    }
    char _0[0x1a8];
    std::deque<std::shared_ptr<Scene>> mScenes;  // 0x1a8
    char _1d8[8];
    static std::unique_ptr<SoundManager, void (*)(SoundManager*)> sInstance;         // 0x1cb24d8
};

namespace per {
template <int AT> struct Part { char _0[AT]; std::shared_ptr<PlayedSound> mSound; };
// AT: where the actor keeps its part; SOUND_AT: where the part keeps the sound.
template <int AT, int SOUND_AT> struct Sounding {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b(); virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void onPlayed();                     // 0xc0
    virtual void onLoaded();                     // 0xc8
    char _8[AT - 8];
    Part<SOUND_AT>* mPart;
    void waitForPlayed();
    void waitForLoaded();
};
template <int AT, int S> KEEP void Sounding<AT, S>::waitForPlayed() { if (!SoundManager::instance().isPlaying(mPart->mSound)) onPlayed(); }     // 0x15fc60
template <int AT, int S> KEEP void Sounding<AT, S>::waitForLoaded() { if (!SoundManager::instance().isPlaying(mPart->mSound)) onLoaded(); }     // 0x15fe20
template struct Sounding<0x14d8, 0x38>;
template struct Sounding<0x1560, 0x38>;
template struct Sounding<0x1960, 0x38>;
template struct Sounding<0x1800, 0x38>;
template struct Sounding<0x1768, 0x38>;
template struct Sounding<0x1728, 0x38>;
template struct Sounding<0x1730, 0x38>;
template struct Sounding<0x1790, 0x38>;
template struct Sounding<0x18a8, 0x38>;
template struct Sounding<0x1778, 0x38>;
template struct Sounding<0x17f0, 0x38>;
template struct Sounding<0x1438, 0x38>;
template struct Sounding<0x1718, 0x38>;
template struct Sounding<0x1470, 0x38>;
template struct Sounding<0x12a8, 0x38>;
template struct Sounding<0x1be8, 0x38>;
template struct Sounding<0x1670, 0x38>;
template struct Sounding<0x13f0, 0x38>;
template struct Sounding<0x12a0, 0x38>;
template struct Sounding<0x1648, 0x38>;
template struct Sounding<0x1a38, 0x38>;
template struct Sounding<0x2a8, 0x128>;
template struct Sounding<0x3b0, 0x128>;
template struct Sounding<0x390, 0x128>;
template struct Sounding<0x410, 0x128>;
template struct Sounding<0x480, 0x128>;
template struct Sounding<0x3e0, 0x128>;
template struct Sounding<0x418, 0x128>;
template struct Sounding<0x380, 0x128>;
}


// Matched against the game (one address of each family):
// family 0x0a326d0 _ZN3per8SoundingILi680ELi296EE13waitForLoadedEv
// family 0x0a32510 _ZN3per8SoundingILi680ELi296EE13waitForPlayedEv
// family 0x0b10e00 _ZN3per8SoundingILi992ELi296EE13waitForLoadedEv
// family 0x0b10c40 _ZN3per8SoundingILi992ELi296EE13waitForPlayedEv
// family 0x0317c10 _ZN3per8SoundingILi5936ELi56EE13waitForLoadedEv
// family 0x0317a50 _ZN3per8SoundingILi5936ELi56EE13waitForPlayedEv
// family 0x0bfbe50 _ZN3per8SoundingILi896ELi296EE13waitForLoadedEv
// family 0x0bfbc90 _ZN3per8SoundingILi896ELi296EE13waitForPlayedEv
// family 0x0a70130 _ZN3per8SoundingILi944ELi296EE13waitForLoadedEv
// family 0x0a6ff70 _ZN3per8SoundingILi944ELi296EE13waitForPlayedEv
// family 0x0667db0 _ZN3per8SoundingILi4768ELi56EE13waitForLoadedEv
// family 0x0667bf0 _ZN3per8SoundingILi4768ELi56EE13waitForPlayedEv
// family 0x05901c0 _ZN3per8SoundingILi4776ELi56EE13waitForLoadedEv
// family 0x0590000 _ZN3per8SoundingILi4776ELi56EE13waitForPlayedEv
// family 0x0654c70 _ZN3per8SoundingILi5104ELi56EE13waitForLoadedEv
// family 0x0654ab0 _ZN3per8SoundingILi5104ELi56EE13waitForPlayedEv
// family 0x042f740 _ZN3per8SoundingILi5176ELi56EE13waitForLoadedEv
// family 0x042f580 _ZN3per8SoundingILi5176ELi56EE13waitForPlayedEv
// family 0x04eb950 _ZN3per8SoundingILi5232ELi56EE13waitForLoadedEv
// family 0x04eb790 _ZN3per8SoundingILi5232ELi56EE13waitForPlayedEv
// family 0x015fe20 _ZN3per8SoundingILi5336ELi56EE13waitForLoadedEv
// family 0x015fc60 _ZN3per8SoundingILi5336ELi56EE13waitForPlayedEv
// family 0x018cd90 _ZN3per8SoundingILi5472ELi56EE13waitForLoadedEv
// family 0x018cbd0 _ZN3per8SoundingILi5472ELi56EE13waitForPlayedEv
// family 0x06d4280 _ZN3per8SoundingILi5704ELi56EE13waitForLoadedEv
// family 0x06d40c0 _ZN3per8SoundingILi5704ELi56EE13waitForPlayedEv
// family 0x061e660 _ZN3per8SoundingILi5744ELi56EE13waitForLoadedEv
// family 0x061e4a0 _ZN3per8SoundingILi5744ELi56EE13waitForPlayedEv
// family 0x04b8d90 _ZN3per8SoundingILi5912ELi56EE13waitForLoadedEv
// family 0x04b8bd0 _ZN3per8SoundingILi5912ELi56EE13waitForPlayedEv
// family 0x027e5c0 _ZN3per8SoundingILi5928ELi56EE13waitForLoadedEv
// family 0x027e400 _ZN3per8SoundingILi5928ELi56EE13waitForPlayedEv
// family 0x026a9d0 _ZN3per8SoundingILi5992ELi56EE13waitForLoadedEv
// family 0x026a810 _ZN3per8SoundingILi5992ELi56EE13waitForPlayedEv
// family 0x03e4d30 _ZN3per8SoundingILi6008ELi56EE13waitForLoadedEv
// family 0x03e4b70 _ZN3per8SoundingILi6008ELi56EE13waitForPlayedEv
// family 0x038b760 _ZN3per8SoundingILi6032ELi56EE13waitForLoadedEv
// family 0x038b5a0 _ZN3per8SoundingILi6032ELi56EE13waitForPlayedEv
// family 0x03f9860 _ZN3per8SoundingILi6128ELi56EE13waitForLoadedEv
// family 0x03f96a0 _ZN3per8SoundingILi6128ELi56EE13waitForPlayedEv
// family 0x0212090 _ZN3per8SoundingILi6144ELi56EE13waitForLoadedEv
// family 0x0211ed0 _ZN3per8SoundingILi6144ELi56EE13waitForPlayedEv
// family 0x03bf5b0 _ZN3per8SoundingILi6312ELi56EE13waitForLoadedEv
// family 0x03bf3f0 _ZN3per8SoundingILi6312ELi56EE13waitForPlayedEv
// family 0x01fbcb0 _ZN3per8SoundingILi6496ELi56EE13waitForLoadedEv
// family 0x01fbaf0 _ZN3per8SoundingILi6496ELi56EE13waitForPlayedEv
// family 0x0731460 _ZN3per8SoundingILi6712ELi56EE13waitForLoadedEv
// family 0x07312a0 _ZN3per8SoundingILi6712ELi56EE13waitForPlayedEv
// family 0x05de000 _ZN3per8SoundingILi7144ELi56EE13waitForLoadedEv
// family 0x05dde40 _ZN3per8SoundingILi7144ELi56EE13waitForPlayedEv
// family 0x0a98cd0 _ZN3per8SoundingILi912ELi296EE13waitForLoadedEv
// family 0x0a98b10 _ZN3per8SoundingILi912ELi296EE13waitForPlayedEv
// family 0x0aa35c0 _ZN3per8SoundingILi1040ELi296EE13waitForLoadedEv
// family 0x0aa3400 _ZN3per8SoundingILi1040ELi296EE13waitForPlayedEv
// family 0x0b91570 _ZN3per8SoundingILi1048ELi296EE13waitForLoadedEv
// family 0x0b913b0 _ZN3per8SoundingILi1048ELi296EE13waitForPlayedEv
// family 0x0abf8a0 _ZN3per8SoundingILi1152ELi296EE13waitForLoadedEv
// family 0x0abf6e0 _ZN3per8SoundingILi1152ELi296EE13waitForPlayedEv
