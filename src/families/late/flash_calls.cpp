// build: lto layer_pointers.cpp
// Functions that put a colour over the picture, together with a sound or a new step. Names are guesses.
#include "actor/std.h"
#include "ui/Part.h"
#include "ui/Rows.h"
#include "actor/PlayerManager.h"
#define USED __attribute__((used))
namespace flashcalls {
struct MessageLayer;                                                // the layer 0xd, as in layer_calls.cpp
struct FirstLayer;                                                  // the layer 0x1e
}
LAYER_POINTER(flashcalls::MessageLayer)
LAYER_POINTER(flashcalls::FirstLayer)
namespace flashcalls {
struct StepsAt { void change(unsigned char step) noexcept; char _0[0xd]; unsigned char mStep; };                 // 0x0e60c60
template <int N> struct StepsOf { void change(unsigned char step) noexcept; char _0[0xd]; unsigned char mStep; };      // the same for another screen: 0x0eaf610 (13), 0x0efa150 (1)
struct Anim : nn::ui2d::Animator {
    unsigned short length() const;                                  // 0x114c910
    bool isOver() const { return mFrame == (float)length(); }
    void restart() { setEnabled(true); playAuto(1.0f); }
};
__attribute__((always_inline)) inline void flashRow(int row, int how) { flash(Flashes::instance().row(row), how); }
inline void flash2(RowRef<Row24> row, int how) { flash(row, how); }        // the row is a copy of its own
bool isFlashDark();                                                 // 0x0f8c6a0
bool endFlash();                                                    // 0x0f8c2f0

void beforeLeave() noexcept;                                                 // 0x0f00ef0
USED void leave() {
    beforeLeave();
    flashRow(9, 0);
}
struct Game { USED void start(); void next(); char _0[0x14a40]; int m14a40; char _14a44[0x15961 - 0x14a44]; bool m15961; };
USED void Game::start() {
    if (m15961 || m14a40 == 1) next();
    else flashRow(5, 0);
}
struct Menu : ui::Part {                                            // steps at 0x80
    StepsAt& steps() { return *reinterpret_cast<StepsAt*>(reinterpret_cast<char*>(this) + 0x80); }
    template <class T> T& at(int offset) { return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset); }
    USED void open();
    USED void close();
    USED void back(unsigned char from);
    void m_e69970(bool, int) noexcept;
    void m_e6a520() noexcept;
    void m_e6d6f0() noexcept;
};
USED void Menu::open() {
    if (at<unsigned char>(0x8d) != 0x26) return;
    flashRow(8, 0);
    setVisible(true);
    at<StepsOf<1>>(0x80).change(at<unsigned char>(0x1251));             // another screen than the one of close()
}
USED void Menu::close() {
    if (FadeColours::instance()._50 != 0xf) return;
    steps().change(2);
    m_e69970(false, 0);
    m_e6a520();
    m_e6d6f0();
    flashRow(4, 2);
}
USED void cancel() {
    flash2(Flashes::instance().row(9), 0);
    Sounds::instance();
    playSound(SoundName{"SE_SY_CANCEL", 12}, nullptr, 1.0f, 1.0f);
}
USED void Menu::back(unsigned char from) {
    flash2(Flashes::instance().row(9), 0);
    if (from != 4 && !at<bool>(0x3f18)) {
        Sounds::instance();
        playSound(SoundName{"SE_SY_CANCEL", 12}, nullptr, 1.0f, 1.0f);
    }
}
struct MessageLayer : UiLayer { enum { cKind = 0xd }; char _8[0x80 - 8]; StepsOf<13> mSteps; };
struct FirstLayer : UiLayer { enum { cKind = 0x1e }; char _8[0x80 - 8]; StepsAt mSteps; };
// The game loads the counts of the layer again at the end: the lock is known outside. So the function that locks is not visible here.
Locked<MessageLayer> lockMessageInto(Screens& screens, int kind);
MAKER Locked<MessageLayer> lockMessage(Screens& screens, int kind) { return lockMessageInto(screens, kind); }
USED void flashMessage() {
    auto layer = lockMessage(Screens::instance(), MessageLayer::cKind);
    if (!layer) return;
    flash2(Flashes::instance().row(5), 0);
    layer.get()->mSteps.change(6);
}
USED bool flashFirst() {
    auto layer = lockLayer<FirstLayer>(Screens::instance(), FirstLayer::cKind);
    if (layer && layer.get()->mSteps.mStep == 5) {
        flash2(Flashes::instance().row(1), 0);
        return true;
    }
    return false;
}
struct Tabs {
    USED void close();
    char _0[0x88]; Anim* mOpen; char _90[0xb8 - 0x90]; Anim* mClose; char _c0[0x1ed - 0xc0]; unsigned char mStep; char _1ee[0x3f0 - 0x1ee];
    Anim* mA; char _3f8[0x408 - 0x3f8]; Anim* mB; char _410[0x420 - 0x410]; Anim* mC; char _428[0x438 - 0x428]; Anim* mD; bool m440;
};
inline PlayerManager& playerManager() {
    if (!PlayerManager::sInstance) PlayerManager::sInstance = std::unique_ptr<PlayerManager, void (*)(PlayerManager*)>(new PlayerManager, PlayerManager::destroy);
    return *PlayerManager::sInstance;
}
USED void Tabs::close() {
    if (mStep != 4) return;
    mOpen->setEnabled(false);
    mClose->setEnabled(true);
    mClose->stopAtEnd();
    if (mStep == 1 && m440) {
        mA->setEnabled(false);
        mB->setEnabled(true);
        mC->setEnabled(false);
        mD->setEnabled(false);
        mB->playAuto(1.0f);
        m440 = false;
    }
    flash2(Flashes::instance().row(0xd), 0);
    reinterpret_cast<bool*>(&playerManager())[0x510] = false;
}
struct Voice {                                                      // guess: one sound that is being played

    static void fade(void* source, int frames);                     // 0x10e98c0
    void* _0; void* mSource; char _10[0x58 - 0x10]; int mFade; char _5c[0xf0 - 0x5c]; unsigned char mKind;
};
struct Voices { std::vector<Voice*> mList; static Voices sInstance; };      // 0x1ca7ff0
struct Leaving {
    USED void m_e63ee0();
    void next();                                                    // 0x0e6d080
    char _0[0x988]; Anim* mAnim;
};
USED void Leaving::m_e63ee0() {
    if (!isFlashDark()) flash2(Flashes::instance().row(5), 0);
    Sounds::instance();
    for (Voice*& voice : Voices::sInstance.mList)
        if (voice->mSource && voice->mKind == 1) {
            voice->mFade = 30;
            if (voice->mSource) Voice::fade(voice->mSource, voice->mFade);
        }
    if (!mAnim->isOver()) next();
}
}
// family 0x0e68100 _ZN10flashcalls12flashMessageEv
// family 0x082d290 _ZN10flashcalls10flashFirstEv
// family 0x0f2e040 _ZN10flashcalls4Tabs5closeEv
// family 0x0e63ee0 _ZN10flashcalls7Leaving8m_e63ee0Ev
// family 0x0efa9e0 _ZN10flashcalls5leaveEv
// family 0x0f7ff90 _ZN10flashcalls4Game5startEv
// family 0x0f01490 _ZN10flashcalls4Menu4openEv
// family 0x0e60de0 _ZN10flashcalls4Menu5closeEv
// family 0x0f0dad0 _ZN10flashcalls6cancelEv
// family 0x0f22440 _ZN10flashcalls4Menu4backEh
