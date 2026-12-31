// The values with which a sound at a place is played. All names are guesses.
#include <cstdint>

class SoundPlayer {
public:
    virtual void _00(); virtual void _08(); virtual void _10(); virtual void _18(); virtual void _20();
    virtual void _28(); virtual void _30(); virtual void _38();
    virtual void setVolume(float volume);  // 0x40
    virtual void _48();
    virtual void setNear(float distance);  // 0x50
    virtual void _58();
    virtual void setFar(float distance);   // 0x60
    virtual void _68(); virtual void _70(); virtual void _78(); virtual void _80();
    virtual void setVolumeCurve(int curve);  // 0x88
    virtual void _90();
    virtual void setPanCurve(int curve);     // 0x98
};

class PlacedSound {
public:
    void setVolume(float volume) noexcept { if (mPlayer) mPlayer->setVolume(volume); }
    void setNear(float distance) noexcept { if (mPlayer) mPlayer->setNear(distance); }
    void setFar(float distance) noexcept { if (mPlayer) mPlayer->setFar(distance); }
    void setVolumeCurve(int curve) noexcept { if (mPlayer) mPlayer->setVolumeCurve(curve); }
    void setPanCurve(int curve) noexcept { if (mPlayer) mPlayer->setPanCurve(curve); }

    void* _00;
    SoundPlayer* mPlayer;  // 0x08
};

struct SoundCurveParam {
    float mNear;            // 0x00
    float mVolume;          // 0x04
    float mFar;             // 0x08
    uint16_t mVolumeCurve;  // 0x0c
    uint16_t mPanCurve;     // 0x0e
};

// 0x08262e0 _Z11applyCurvesR11PlacedSoundRK15SoundCurveParam
void applyCurves(PlacedSound& sound, const SoundCurveParam& param) {
    sound.setNear(param.mNear);
    sound.setVolume(param.mVolume);
    sound.setFar(param.mFar);
    switch (param.mVolumeCurve) {
    case 0: sound.setVolumeCurve(0); break;
    case 1: sound.setVolumeCurve(1); break;
    case 2: sound.setVolumeCurve(2); break;
    case 3: sound.setVolumeCurve(3); break;
    default: sound.setVolumeCurve(0); break;
    }
    switch (param.mPanCurve) {
    case 0: sound.setPanCurve(0); break;
    case 1: sound.setPanCurve(1); break;
    case 2: sound.setPanCurve(2); break;
    case 3: sound.setPanCurve(3); break;
    default: sound.setPanCurve(0); break;
    }
}
