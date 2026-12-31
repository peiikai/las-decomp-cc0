// build: lto layer_pointers.cpp
// Pages that wait for their own animation and for the one of the frame around them (layer 0x1c). Names are guesses.
#include "actor/std.h"
#include "ui/Part.h"
#include "ui/Later.h"
#define USED __attribute__((used))
namespace {
struct Anim : nn::ui2d::Animator {                                  // only for its length
    unsigned short length() const;                                  // 0x114c910
    bool isOver() const { return mFrame == (float)length(); }
};
}
struct Slot {                                                       // guess: something the cursor can be on
    void leave();                                         // 0x0e59b90
    void enter();                                                   // 0x0f49060
    void drop();                                                    // 0x0f490b0
};
struct Highlight { void clear();};                                 // 0x0f479c0
struct FrameLayer; struct PlayLayer;
LAYER_POINTER(FrameLayer)
struct FrameLayer : UiLayer {                                       // the frame around the pages
    enum { cKind = 0x1c };
    void follow();                                                  // 0x0ea10d0
    char _8[0x278 - 8]; Anim* mOpen; char _280[0x290 - 0x280]; Anim* mClose; char _298[0x2e0 - 0x298];
    bool m2e0, m2e1; char _2e2[0x300 - 0x2e2]; float mScale;
};
struct FrameLayer2 : FrameLayer {};                                 // the same class; its pointer is released early in the functions that use this one
struct PlayLayer : UiLayer {                                        // the picture of the game
    enum { cKind = 5 };
    void pause(bool on);                                            // 0x0eedf90
    char _8[0x1342 - 8]; bool m1342;
};
struct Steps2 { void change(unsigned char step) noexcept; };
struct Closing { virtual void v0(); virtual void v8(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28(); virtual void v30(); virtual void v38();
    virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58(); virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78();
    virtual void v80(); virtual void v88(); virtual void v90(); virtual void v98(); virtual void va0(); virtual void va8(); };
// ANIM: where the page keeps its animation. PART: the part that is hidden at the end. SLOT: the thing under the cursor.
template <int ANIM, int PART, int SLOT = 0> struct Page {
    template <class T> T& at(int offset) { return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset); }
    Steps2& steps() { return at<Steps2>(0xf0); }
    template <int STEP> USED void waitClosed() {
        auto frame = lockLayer<FrameLayer>(Screens::instance(), FrameLayer::cKind);
        if (at<Anim*>(ANIM)->isOver() && frame.get()->mClose->isOver()) steps().change(STEP);
    }
    USED void waitOpen() {
        auto frame = lockLayer<FrameLayer>(Screens::instance(), FrameLayer::cKind);
        if (at<Anim*>(ANIM)->isOver() && frame.get()->mOpen->isOver()) {
            auto play = lockLayer<PlayLayer>(Screens::instance(), PlayLayer::cKind);
            ui::Part& part = at<ui::Part>(PART);
            if (play) play.get()->m1342 = true;
            part.setVisible(false);
            at<bool>(0xe0) = true;
            steps().change(2);
        }
    }
    USED void restart() {
        auto frame = lockLayer<FrameLayer2>(Screens::instance(), FrameLayer::cKind);
        std::shared_ptr<Slot>& slot = at<std::shared_ptr<Slot>>(SLOT);
        slot->leave();
        slot = nullptr;
        { auto f = frame.get(); f->m2e0 = true; f->m2e1 = true; }
        at<Highlight>(PART).clear();
        auto f = frame.get();
        f->mOpen->setEnabled(false);
        f->mClose->setEnabled(false);
        f->mOpen->setEnabled(true);
        f->mOpen->playAuto(1.0f);
    }
    USED void unpause() {
        auto play = lockLayer<PlayLayer>(Screens::instance(), PlayLayer::cKind);
        if (play) play.get()->pause(false);
    }
    void leaveSteps() noexcept;                                              // 0x0e859b0
    USED void close() {
        leaveSteps();
        if (at<Closing*>(0x4f8)) at<Closing*>(0x4f8)->va8();
        at<bool>(0xe0) = true;
        auto play = lockLayer<PlayLayer>(Screens::instance(), PlayLayer::cKind);
        if (play) play.get()->pause(false);
    }
};
template void Page<0x1bd0, 0>::waitClosed<9>();
template void Page<0x1bd0, 0>::waitClosed<5>();
template void Page<0x7358, 0>::waitClosed<5>();
template void Page<0x1c00, 0x1b30>::waitOpen();
template void Page<0x7388, 0x72b8>::waitOpen();
template void Page<0, 0x1b30, 0x13c0>::restart();
template void Page<0, 0x72b8, 0x3d20>::restart();
template void Page<0, 0>::unpause();
template void Page<0, 0>::close();
// family 0x0e7ca80 _ZN4PageILi7120ELi0ELi0EE10waitClosedILi9EEEvv
// family 0x0e7b750 _ZN4PageILi7120ELi0ELi0EE10waitClosedILi5EEEvv
// family 0x0e97f40 _ZN4PageILi29528ELi0ELi0EE10waitClosedILi5EEEvv
// family 0x0e7c220 _ZN4PageILi7168ELi6960ELi0EE8waitOpenEv
// family 0x0e989a0 _ZN4PageILi29576ELi29368ELi0EE8waitOpenEv
// family 0x0e7d040 _ZN4PageILi0ELi6960ELi5056EE7restartEv
// family 0x0e997a0 _ZN4PageILi0ELi29368ELi15648EE7restartEv
// family 0x0e7c640 _ZN4PageILi0ELi0ELi0EE7unpauseEv
// family 0x0e7f590 _ZN4PageILi0ELi0ELi0EE5closeEv
