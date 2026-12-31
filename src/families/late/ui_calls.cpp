// build: lto ui_instances.cpp
// Small functions that ask another screen for something. Names are guesses, except where a layout file gives one.
#include "actor/std.h"
#include "actor/StateTable.h"
#include "ui/Manager.h"
#define USED __attribute__((used))
namespace ui { struct Title; struct Screen2a; }
namespace ui {
using per::TableMachine;

struct Files : View {                               // the screens of the save files
    enum { KIND = 0x0d };
    char _08[0x78];
    TableMachine<Files, 7> mSteps;                                   // 0x80
    char _pad[0x14e5 - 0x80 - sizeof(TableMachine<Files, 7>)];
    bool m14e5;                                     // 0x14e5
};
struct Title : View {
    char _08[0x78];
    TableMachine<Title, 39> mSteps;                                   // 0x80
    void m_e68580();
    void m_e68930();
    void m_e67fc0();
};
USED void Title::m_e68580() {
    auto files = Manager::instance().find<Files>();
    if (!files) mSteps.change(0x25);
}
USED void Title::m_e68930() {
    auto files = Manager::instance().find<Files>();
    if (!files) mSteps.change(9);
}
USED void m_e68660() {
    auto files = Manager::instance().find<Files>();
    if (files) files.get()->mSteps.change(6);
}
USED void Title::m_e67fc0() {
    auto files = Manager::instance().find<Files>();
    if (!files) return;
    if (files.get()->mSteps.mState == 5) mSteps.change(0x23);
    else if (files.get()->m14e5) mSteps.change(0x21);
}

struct Screen15 : View {
    enum { KIND = 0x15 };
    char _08[0x78];
    TableMachine<Screen15, 7> mSteps;                                   // 0x80
};
USED void m_eae020() {
    auto screen = Manager::instance().find<Screen15>();
    if (screen) screen.get()->mSteps.change(5);
}
struct Screen27 : View {
    enum { KIND = 0x27 };
    char _08[0x78];
    TableMachine<Screen27, 6> mSteps;                                   // 0x80
};
struct OwnerF0 : View {
    char _08[0x78];
    TableMachine<OwnerF0, 6> mSteps;                                   // 0x80
    char _pad[0x7a9d - 0x80 - sizeof(TableMachine<OwnerF0, 6>)];
    bool m7a9d;                                     // 0x7a9d
    void m_f0d6c0();
};
USED void OwnerF0::m_f0d6c0() {
    auto screen = Manager::instance().find<Screen27>();
    if (m7a9d && screen && !screen.get()->mSteps.mState) mSteps.change(1);
}
struct Screen2a : View {
    enum { KIND = 0x2a };
    char _08[0x78];
    TableMachine<Screen2a, 6> mSteps;                                   // 0x80
    char _pad[0x290 - 0x80 - sizeof(TableMachine<Screen2a, 6>)];
    float m290;                                     // 0x290
};
USED void m_f89af0() {
    auto screen = Manager::instance().find<Screen2a>();
    if (!screen) return;
    int step = screen.get()->mSteps.mState;
    if (step != 0 && step != 3) screen.get()->mSteps.change(3);
}
USED void m_f89690(bool late) {
    auto screen = Manager::instance().find<Screen2a>();
    if (!screen) return;
    int step = screen.get()->mSteps.mState;
    if (step != 3 && step != 0) return;
    if (late) {
        auto s = screen.get();
        s->m290 = 0.5f;
        s->mSteps.change(4);
    } else screen.get()->mSteps.change(1);
}
struct Data1000;
struct Screen02 : View {
    enum { KIND = 2 };
    void m_f2ac00(Data1000* data);
    char _08[0x1d8];
    TableMachine<Screen02, 8> mInner;                                   // 0x1e0
};
struct OwnerEf { char _00[0x18]; char* mData; void m_efe9d0(); };
USED void OwnerEf::m_efe9d0() {
    char* data = mData;
    auto screen = Manager::instance().find<Screen02>();
    screen.get()->m_f2ac00(reinterpret_cast<Data1000*>(data + 0x1000));
}
USED void keep_1() { Manager::instance().find<Screen15>(); }     // a second user keeps a function on its own
USED void keep_2() { Manager::instance().find<Screen27>(); }
USED void keep_3() { Manager::instance().find<Screen02>(); }
}
// family 0x0e68580 _ZN2ui5Title8m_e68580Ev
// family 0x0e68930 _ZN2ui5Title8m_e68930Ev
// family 0x0e68660 _ZN2ui8m_e68660Ev
// family 0x0e67fc0 _ZN2ui5Title8m_e67fc0Ev
// family 0x0eae020 _ZN2ui8m_eae020Ev
// family 0x0f0d6c0 _ZN2ui7OwnerF08m_f0d6c0Ev
// family 0x0f89af0 _ZN2ui8m_f89af0Ev
// (matched as openTitle in layer_calls.cpp) 0x0f89690 _ZN2ui8m_f89690Eb
// OPEN 0x0efe9d0 _ZN2ui7OwnerEf8m_efe9d0Ev
// (0x0f897f0 matches in layer_locks.cpp; this is an older attempt) _ZN2ui7Manager4findINS_8Screen2aEEENS_6LockedIT_EEv
// family 0x0e69610 _ZN2ui7Manager4findINS_5FilesEEENS_6LockedIT_EEv
