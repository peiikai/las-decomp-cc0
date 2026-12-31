// build: lto ui_instances.cpp
// Steps of screens that ask another screen for something, with ui::Manager::find. Names are guesses.
#include "actor/std.h"
#include "actor/StateTable.h"
#include "ui/Part.h"
#include "ui/Manager.h"
#define USED __attribute__((used))
namespace ui {
using per::TableMachine;
unsigned short frameCount(const nn::ui2d::Animator* animation);     // 0x114c910
inline bool atEnd(const Animation& animation) { return animation->mFrame == float(frameCount(animation.mObject)); }
inline void play(const Animation& animation) {
    animation->setEnabled(true);
    animation->playAuto(1.0f);
}
struct Files5 : View {                              // 0x05
    enum { KIND = 5 };
    void hide(int how);
    char _08[0x1342 - 8];
    bool m1342;
};
struct Cursor : View {                              // 0x1c
    enum { KIND = 0x1c };
    char _08[0x268 - 8];
    Animation m268;
    Animation m280;
    char _298[0x2e0 - 0x298];
    bool m2e0, m2e1;
    void show() {
        m268->setEnabled(false);
        m280->setEnabled(false);
        play(m268);
    }
    USED void leave() {                             // 0x0ea0fb0
        m268->setEnabled(false);
        m280->setEnabled(false);
        play(m280);
    }
};
// The same steps in screens that hold their members at other places.
template <int A, int B, int PART, int N> struct Host : View {
    char _08[0xe0 - 8];
    bool m_e0;
    char _e1[15];
    TableMachine<Host, N> mSteps;                   // 0xf0
    template <class T> T& at(int offset) { return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset); }
    USED void hide() {
        auto s = Manager::instance().find<Files5>();
        if (s) s.get()->hide(0);
    }
    template <int NEXT> USED void wait() {
        auto s = Manager::instance().find<Cursor>();
        if (atEnd(at<Animation>(A)) && atEnd(s.get()->m280)) mSteps.change(NEXT);
    }
    USED void finish() {
        auto s = Manager::instance().find<Cursor>();
        if (atEnd(at<Animation>(B)) && atEnd(s.get()->m268)) {
            auto files = Manager::instance().find<Files5>();
            Part& part = at<Part>(PART);
            if (files) files.get()->m1342 = true;
            part.layout()->mRootPane->setVisible(false);
            m_e0 = true;
            mSteps.change(2);
        }
    }
};
typedef Host<0x1bc0, 0x1bf0, 0x1b30, 16> H1;
typedef Host<0x7348, 0x7378, 0x72b8, 17> H2;
template struct Host<0x1bc0, 0x1bf0, 0x1b30, 16>;
template struct Host<0x7348, 0x7378, 0x72b8, 17>;
template void H1::wait<5>(); template void H1::wait<9>();
template void H2::wait<5>(); template void H2::wait<9>();

struct Marker { void detach(); };                   // 0x0e59b90
struct Five : ui::Part {                            // a part with five animations
    Animation m90, ma8, mc0, md8, mf0;
    USED __attribute__((noinline)) void show() {    // 0x0f479c0
        m90->setEnabled(false);
        ma8->setEnabled(false);
        mc0->setEnabled(false);
        md8->setEnabled(false);
        mf0->setEnabled(false);
        play(mc0);
    }
};
template <int MARKER, int PART> struct Drop : View {
    template <class T> T& at(int offset) { return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset); }
    USED void drop() {
        auto s = Manager::instance().find<Cursor>();
        at<std::shared_ptr<Marker>>(MARKER)->detach();
        at<std::shared_ptr<Marker>>(MARKER).reset();
        {
            auto cursor = s.get();
            cursor->m2e0 = true;
            cursor->m2e1 = true;
        }
        at<Five>(PART).show();
        s.get()->show();
    }
};
template struct Drop<0x13c0, 0x1b30>;
template struct Drop<0x3d20, 0x72b8>;

struct Base5 : View { void start(); };
struct Close1 : Base5 {                             // same class as the one of 0x0e7c640
    char _08[0xe0 - 8];
    bool m_e0;
    char _e1[0x4e8 - 0xe1];
    Animation m4e8;
    void close();
};
USED void Close1::close() {
    start();
    if (m4e8.mObject) m4e8->va8();
    m_e0 = true;
    auto s = Manager::instance().find<Files5>();
    if (s) s.get()->hide(0);
}
struct Close2 : ui::Part {
    char _90[0xe0 - 0x90];
    bool m_e0;
    char _e1[0x5b8 - 0xe1];
    Animation m5b8, m5d0, m5e8;
    char _600[0x3d20 - 0x600];
    Animation m3d20;
    void prepare();
    virtual void v68(); virtual void v70(); virtual void v78();
    void close();
};
USED void Close2::close() {
    setVisible(true);
    prepare();
    v78();
    m5b8->playFromCurrent(0, -1.0f);
    m5e8->playFromCurrent(0, -1.0f);
    m5d0->playFromCurrent(0, -1.0f);
    if (m3d20.mObject) m3d20->va8();
    m_e0 = true;
    auto s = Manager::instance().find<Files5>();
    if (s) s.get()->hide(0);
}
struct Warp : View {                                // chooses a place to go to on the map
    char _08[0xe0 - 8];
    bool m_e0;
    char _e1[15];
    TableMachine<Warp, 5> mSteps;                   // 0xf0
    char _pad[0x9a4 - 0xf0 - sizeof(TableMachine<Warp, 5>)];
    bool m9a4; char _9a5;
    unsigned char m9a6;
    void m_f9b720(int);
    void wait();
    void waitLast();
};
USED void Warp::wait() {
    auto s = Manager::instance().find<Cursor>();
    if (m9a6 == 4 && atEnd(s.get()->m280)) mSteps.change(3);
    m_f9b720(0);
}
USED void Warp::waitLast() {
    auto s = Manager::instance().find<Cursor>();
    if (m9a6 == 4 && atEnd(s.get()->m280)) {
        mSteps.change(2);
        m_e0 = true;
    }
    m_f9b720(0);
}
struct Screen29 : View {
    enum { KIND = 0x29 };
    char _08[0x78];
    TableMachine<Screen29, 4> mSteps;               // 0x80
};
inline bool isBusy() {
    auto s = Manager::instance().find<Screen29>();
    return s && s.get()->mSteps.mState != 0;
}
USED bool m_863a10() { return !isBusy(); }
USED void m_f894a0() {
    auto s = Manager::instance().find<Screen29>();
    if (!s) return;
    int step = s.get()->mSteps.mState;
    if (step != 0 && step != 3) s.get()->mSteps.change(3);
}
struct Screen1b : View { enum { KIND = 0x1b }; void setVisible(bool on) { reinterpret_cast<Part*>(this)->setVisible(on); } };
USED void keep_4() { Manager::instance().find<Screen1b>(); }
struct Leave1 : View {
    char _08[0xf0 - 8];
    TableMachine<Leave1, 16> mSteps;                // 0xf0
    template <class T> T& at(int offset) { return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset); }
    void m_e86820(int);
    void wait();
};
USED void Leave1::wait() {
    if (atEnd((&at<Animation>(0x508))[at<int>(0x2d28)])) {
        mSteps.change(2);
        auto s = Manager::instance().find<Screen1b>();
        if (s && at<Part>(0x2a98).layout()->mRootPane->mFlags & 1) s.get()->setVisible(true);
    }
    at<std::shared_ptr<Marker>>(0x13c0).reset();
    m_e86820(0);
}
}
// family 0x0e7c640 _ZN2ui4HostILi7104ELi7152ELi6960ELi16EE4hideEv
// family 0x0e98dc0 _ZN2ui4HostILi29512ELi29560ELi29368ELi17EE4hideEv
// family 0x0e7b750 _ZN2ui4HostILi7104ELi7152ELi6960ELi16EE4waitILi5EEEvv
// family 0x0e7ca80 _ZN2ui4HostILi7104ELi7152ELi6960ELi16EE4waitILi9EEEvv
// family 0x0e97f40 _ZN2ui4HostILi29512ELi29560ELi29368ELi17EE4waitILi5EEEvv
// family 0x0e991e0 _ZN2ui4HostILi29512ELi29560ELi29368ELi17EE4waitILi9EEEvv
// family 0x0e7d340 _ZN2ui4HostILi7104ELi7152ELi6960ELi16EE6finishEv
// family 0x0e989a0 _ZN2ui4HostILi29512ELi29560ELi29368ELi17EE6finishEv
// family 0x0e7d040 _ZN2ui4DropILi5056ELi6960EE4dropEv
// family 0x0e997a0 _ZN2ui4DropILi15648ELi29368EE4dropEv
// family 0x0ea0fb0 _ZN2ui6Cursor5leaveEv
// family 0x0f479c0 _ZN2ui4Five4showEv
// family 0x0e7f590 _ZN2ui6Close15closeEv
// family 0x0e9b5d0 _ZN2ui6Close25closeEv
// family 0x0f9a540 _ZN2ui4Warp4waitEv
// family 0x0f9aa60 _ZN2ui4Warp8waitLastEv
// family 0x0863a10 _ZN2ui8m_863a10Ev
// OPEN 0x0f894a0 _ZN2ui8m_f894a0Ev
// family 0x0e7e1d0 _ZN2ui6Leave14waitEv
// (0x0e855f0 matches in layer_locks.cpp; this is an older attempt) _ZN2ui7Manager4findINS_6Files5EEENS_6LockedIT_EEv
// (0x0e79630 matches in layer_locks.cpp; this is an older attempt) _ZN2ui7Manager4findINS_6CursorEEENS_6LockedIT_EEv
