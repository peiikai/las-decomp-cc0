// build: lto layer_pointers.cpp
// Small functions that lock a layer of the user interface and ask it or tell it something. Names are guesses.
#include "actor/std.h"
#include "ui/Part.h"
#include "ui/Rows.h"
#define USED __attribute__((used))
struct StepsAt { void change(unsigned char step) noexcept; char _0[0xd]; unsigned char mStep; };
struct MainLayer : UiLayer { enum { cKind = 0 }; void setFlag(bool on) { m61c5 = on; } char _8[0x61c5 - 8]; bool m61c5; };        // the screen of the game itself
struct FlashLayer2 : FlashLayer {
    bool end() {
        if (mKind != 1) return false;
        mKind = 0;
        mHow = 2;
        start();
        return true;
    }
};                                 // the same class; its pointer is released early in the functions that use this one
struct WarpLayer : UiLayer { enum { cKind = 7 }; };
struct TitleLayer; struct MessageLayer;
LAYER_POINTER(TitleLayer)
LAYER_POINTER(MessageLayer)
struct TitleLayer : UiLayer { enum { cKind = 0x2a }; char _8[0x80 - 8]; StepsAt mSteps; char _8e[0x290 - 0x90]; float mWait; };
struct MessageLayer : UiLayer { enum { cKind = 0xd }; char _8[0x80 - 8]; StepsAt mSteps; char _8e[0x14e5 - 0x8e]; bool m14e5; };
struct Black { char _0[0x59]; unsigned char mAlpha; };

USED void setMainFlag(bool on) {
    auto layer = lockLayer<MainLayer>(Screens::instance(), MainLayer::cKind);
    if (layer) layer.get()->setFlag(on);
}
USED bool isFlashOver() {
    auto layer = lockLayer<FlashLayer2>(Screens::instance(), FlashLayer::cKind);
    return layer && !layer.get()->mIsRunning;
}
USED bool isFlashDark() {
    auto layer = lockLayer<FlashLayer2>(Screens::instance(), FlashLayer::cKind);
    return layer && layer.get()->mPicture->mAlpha > 0xe5;
}
USED bool endFlash() {
    auto layer = lockLayer<FlashLayer2>(Screens::instance(), FlashLayer::cKind);
    if (layer) return layer.get()->end();
    return false;
}
struct WarpPage { USED void setTitle(); char _0[0x220]; ui::Text mTitle; };
USED void WarpPage::setTitle() {
    ui::setMessage(mTitle, "UI:WarpFieldTitle");
    auto layer = lockLayer<WarpLayer>(Screens::instance(), WarpLayer::cKind);
}
USED void closeTitle() {
    auto layer = lockLayer<TitleLayer>(Screens::instance(), TitleLayer::cKind);
    if (layer) {
        int step = layer.get()->mSteps.mStep;
        if (step != 0 && step != 3) layer.get()->mSteps.change(3);
    }
}
USED void openTitle(bool isLate) {
    auto layer = lockLayer<TitleLayer>(Screens::instance(), TitleLayer::cKind);
    if (layer) {
        int step = layer.get()->mSteps.mStep;
        if (step == 3 || step == 0) {
            if (isLate) {
                auto shown = layer.get();
                shown->mWait = 0.5f;
                shown->mSteps.change(4);
            } else {
                layer.get()->mSteps.change(1);
            }
        }
    }
}
struct Waiter { USED void m_e67fc0(); char _0[0x80]; StepsAt mSteps; };
USED void Waiter::m_e67fc0() {
    auto layer = lockLayer<MessageLayer>(Screens::instance(), MessageLayer::cKind);
    if (layer) {
        if (layer.get()->mSteps.mStep == 5) mSteps.change(0x23);
        else if (layer.get()->m14e5) mSteps.change(0x21);
    }
}
// Not in the game: more kinds, so that the kind stays an argument.
USED void other(Screens& screens, int kind) { lockLayer<MainLayer>(screens, kind); lockLayer<WarpLayer>(Screens::instance(), kind); }
// family 0x0f8d580 _Z11setMainFlagb
// family 0x0f8c520 _Z11isFlashOverv
// family 0x0f8c6a0 _Z11isFlashDarkv
// family 0x0f8c2f0 _Z8endFlashv
// family 0x0f932e0 _ZN8WarpPage8setTitleEv
// family 0x0f89af0 _Z10closeTitlev
// family 0x0f89690 _Z9openTitleb
// family 0x0e67fc0 _ZN6Waiter8m_e67fc0Ev
