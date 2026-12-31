// A screen with six pages: stops all of them, then starts one. One function for each page. Names are guesses.
// build: lto
namespace per {
struct Animation {
#define FOUR(n) virtual void a##n(); virtual void b##n(); virtual void c##n(); virtual void d##n();
    FOUR(0)
    virtual void play(bool on);                                          // 0x20
    virtual void b1(); virtual void c1(); virtual void d1();
    FOUR(2) FOUR(3) FOUR(4) FOUR(5)
    virtual void setSpeed(float speed);                                  // 0xc0
};
template <int A, int B, int C, int D, int E, int F> struct Pages {       // the numbers are the offsets of the six animations
    template <int AT> Animation* at() { return *(Animation**)((char*)this + AT); }
    template <int AT> __attribute__((used)) void show() {
        at<A>()->play(false);
        at<B>()->play(false);
        at<C>()->play(false);
        at<D>()->play(false);
        at<E>()->play(false);
        at<F>()->play(false);
        at<AT>()->play(true);
        at<AT>()->setSpeed(1);
    }
};
#define SHOW(at) template void Pages<0x268, 0x2b0, 0x280, 0x298, 0x2c8, 0x2e0>::show<at>();
SHOW(0x2b0) SHOW(0x298) SHOW(0x268) SHOW(0x2e0)
#define SHOW2(at) template void Pages<0x1e0, 0x1f8, 0x210, 0x240, 0x228, 0x258>::show<at>();
SHOW2(0x1e0) SHOW2(0x1f8) SHOW2(0x210)
}
// family 0x0f42ed0 _ZN3per5PagesILi616ELi688ELi640ELi664ELi712ELi736EE4showILi688EEEvv
// family 0x0f42f90 _ZN3per5PagesILi616ELi688ELi640ELi664ELi712ELi736EE4showILi664EEEvv
// family 0x0f43050 _ZN3per5PagesILi616ELi688ELi640ELi664ELi712ELi736EE4showILi616EEEvv
// family 0x0f432f0 _ZN3per5PagesILi616ELi688ELi640ELi664ELi712ELi736EE4showILi736EEEvv
// family 0x0f529e0 _ZN3per5PagesILi480ELi504ELi528ELi576ELi552ELi600EE4showILi480EEEvv
// family 0x0f52b00 _ZN3per5PagesILi480ELi504ELi528ELi576ELi552ELi600EE4showILi504EEEvv
// family 0x0f52bd0 _ZN3per5PagesILi480ELi504ELi528ELi576ELi552ELi600EE4showILi528EEEvv
