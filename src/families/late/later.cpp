// Functions that start something (a screen, a fade) and go on when it is over. Names are guesses.
// build: lto
#include "actor/std.h"
namespace std { inline namespace __1 {}}
#include "ui/Later.h"
#include "actor/PlayerManager.h"
#include "actor/StateTable.h"
#define USED __attribute__((used))
#define KEPT __attribute__((noinline))                             // has a user below, so the result is handed over as in the game
namespace ui {
void m_f88ef0();
void m_f89690(bool late);
struct Slot { unsigned char m0; char _1[0x4080 - 1]; };
struct Title {
    USED void m_e63950(); void m_e64f00(); void m_e66ce0(); void m_e68a10(); void m_e670c0();
    void next1(); void next2(); void next3(); void next4(); void next5();
    char _0[0x49f8];
    Slot m49f8[3];
    char _x[0x59b0 + 0x10000 - 0x49f8 - 3 * 0x4080];
    unsigned char m159b0; char _y[0x13];
    bool m159c4; char _z[3];
    float m159c8;
};
USED void Title::m_e63950() {
    if (Fade::sCurrent && !Fade::sCurrent->isOver()) return;
    m_f88ef0();
    m159c4 = false;
    auto fade = fadeOut(m159b0, true);
    afterEnd(fade, [fade, this](Over) { next1(); });
    m159c8 = 1.0f;
}
USED void Title::m_e64f00() {
    if (Fade::sCurrent && !Fade::sCurrent->isOver()) return;
    m_f88ef0();
    m159c4 = false;
    auto fade = fadeOut(m159b0);
    afterEnd(fade, [fade, this](Over) { next2(); });
    m159c8 = 1.0f;
}
USED void Title::m_e66ce0() {
    if (Fade::sCurrent && !Fade::sCurrent->isOver()) return;
    m_f88ef0();
    m159c4 = false;
    auto fade = fadeOut(m49f8[0].m0, false);
    afterEnd(fade, [fade, this](Over) { next3(); });
    m159c8 = 1.0f;
}
USED void Title::m_e68a10() {
    if (Fade::sCurrent && !Fade::sCurrent->isOver()) return;
    m159c4 = false;
    auto fade = fadeIn(m49f8[m159b0].m0, false);
    m_f89690(false);
    afterEnd(fade, [fade, this](Over) { next4(); });
    m159c8 = 1.0f;
}
struct Opener { USED void m_ea2750(); void next(); };
USED void Opener::m_ea2750() {
    auto opened = Screens::instance().open(0x1f);
    afterEnd(opened, [this, opened](Over) { next(); });
}
USED void Title::m_e670c0() {
    if (Fade::sCurrent && !Fade::sCurrent->isOver()) return;
    m159c4 = false;
    setFadeColour(m49f8[m159b0].m0, std::shared_ptr<FadeColour>(FadeColours::instance().mSlots[m49f8[0].m0]));
    auto fade = fadeIn(m49f8[m159b0].m0, false);
    afterEnd(fade, [fade, this](Over) { next5(); });
    m159c8 = 1.0f;
}
struct EndScreen {                                                    // guess: another screen that fades in
    USED void m_f80b40(); void next();
    char _0[0x4a00 + 0x10000];
    unsigned char m14a00; char _y[3];
    bool m14a04; char _z[3];
    float m14a08;
};
USED void EndScreen::m_f80b40() {
    if (Fade::sCurrent && !Fade::sCurrent->isOver()) return;
    m14a04 = false;
    setFadeColour(m14a00, std::shared_ptr<FadeColour>(FadeColours::instance().mMain));
    auto fade = fadeIn(m14a00, false);
    afterEnd(fade, [fade, this](Over) { next(); });
    m_f89690(false);
    m14a08 = 1.0f;
}
struct Hud { char _0[0x301]; bool m301; };                          // guess
// `PlayerManager::instance()` with a branch of its own: here the manager was always there.
inline PlayerManager& playerManager() {
    if (!PlayerManager::sInstance) PlayerManager::sInstance = std::unique_ptr<PlayerManager, void (*)(PlayerManager*)>(new PlayerManager, PlayerManager::destroy);
    return *PlayerManager::sInstance;
}
inline std::shared_ptr<Hud>& hudIn(PlayerManager& m) { return *reinterpret_cast<std::shared_ptr<Hud>*>(reinterpret_cast<char*>(&m) + 0x560); }
struct Hider { USED void m_ea23a0(); void next(); };
USED void Hider::m_ea23a0() {
    auto hud = hudIn(playerManager());
    hud->m301 = true;
    FadeColours::instance();
    afterEnd(fadeBack(), [this](Over) { next(); });
}
struct Machine { void change(unsigned char step) noexcept; char _0[0x60]; };                   // 0x0f0afa0
struct Machine28 { void change(unsigned char step) noexcept; char _0[0x60]; };                 // 0x0f20df0
struct Owner1 { USED void m_f28500(int skip); void openIt(); void next(); char _0[0x1e0]; Machine28 mSteps; };
inline void Owner1::openIt() {                                       // in line: the last landing pad has its own _Unwind_Resume
    auto opened = Screens::instance().open(4);
    afterEnd(opened, [this](Over) { next(); });
    mSteps.change(4);
}
USED void Owner1::m_f28500(int skip) {
    if (skip) {
        mSteps.change(2);
        return;
    }
    openIt();
}
struct Owner2 { USED void m_f11d20(); void next(); char _0[0x80]; Machine mSteps; };
USED void Owner2::m_f11d20() {
    mSteps.change(3);
    Sounds::instance().play("SE_SY_CURSOL_MOVE");
    auto opened = Screens::instance().open(0x27);
    afterEnd(opened, [opened, this](Over) { next(); });
}
struct Book { Book(); ~Book(); char _0[0x15e2]; unsigned char m15e2; bool m15e3; char _1[0x1920 - 0x15e4]; static std::unique_ptr<Book> sInstance;
    static Book& instance() { if (!sInstance) sInstance.reset(new Book); return *sInstance; } };                // guess, 0x1cb9fb8
struct Drawing { char _0[0x58]; unsigned char mFlags; };
struct Layout { char _0[0x18]; Drawing* mRoot; };
struct Owner3 { USED void m_efdb20(); void next(); virtual void v0(); virtual void v8(); virtual void v10(); virtual void v18(); virtual void v20();
    virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual Layout* layout(); };
USED void Owner3::m_efdb20() {
    Book& book = Book::instance();
    book.m15e2 = 2;
    book.m15e3 = true;
    auto opened = Screens::instance().open(2);
    afterEnd(opened, [opened, this](Over) { next(); });
    layout()->mRoot->mFlags &= ~1;
}
struct StartUp : Ending {};
void startUpInto(NOESCAPE std::shared_ptr<StartUp>* out);
void startUp2Into(NOESCAPE std::shared_ptr<StartUp>* out);
MAKER std::shared_ptr<StartUp> startUp() { std::shared_ptr<StartUp> made; startUpInto(&made); return made; }     // 0x0ed2c20
MAKER std::shared_ptr<StartUp> startUp2() { std::shared_ptr<StartUp> made; startUp2Into(&made); return made; }   // 0x0ed5840
struct Starter { KEPT std::shared_ptr<StartUp> m_ed2900(); void next(); char _0[0x60]; std::shared_ptr<StartUp> mStarted; };
KEPT std::shared_ptr<StartUp> Starter::m_ed2900() {
    mStarted = startUp();
    afterEnd(mStarted, [this](Over) { next(); });
    return mStarted;
}
struct Starter2 { KEPT std::shared_ptr<StartUp> m_ed5520(); void next(); char _0[0x50]; std::shared_ptr<StartUp> mStarted; };
KEPT std::shared_ptr<StartUp> Starter2::m_ed5520() {
    mStarted = startUp2();
    afterEnd(mStarted, [this](Over) { next(); });
    return mStarted;
}
}
// Not in the game: keep the arguments and the functions.
USED void start(ui::Starter& a, ui::Starter2& b) { a.m_ed2900(); b.m_ed5520(); }
USED void openAny(Screens& screens, int kind) { screens.open(kind); fadeIn(kind, kind != 0); }
// family 0x0e63950 _ZN2ui5Title8m_e63950Ev
// family 0x0e64f00 _ZN2ui5Title8m_e64f00Ev
// family 0x0e66ce0 _ZN2ui5Title8m_e66ce0Ev
// family 0x0e68a10 _ZN2ui5Title8m_e68a10Ev
// family 0x0ea2750 _ZN2ui6Opener8m_ea2750Ev
// family 0x0e670c0 _ZN2ui5Title8m_e670c0Ev
// family 0x0f80b40 _ZN2ui9EndScreen8m_f80b40Ev
// family 0x0ea23a0 _ZN2ui5Hider8m_ea23a0Ev
// family 0x0f28500 _ZN2ui6Owner18m_f28500Ei
// family 0x0f11d20 _ZN2ui6Owner28m_f11d20Ev
// family 0x0efdb20 _ZN2ui6Owner38m_efdb20Ev
// family 0x0ed2900 _ZN2ui7Starter8m_ed2900Ev
// family 0x0ed5520 _ZN2ui8Starter28m_ed5520Ev
