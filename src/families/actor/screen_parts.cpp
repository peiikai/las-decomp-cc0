// build: lto
// A screen with several parts: hides two of them, shows a third and starts it. One class per screen. Names are guesses.
#define KEEP __attribute__((used))

namespace per {
struct Part {                                    // an element of the screen
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void setVisible(bool on);            // 0x20
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22();
    virtual void v23();
    virtual void setAlpha(float a);              // 0xc0
};
struct PartRef { Part* mPart; void* _8[2]; };    // 0x18
template <int At, int First, int Second, int Shown> struct Screen {
    char _0[At];
    PartRef mParts[5];
    KEEP void showOnly() {
        mParts[First].mPart->setVisible(false);
        mParts[Second].mPart->setVisible(false);
        mParts[Shown].mPart->setVisible(true);
        mParts[Shown].mPart->setAlpha(1.0f);
    }
};
template struct Screen<0x278, 0, 1, 1>;
template struct Screen<0x270, 1, 2, 0>;
template struct Screen<0x270, 0, 2, 1>;
template struct Screen<0xa0, 0, 1, 3>;
template struct Screen<0xa0, 1, 2, 0>;
template struct Screen<0xa0, 0, 2, 1>;
template struct Screen<0xa0, 0, 1, 2>;
template struct Screen<0xd0, 0, 4, 3>;
template struct Screen<0xd0, 0, 3, 4>;
template struct Screen<0xd0, 1, 0, 2>;
template struct Screen<0x210, 0, 1, 2>;
template struct Screen<0x210, 0, 2, 1>;
template struct Screen<0x210, 1, 2, 0>;
template struct Screen<0xe8, 0, 1, 0>;
template struct Screen<0xe8, 0, 1, 1>;
template struct Screen<0xe8, 0, 1, 2>;
template struct Screen<0x7d0, 0, 1, 2>;
template struct Screen<0x7d0, 0, 2, 1>;
template struct Screen<0x7d0, 1, 2, 0>;
template struct Screen<0x240, 1, 0, 2>;

template <int At, int First, int Second, int Third, int Shown> struct WideScreen {
    char _0[At];
    PartRef mParts[5];
    KEEP void showOnly3() {
        mParts[First].mPart->setVisible(false);
        mParts[Second].mPart->setVisible(false);
        mParts[Third].mPart->setVisible(false);
        mParts[Shown].mPart->setVisible(true);
        mParts[Shown].mPart->setAlpha(1.0f);
    }
};
template struct WideScreen<0x200, 0, 1, 2, 1>;
template struct WideScreen<0x200, 0, 1, 2, 2>;
template struct WideScreen<0x200, 0, 1, 2, 0>;
template struct WideScreen<0x280, 0, 1, 2, 3>;
template struct WideScreen<0xa0, 2, 3, 1, 0>;
template struct WideScreen<0xa0, 2, 3, 0, 1>;
template struct WideScreen<0xa0, 3, 0, 1, 2>;
template struct WideScreen<0xa0, 0, 1, 2, 3>;
template struct WideScreen<0x1e0, 0, 1, 2, 0>;
template struct WideScreen<0x1e0, 0, 1, 2, 1>;
template struct WideScreen<0x1e0, 0, 1, 2, 2>;
}
// family 0x0ea0fb0 _ZN3per6ScreenILi632ELi0ELi1ELi1EE8showOnlyEv
// family 0x0eaf650 _ZN3per6ScreenILi624ELi1ELi2ELi0EE8showOnlyEv
// family 0x0eb0530 _ZN3per6ScreenILi624ELi0ELi2ELi1EE8showOnlyEv
// family 0x0f35ce0 _ZN3per6ScreenILi160ELi0ELi1ELi3EE8showOnlyEv
// family 0x0f38c70 _ZN3per6ScreenILi160ELi1ELi2ELi0EE8showOnlyEv
// family 0x0f38ce0 _ZN3per6ScreenILi160ELi0ELi2ELi1EE8showOnlyEv
// family 0x0f39df0 _ZN3per6ScreenILi160ELi0ELi1ELi2EE8showOnlyEv
// family 0x0f3bd40 _ZN3per6ScreenILi208ELi0ELi4ELi3EE8showOnlyEv
// family 0x0f3bdb0 _ZN3per6ScreenILi208ELi0ELi3ELi4EE8showOnlyEv
// family 0x0f3df60 _ZN3per6ScreenILi208ELi1ELi0ELi2EE8showOnlyEv
// family 0x0f43d30 _ZN3per6ScreenILi528ELi0ELi1ELi2EE8showOnlyEv
// family 0x0f43da0 _ZN3per6ScreenILi528ELi0ELi2ELi1EE8showOnlyEv
// family 0x0f43e10 _ZN3per6ScreenILi528ELi1ELi2ELi0EE8showOnlyEv
// family 0x0f48e90 _ZN3per6ScreenILi232ELi0ELi1ELi0EE8showOnlyEv
// family 0x0f49100 _ZN3per6ScreenILi232ELi0ELi1ELi1EE8showOnlyEv
// family 0x0f70f70 _ZN3per6ScreenILi232ELi0ELi1ELi2EE8showOnlyEv
// family 0x0f7baa0 _ZN3per6ScreenILi2000ELi0ELi1ELi2EE8showOnlyEv
// family 0x0f7bb10 _ZN3per6ScreenILi2000ELi0ELi2ELi1EE8showOnlyEv
// family 0x0f7bb80 _ZN3per6ScreenILi2000ELi1ELi2ELi0EE8showOnlyEv
// family 0x0f86100 _ZN3per6ScreenILi576ELi1ELi0ELi2EE8showOnlyEv
// family 0x0ea09a0 _ZN3per10WideScreenILi512ELi0ELi1ELi2ELi1EE9showOnly3Ev
// family 0x0ea0eb0 _ZN3per10WideScreenILi512ELi0ELi1ELi2ELi2EE9showOnly3Ev
// family 0x0ea0f30 _ZN3per10WideScreenILi512ELi0ELi1ELi2ELi0EE9showOnly3Ev
// family 0x0eee370 _ZN3per10WideScreenILi640ELi0ELi1ELi2ELi3EE9showOnly3Ev
// family 0x0f34c50 _ZN3per10WideScreenILi160ELi2ELi3ELi1ELi0EE9showOnly3Ev
// family 0x0f34cd0 _ZN3per10WideScreenILi160ELi2ELi3ELi0ELi1EE9showOnly3Ev
// family 0x0f34d50 _ZN3per10WideScreenILi160ELi3ELi0ELi1ELi2EE9showOnly3Ev
// family 0x0f46820 _ZN3per10WideScreenILi160ELi0ELi1ELi2ELi3EE9showOnly3Ev
// family 0x0f51960 _ZN3per10WideScreenILi480ELi0ELi1ELi2ELi0EE9showOnly3Ev
// family 0x0f51a40 _ZN3per10WideScreenILi480ELi0ELi1ELi2ELi1EE9showOnly3Ev
// family 0x0f51ad0 _ZN3per10WideScreenILi480ELi0ELi1ELi2ELi2EE9showOnly3Ev
