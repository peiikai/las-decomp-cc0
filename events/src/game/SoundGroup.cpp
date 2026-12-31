// Sounds that are stopped together. Names are guesses.
#include <list>
#include <memory>

class PlayingSound {
public:
    void stop();  // 0x103b8c0
};

class SoundGroup {
public:
    void stopAll();  // 0x082a7c0

    void* _00;
    std::list<std::shared_ptr<PlayingSound>> mSounds;  // 0x08
    char _20[0x18];
    std::shared_ptr<struct SoundFile> mCurrent;             // 0x38
};

// 0x082a7c0 _ZN10SoundGroup7stopAllEv
void SoundGroup::stopAll() {
    for (std::shared_ptr<PlayingSound> sound : mSounds) sound->stop();
    mSounds.clear();
    mCurrent.reset();
}

struct SoundOwner {
    void stopSounds();

    char _000[0x400];
    std::unique_ptr<SoundGroup, void (*)(SoundGroup*)> mSounds;  // 0x400
};

// 0x0861620 _ZN10SoundOwner10stopSoundsEv
void SoundOwner::stopSounds() {
    if (!mSounds) return;
    mSounds->stopAll();
    mSounds.reset();
}
