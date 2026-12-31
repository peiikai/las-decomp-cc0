// build: lto layer_pointers.cpp
// Pages that hand over to a page of their own: tell the old one what to do at the end, or open a new screen. Names are guesses.
#include "actor/std.h"
#include "ui/Part.h"
#include "ui/Later.h"
#define USED __attribute__((used))
struct FrameLayer3; struct HeadLayer; struct GameLayer;
LAYER_POINTER(FrameLayer3)
LAYER_POINTER(HeadLayer)
LAYER_POINTER(GameLayer)
struct PartLayer : UiLayer { };
struct FrameLayer3 : ui::Part { enum { cKind = 0x1c }; virtual int id(); };
struct HeadLayer : ui::Part { enum { cKind = 0x1b }; virtual int id(); };
struct GameLayer : UiLayer { enum { cKind = 5 }; void pause(int how); };        // 0x0eedf90
template <> inline FrameLayer3* layerCast<FrameLayer3>(UiLayer* p, const Type& t) { return p && p->isKindOf(t) ? reinterpret_cast<FrameLayer3*>(p) : nullptr; }
template <> inline HeadLayer* layerCast<HeadLayer>(UiLayer* p, const Type& t) { return p && p->isKindOf(t) ? reinterpret_cast<HeadLayer*>(p) : nullptr; }
namespace ui {
struct Back {};                                                     // makes the callback a type of its own
typedef std::function<void(Back)> OnBack;                           // its swap: 0x0e861b0
struct SubPage : Part {
    void whenDone(OnBack f) { *reinterpret_cast<OnBack*>(reinterpret_cast<char*>(this) + 0xb0) = f; }
    virtual void show();
};
struct Page3 : Part {
    template <class T> T& at(int offset) { return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset); }
    USED void m_e9c020();
    USED void m_e7e9f0();
    USED void m_e9a670();
    void next1(); void next2(); void next3();
    void m_e86150() noexcept;
    void m_e9dd40() noexcept;
    OnBack& onBack() { return at<OnBack>(0xb0); }
};
USED void Page3::m_e9c020() {
    setVisible(true);
    at<nn::ui2d::Animator*>(0x5b0)->setEnabled(false);
    at<nn::ui2d::Animator*>(0x598)->setEnabled(true);
    at<nn::ui2d::Animator*>(0x598)->stopAtEnd();
    if (!at<SubPage*>(0x3d30)) {
        auto opened = Screens::instance().open(0x1a);
        afterEnd(opened, [this, opened](Over) { next1(); });
    } else {
        at<SubPage*>(0x3d30)->v30();
        at<SubPage*>(0x3d30)->whenDone(onBack());
    }
    auto game = lockLayer<GameLayer>(Screens::instance(), GameLayer::cKind);
    if (game) game.get()->pause(4);
}
USED void Page3::m_e7e9f0() {
    m_e86150();
    auto frame = lockLayer<FrameLayer3>(Screens::instance(), FrameLayer3::cKind);
    if (frame) frame.get()->setVisible(false);
    auto head = lockLayer<HeadLayer>(Screens::instance(), HeadLayer::cKind);
    if (head) head.get()->setVisible(false);
    at<bool>(0xe0) = false;
    if (!at<SubPage*>(0x4f8)) {
        auto opened = Screens::instance().open(0x10);
        afterEnd(opened, [this, opened](Over) { next2(); });
    } else {
        at<SubPage*>(0x4f8)->v30();
        at<SubPage*>(0x4f8)->whenDone(onBack());
    }
    auto game = lockLayer<GameLayer>(Screens::instance(), GameLayer::cKind);
    if (game) game.get()->pause(4);
}
USED void Page3::m_e9a670() {
    m_e9dd40();
    auto frame = lockLayer<FrameLayer3>(Screens::instance(), FrameLayer3::cKind);
    if (frame) frame.get()->setVisible(false);
    auto head = lockLayer<HeadLayer>(Screens::instance(), HeadLayer::cKind);
    if (head) head.get()->setVisible(false);
    if (at<unsigned char>(0x8178) == 1) {
        at<unsigned char>(0x8178) = 0;
        at<bool>(0x817a) = true;
    }
    if (!at<SubPage*>(0x3d30)) {
        auto opened = Screens::instance().open(0x1a);
        afterEnd(opened, [this, opened](Over) { next3(); });
    } else {
        at<SubPage*>(0x3d30)->v30();
        at<SubPage*>(0x3d30)->whenDone(onBack());
    }
    at<bool>(0xe0) = false;
    auto game = lockLayer<GameLayer>(Screens::instance(), GameLayer::cKind);
    if (game) game.get()->pause(4);
}
USED void others(Screens& screens, int kind) { screens.open(kind); }
}
// family 0x0e9c020 _ZN2ui5Page38m_e9c020Ev
// family 0x0e7e9f0 _ZN2ui5Page38m_e7e9f0Ev
// family 0x0e9a670 _ZN2ui5Page38m_e9a670Ev
