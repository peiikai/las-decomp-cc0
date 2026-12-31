// Objects that behave differently while an event runs. The classes are not known; all names are guesses.
#include "game/LoadManager.h"
#include "game/World.h"

struct Part;
void showParts(Part** begin, Part** end, bool visible);  // 0x0959db0

class PartsOwner {
public:
    virtual void _000(); virtual void _008(); virtual void _010(); virtual void _018(); virtual void _020(); virtual void _028(); virtual void _030(); virtual void _038();
    virtual void _040(); virtual void _048(); virtual void _050(); virtual void _058(); virtual void _060(); virtual void _068(); virtual void _070(); virtual void _078();
    virtual void _080(); virtual void _088(); virtual void _090(); virtual void _098(); virtual void _0a0(); virtual void _0a8(); virtual void _0b0(); virtual void _0b8();
    virtual void _0c0(); virtual void _0c8(); virtual void _0d0(); virtual void _0d8(); virtual void _0e0(); virtual void _0e8(); virtual void _0f0(); virtual void _0f8();
    virtual void _100(); virtual void _108(); virtual void _110(); virtual void _118(); virtual void _120(); virtual void _128(); virtual void _130();
    virtual void update();
    void restart();

    char _008_[0x288];
    std::vector<Part*> mParts;  // 0x290
};

// The parts show only while no event runs.
// 0x0947970 _ZN10PartsOwner7restartEv
void PartsOwner::restart() {
    bool isIdle = loadManager().isIdle();
    showParts(mParts.data(), mParts.data() + mParts.size(), false);
    if (isIdle) showParts(mParts.data(), mParts.data() + mParts.size(), true);
    update();
}

class Hideable {
public:
    virtual void _000(); virtual void _008(); virtual void _010(); virtual void _018(); virtual void _020(); virtual void _028(); virtual void _030(); virtual void _038(); virtual void _040(); virtual void _048(); virtual void _050(); virtual void _058(); virtual void _060(); virtual void _068(); virtual void _070(); virtual void _078(); virtual void _080(); virtual void _088(); virtual void _090(); virtual void _098(); virtual void _0a0(); virtual void _0a8(); virtual void _0b0(); virtual void _0b8(); virtual void _0c0(); virtual void _0c8(); virtual void _0d0(); virtual void _0d8(); virtual void _0e0(); virtual void _0e8(); virtual void _0f0(); virtual void _0f8(); virtual void _100(); virtual void _108(); virtual void _110(); virtual void _118(); virtual void _120(); virtual void _128(); virtual void _130(); virtual void _138(); virtual void _140(); virtual void _148(); virtual void _150(); virtual void _158(); virtual void _160(); virtual void _168(); virtual void _170(); virtual void _178(); virtual void _180(); virtual void _188(); virtual void _190(); virtual void _198(); virtual void _1a0(); virtual void _1a8(); virtual void _1b0(); virtual void _1b8(); virtual void _1c0(); virtual void _1c8(); virtual void _1d0(); virtual void _1d8(); virtual void _1e0(); virtual void _1e8(); virtual void _1f0(); virtual void _1f8(); virtual void _200(); virtual void _208(); virtual void _210(); virtual void _218(); virtual void _220(); virtual void _228(); virtual void _230(); virtual void _238(); virtual void _240(); virtual void _248(); virtual void _250(); virtual void _258(); virtual void _260(); virtual void _268(); virtual void _270(); virtual void _278(); virtual void _280(); virtual void _288(); virtual void _290(); virtual void _298(); virtual void _2a0(); virtual void _2a8(); virtual void _2b0(); virtual void _2b8(); virtual void _2c0(); virtual void _2c8(); virtual void _2d0(); virtual void _2d8(); virtual void _2e0(); virtual void _2e8(); virtual void _2f0(); virtual void _2f8(); virtual void _300(); virtual void _308(); virtual void _310(); virtual void _318(); virtual void _320(); virtual void _328(); virtual void _330(); virtual void _338(); virtual void _340(); virtual void _348(); virtual void _350(); virtual void _358(); virtual void _360(); virtual void _368(); virtual void _370(); virtual void _378(); virtual void _380(); virtual void _388(); virtual void _390(); virtual void _398(); virtual void _3a0(); virtual void _3a8(); virtual void _3b0(); virtual void _3b8(); virtual void _3c0(); virtual void _3c8(); virtual void _3d0(); virtual void _3d8(); virtual void _3e0(); virtual void _3e8(); virtual void _3f0(); virtual void _3f8(); virtual void _400(); virtual void _408(); virtual void _410(); virtual void _418();
    virtual void setVisible(bool visible);
};

// Shows an object again some time later, but not while an event runs.
class ShownLater {
public:
    void update();

    char _000[0x2f0];
    Hideable* mObject;     // 0x2f0
    char _2f8[0x10];
    float mSecondsLeft;    // 0x308
};
// 0x08b9540 _ZN10ShownLater6updateEv
void ShownLater::update() {
    float time = gSecondsPerFrame;
    if (!loadManager().isIdle()) return;
    if (mSecondsLeft > 0) {
        mSecondsLeft -= time;
        if (mSecondsLeft <= 0) {
            mSecondsLeft = 0;
            mObject->setVisible(loadManager().isIdle());
        }
    }
}
