// build: lto ui_pad_main.cpp
// Asks the controller of the player for buttons and moves a chosen entry with them. The names of the classes are guesses.
#include "actor/std.h"
#include "ui/Pad.h"
#define USED __attribute__((used))
namespace ui {
typedef unsigned char u8;
template <unsigned MASK> USED bool wasPressed() {
    std::shared_ptr<Pad> pad = pads()->main();
    if (pad) return pad->pressed(MASK);
    return false;
}
template bool wasPressed<1>();
template bool wasPressed<2>();
template <unsigned MASK> USED bool isHeld() noexcept {
    std::shared_ptr<Pad> pad = pads()->main();
    if (pad) return pad->held(MASK);
    return false;
}
template bool isHeld<0x804>();
template bool isHeld<0x201>();
USED bool areHeld() {
    std::shared_ptr<Pad> pad = pads()->main();
    if (pad) return pad->held(0x10) && pad->held(0x20) && pad->held(4);
    return false;
}
// Each of these moves an entry and tells whether it changed.
USED bool moveAround(u8& last, u8& now) {
    std::shared_ptr<Pad> pad = pads()->main();
    if (!pad) return false;
    last = now;
    if (pad->up()) now = now == 0 ? 8 : now - 1;
    else if (pad->down()) now = now < 8 ? now + 1 : 0;
    return last != now;
}
USED bool moveUpDown(u8& last, u8& now, size_t count) {
    std::shared_ptr<Pad> pad = pads()->main();
    if (!pad) return false;
    last = now;
    if (pad->up()) { if (now > 0) now--; }
    else if (pad->down()) { if (now < count - 1) now++; }
    return last != now;
}
USED bool moveUpDown2(u8& last, u8& now) {
    std::shared_ptr<Pad> pad = pads()->main();
    if (!pad) return false;
    last = now;
    if (pad->up()) { if (now > 0) now--; }
    else if (pad->down()) { if (now < 1) now++; }
    return last != now;
}
USED bool moveLeftRight4(u8& last, u8& now) {
    std::shared_ptr<Pad> pad = pads()->main();
    if (!pad) return false;
    last = now;
    if (pad->left()) { if (now > 0) now--; }
    else if (pad->right()) { if (now < 3) now++; }
    return last != now;
}
USED bool moveBetween(u8& last, u8& now, size_t first, size_t count) {
    std::shared_ptr<Pad> pad = pads()->main();
    if (!pad) return false;
    last = now;
    if (pad->left()) { if (now > first) now--; }
    else if (pad->right()) { if (now < count - 1) now++; }
    return last != now;
}
USED bool turnPage(u8& last, u8& now, size_t count) {
    std::shared_ptr<Pad> pad = pads()->main();
    if (!pad) return false;
    last = now;
    if (pad->repeats(13)) { if (now > 1) now--; }
    else if (pad->repeats(12)) { if (now < count - 1) now++; }
    return last != now;
}
struct MapScreen {
    char _0000[0x2cc8];
    u8 m2cc8;
    char _2cc9[0x25];
    bool m2cee;
    bool cancelled();
    bool turn(u8& last, u8& now);
};
USED bool MapScreen::cancelled() {
    std::shared_ptr<Pad> pad = pads()->main();
    if (pad && !m2cee && m2cc8 != 8) return pad->pressed(4);
    return false;
}
USED bool MapScreen::turn(u8& last, u8& now) {
    std::shared_ptr<Pad> pad = pads()->main();
    if (pad && !m2cee) {
        last = now;
        if (pad->repeats(0)) { if (now > 0) now--; }
        else if (pad->repeats(2)) { if (now < 1) now++; }
        return last != now;
    }
    return false;
}
// The same in a screen that holds the entry itself; COUNT below 0: the place of the number of entries.
#define MOVER(Name, BACK, ON) \
template <int NOW, int LAST, int COUNT> struct Name { \
    template <class T> T& at(int offset) { return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset); } \
    size_t count() { return COUNT > 0 ? COUNT : at<size_t>(-COUNT); } \
    USED bool move() { \
        std::shared_ptr<Pad> pad = pads()->main(); \
        if (!pad) return false; \
        u8& now = at<u8>(NOW); \
        at<u8>(LAST) = now; \
        if (pad->BACK()) { if (now > 0) now--; } \
        else if (pad->ON()) { if (now < count() - 1) now++; } \
        return at<u8>(LAST) != now; \
    } \
}
MOVER(MoverX, left, right);
MOVER(MoverY, up, down);
template struct MoverX<0x590, 0x591, 2>;
template struct MoverX<0x14a00, 0x14a01, 3>;
template struct MoverY<0x14a02, 0x14a03, 2>;
template struct MoverX<0x6e1, 0x6e0, -0x6e8>;
struct Grid {
    char _000[0x430];
    u8 mLast, mNow, mCount;
    bool move();
};
USED bool Grid::move() {
    std::shared_ptr<Pad> pad = pads()->main();
    if (!pad) return false;
    mLast = mNow;
    if (pad->left()) { if (mNow > 0) mNow--; }
    else if (pad->right()) { if (mNow < mCount - 1) mNow++; }
    return mLast != mNow;
}
struct Slot { bool mIsUsed; char _1[0x407f]; };
struct FileScreen {
    char _00000[0x49f9];
    Slot mSlots[4];
    char _14bf9[0x159b0 - 0x14bf9];
    u8 mIndex;
    bool chosen();
};
USED bool FileScreen::chosen() {
    std::shared_ptr<Pad> pad = pads()->main();
    if (pad && pad->pressed(1)) {
        bool isUsed = mSlots[mIndex].mIsUsed;
        return mIndex != 3 || isUsed;
    }
    return false;
}
struct Guide { void show(bool pair); void hide(bool pair); };    // 0x0f590d0, 0x0f59020
struct GuideScreen {
    char _000[0xb18];
    Guide mGuide;
    void show();
    void hide();
};
USED void GuideScreen::show() {
    std::shared_ptr<Pad> pad = pads()->main();
    if (pad) mGuide.show(pad->mStyle != 2);
}
USED void GuideScreen::hide() {
    std::shared_ptr<Pad> pad = pads()->main();
    if (pad) mGuide.hide(pad->mStyle != 2);
}
}
// family 0x0e86ce0 _ZN2ui10wasPressedILj1EEEbv
// family 0x0e6ad60 _ZN2ui10wasPressedILj2EEEbv
// family 0x0ae0040 _ZN2ui6isHeldILj2052EEEbv
// family 0x0ae0200 _ZN2ui6isHeldILj513EEEbv
// OPEN 0x0e6b740 _ZN2ui7areHeldEv
// family 0x0e87060 _ZN2ui10moveAroundERhS0_
// family 0x0e6af20 _ZN2ui10moveUpDownERhS0_m
// family 0x0ec00b0 _ZN2ui11moveUpDown2ERhS0_
// family 0x0ec02e0 _ZN2ui14moveLeftRight4ERhS0_
// OPEN 0x0e6b230 _ZN2ui11moveBetweenERhS0_mm
// family 0x0e87740 _ZN2ui8turnPageERhS0_m
// family 0x0e87910 _ZN2ui9MapScreen9cancelledEv
// family 0x0e87570 _ZN2ui9MapScreen4turnERhS1_
// family 0x0eb1260 _ZN2ui6MoverXILi1424ELi1425ELi2EE4moveEv
// family 0x0f82420 _ZN2ui6MoverXILi84480ELi84481ELi3EE4moveEv
// family 0x0f82180 _ZN2ui6MoverYILi84482ELi84483ELi2EE4moveEv
// OPEN 0x0f84450 _ZN2ui6MoverXILi1761ELi1760ELin1768EE4moveEv
// family 0x0ea33e0 _ZN2ui4Grid4moveEv
// family 0x0e6a570 _ZN2ui10FileScreen6chosenEv
// family 0x0efec20 _ZN2ui11GuideScreen4showEv
// family 0x0eff0d0 _ZN2ui11GuideScreen4hideEv
