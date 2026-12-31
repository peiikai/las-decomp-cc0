#pragma once
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <vector>
#include <stdexcept>
#include <string.h>
#include "game/LoadManager.h"
#include "util/FixedString.h"
#include "util/StringView.h"

// The game's sound: music, jingles, effects and the ambience of the current zone.
// Names are guesses, except where an event handler's name gives them away.

// A playing sound of the sound library.
struct AudioStream {
    void stop(unsigned frames);                      // 0x10e98c0
    void pause(bool on, unsigned frames);            // 0x10e99e0
    int pauseState() const;                          // 0x10ea970
    void setVolume(float volume, unsigned frames);   // 0x10ea990
    void setPitch(float pitch);                      // 0x10ea9f0

    char _000[0x110];
    unsigned mSoundId;  // 0x110
};

// The archive with all sounds of the game, and what plays them.
class SoundBank {
public:
    static SoundBank& instance() {
        static SoundBank bank;  // 0x1caba28
        return bank;
    }
    unsigned findId(const ore::StringView& label) { return mArchive.findId(label.data()); }

private:
    struct Archive {
        Archive() noexcept;                  // 0x10dfde0
        unsigned findId(const char* label);  // 0x10e24a0
        char _000[0x610];
    };
    struct Player {
        Player() noexcept;  // 0x10e4ae0
        char _000[0x240];
    };

    SoundBank() noexcept {}
    ~SoundBank();  // 0x0fa2590

    Archive mArchive;         // 0x000
    Player mPlayer;           // 0x610
    void* mFile = nullptr;    // 0x850
    void* mHeap = nullptr;    // 0x858
    void* mBuffer = nullptr;  // 0x860
    bool mIsLoaded = false;   // 0x868
};

struct AudioTrack {
    enum : uint8_t { JINGLE = 4 };
    enum : uint8_t { ZONE = 1 };  // mKind, a guess
    void setFadeFrames(unsigned frames) { mFadeFrames = frames; }
    void pause(unsigned frames) {
        if (mStream) mStream->pause(true, frames);
    }
    void setOnStart(std::function<void()> callback) { mOnStart = callback; }
    void stop() {
        if (mStream) mStream->stop(mFadeFrames);
    }
    void setTrackVolume(float volume, int track, unsigned frames);  // 0x099e70

    void* _0;
    AudioStream* mStream;  // 0x08
    char _10[0x48];
    unsigned mFadeFrames;  // 0x58
    char _5c[4];
    std::function<void()> mOnStart;  // 0x60
    char _90[0x60];
    uint8_t mKind;         // 0xf0
    char _f1[3];
    uint8_t mFlags;        // 0xf4
    char _f5[3];
    unsigned mSoundId;     // 0xf8
    float mVolume;         // 0xfc
    float mPitch;          // 0x100
};

// Changes one track of the music with this id, in a range of players.
void setMusicVolumes(const std::unique_ptr<AudioTrack>* it, const std::unique_ptr<AudioTrack>* end, unsigned id, int track, float volume, unsigned frames);  // 0x009c330

// The music that is playing. The functions that take no `this` in the game are static here: their other callers are
// not written yet, so the build cannot see that there is only one player.
class MusicPlayer {
public:
    // True while a jingle holds the music back.
    bool isJingleActive() const {
        for (const auto& track : mWaiting) {
            if (track->mFlags & AudioTrack::JINGLE) return true;
        }
        for (const auto& track : mTracks) {
            if ((track->mFlags & AudioTrack::JINGLE) && (!track->mStream || !track->mStream->pauseState())) return true;
        }
        return false;
    }
    bool isKindActive(uint8_t kind) const {
        for (const auto& track : mWaiting) {
            if (track->mKind == kind) return true;
        }
        for (const auto& track : mTracks) {
            if (track->mKind == kind) return true;
        }
        return false;
    }
    void stopKind(uint8_t kind, unsigned frames) {
        for (const auto& track : mTracks) {
            if (track->mStream && track->mKind == kind) {
                track->setFadeFrames(frames);
                track->stop();
            }
        }
    }
    static void setVolume(float volume, unsigned frames);                        // 0x09b3a0
    void setTrackVolume(unsigned id, float volume, int track, unsigned frames) {
        setMusicVolumes(mTracks.data(), mTracks.data() + mTracks.size(), id, track, volume, frames);
    }
    static void stop(const ore::StringView& label, unsigned frames);                // 0x09b7b0
    static void setPitch(const ore::StringView& label, float pitch);                // 0x09c190
    static void setPitch(unsigned id, float pitch);                                 // 0x09c260

    char _000[0x9a8];
    std::vector<std::unique_ptr<AudioTrack>> mWaiting;  // 0x9a8
    std::vector<std::unique_ptr<AudioTrack>> mTracks;   // 0x9c0
};

struct AudioEffects {
    void setAux(int kind);    // 0x09c9e0
    void clearAux(int kind);  // 0x09ca60
};

struct SoundPlayer {
    AudioTrack* find(const ore::StringView& label);  // 0x0ae020
};

class AudioSystem {
public:
    static AudioSystem& instance() {
        static AudioSystem system;
        return system;
    }

    unsigned findSoundId(const ore::StringView& label);  // 0x0806cf0
    void playZoneAmbience(const ore::StringView& label, int channel, float volume);                      // 0x09f980
    AudioTrack* playJingle(const ore::StringView& label, bool now, int channel, int flags, float volume);       // 0x09fd60

    // `this` is not used by these; the linker removed it.
    static AudioTrack* playZoneMusic(bool stopOther);                                    // 0x0a6790
    static bool isPrepared(const ore::StringView& label);                                // 0x09bc70
    static bool isPlaying(const ore::StringView& label);                                 // 0x09bd80
    static bool isWaiting(const ore::StringView& label);                                 // 0x09ba40
    static bool isStarting(const ore::StringView& label);                                // 0x09bb60
    static long samplePosition(const ore::StringView& label);                            // 0x09c3c0
    static int sampleRate(const ore::StringView& label);                                 // 0x09c4c0
    static void onGameOver();                                                            // 0x0a7040
    static void playZone();                                                              // 0x0a70a0
    static void stopZoneMusic();                                                         // 0x0a6510
    static void stopZoneAmbience();                                                      // 0x0a6610
    static void stopAllMusic(unsigned frames);                                           // 0x09b550
    static void playAmbience(const ore::StringView& label, const ore::StringView& group);  // 0x0a6180
    static void playSystemSound(const ore::StringView& label, void* source, float volume, float pitch);  // 0x0a57e0
    static void stopWindAmbience(unsigned frames);                                       // 0x0a64d0
    static void setSoundVolume(const ore::StringView& label, float volume, unsigned frames);  // 0x0adef0
    static void stopSounds(unsigned frames);                                             // 0x0adab0

    char _0[0x40];
    AudioEffects mEffects;       // 0x40
    char _41[0xf];
    SoundPlayer mSounds;         // 0x50
    char _51[0x586f];
    MusicPlayer mMusic;          // 0x58c0
    char _6298[0x3000];
    FixedString<64> mZoneAmbience;  // 0x9298

private:
    AudioSystem();   // 0x09d3b0
    ~AudioSystem();  // 0x09d220
};

extern MusicPlayer gMusicPlayer;  // 0x1ca7630, the player inside the sound system
extern bool gWindAmbienceStopped;  // 0x1caa8fa
