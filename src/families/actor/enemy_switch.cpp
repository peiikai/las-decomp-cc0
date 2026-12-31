// Asks for a switch of a boss event: the number comes from the event file ("switchIndex"). Names are guesses, the text is from the game.
// build: lto ../lib/types.cpp
#include "actor/std.h"
namespace std { inline namespace __1 {}}
#include "actor/Ui.h"

// Made on first use (guess: the state of the game's settings); see game/PanelDungeon.h.
struct Global {
    Global();                                    // 0xcdf1c0
    ~Global();                                   // 0xcdf010
    char _0[0x15e0];
    unsigned char mChoice;                       // 0x15e0
    char _15e1[0x33f];
    static std::unique_ptr<Global> sInstance;    // 0x1cb9fb8
    static Global& instance() { if (!sInstance) sInstance.reset(new Global); return *sInstance; }
};
bool isSecond(unsigned char choice);             // 0xce4d80

// Four switches of an object: each names a flag of the save data, the level or the room.
struct Switches {
    char _0[0x78];
    unsigned char mKind[4];                      // 0x78, 4: none
    unsigned short mFlag[4];                     // 0x7c
    static bool isValid(int i) { return i >= 0 && i < 4; }
    bool isOn(long i) const;                     // 0x23490
};

namespace per {
struct Step { const char* mNode; };              // the file's data for the step begins at 0x28
inline const Switches* switchesOf(const Enemy& a) { return *(const Switches* const*)((const char*)&a + 0x250); }

struct SwitchEvent : Event { __attribute__((used)) int getSwitch(const Step& from) const; };
// family 0x016cbc0 _ZNK3per11SwitchEvent9getSwitchERKNS_4StepE
int SwitchEvent::getSwitch(const Step& from) const {
    if (!isActorAlive()) return 0;
    int i = getInt(Params{from.mNode + 0x28}, Name("switchIndex", 11));
    if (!Switches::isValid(i)) return 0;
    if (Global::instance().mChoice) return isSecond(Global::instance().mChoice) ? 3 : 2;
    const Switches* switches = switchesOf(*mActor);
    if (!switches || switches->mKind[i] == 4) return 0;
    return switches->isOn(i);
}
}
