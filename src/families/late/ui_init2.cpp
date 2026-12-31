// build: lto
#include "actor/std.h"
#include "ui/Part.h"
#include "ui/Steps.h"
#define USED __attribute__((used))
namespace ui {
struct PartF362E0 : Part {
    void initialize() override;
    virtual void v68();
    virtual void v70();
    virtual void v78();                             // 0x78
    Animation mOn;                                  // 0x90
    Animation mLoop;                                // 0xa8
    Animation mOff;                                 // 0xc0
    char _d8[0x8];
    Pane mWindowCursor;                             // 0xe0
    nn::ui2d::Size mSize;                           // 0xf8
};
// family 0x0f362e0 _ZN2ui10PartF362E010initializeEv
USED void PartF362E0::initialize() {
    mOn = animation("On");
    mLoop = animation("Loop");
    mOff = animation("Off");
    mWindowCursor = pane(this, "W_Cursor_00");
    mSize = mWindowCursor->mSize;
    setVisible(true);
    v78();
    mLoop->setEnabled(true);
    mLoop->playAuto(1.0f);
}

struct PartF35580 : Part {
    void initialize() override;
    Animation mOn;                                  // 0x90
    Animation mOff;                                 // 0xa8
    Animation mLoop;                                // 0xc0
    Animation mDecide;                              // 0xd8
    Animation mNormal;                              // 0xf0
    Animation mDisable;                             // 0x108
    Animation mSet;                                 // 0x120
    Animation mToggleOnOff;                         // 0x138
    Text mTextList;                                 // 0x150
};
// family 0x0f35580 _ZN2ui10PartF3558010initializeEv
USED void PartF35580::initialize() {
    mOn = animation("On");
    mOff = animation("Off");
    mLoop = animation("Loop");
    mDecide = animation("Decide");
    mNormal = animation("Normal");
    mDisable = animation("Disable");
    if (tryAnimation(mSet, "Set")) mSet->mFrame = 0.0f;
    tryAnimation(mToggleOnOff, "ToggleOnOff");
    mTextList = text(this, "T_List_00");
    mOn->setEnabled(false);
    mLoop->setEnabled(false);
    mDecide->setEnabled(false);
    mNormal->setEnabled(false);
    mDisable->setEnabled(false);
    mOff->setEnabled(true);
    mOff->stopAtEnd();
}

struct PartF44A30 : Part {
    void initialize() override;
    Animation mSetEq;                               // 0x90
    Animation mShow;                                // 0xa8
    Animation mHide;                                // 0xc0
    Animation mRentalSet;                           // 0xd8
    bool mIsWeapon;                                 // 0xf0
};
// family 0x0f44a30 _ZN2ui10PartF44A3010initializeEv
USED void PartF44A30::initialize() {
    if (mIsWeapon) mSetEq = animation("SetEq");
    mShow = animation("Show");
    mHide = animation("Hide");
    mRentalSet = animation("RentalSet");
    mShow->setEnabled(true);
    mHide->setEnabled(false);
    mShow->playAuto(1.0f);
    mRentalSet->setEnabled(true);
}

struct PartF54350 : Part {
    void initialize() override;
    Animation mOn;                                  // 0x90
    Animation mOff;                                 // 0xa8
    Animation mLoop;                                // 0xc0
    Animation mDecide;                              // 0xd8
    Text mTextChoice;                               // 0xf0
    bool mIsNew, m109;                                    // 0x108
};
// family 0x0f54350 _ZN2ui10PartF5435010initializeEv
USED void PartF54350::initialize() {
    mOn = animation("On");
    mOff = animation("Off");
    mLoop = animation("Loop");
    mDecide = animation("Decide");
    mTextChoice = text(this, "T_Choice_00");
    if (mIsNew) {
    mOn->setEnabled(false);
    mOff->setEnabled(true);
    mLoop->setEnabled(false);
    mDecide->setEnabled(false);
    mOff->playAuto(1.0f);
        mIsNew = false;
        m109 = false;
    }
    mOff->stopAtEnd();
}

struct PartF54990 : Part {
    void initialize() override;
    Animation mIn;                                  // 0x90
    Animation mOut;                                 // 0xa8
    Animation mLoop;                                // 0xc0
    Animation mDecide;                              // 0xd8
    bool mIsNew;                                       // 0xf0
};
// family 0x0f54990 _ZN2ui10PartF5499010initializeEv
USED void PartF54990::initialize() {
    mIn = animation("In");
    mOut = animation("Out");
    mLoop = animation("Loop");
    mDecide = animation("Decide");
    if (mIsNew) {
    mIn->setEnabled(false);
    mOut->setEnabled(true);
    mLoop->setEnabled(false);
    mDecide->setEnabled(false);
    mOut->playAuto(1.0f);
        mIsNew = false;
    }
    mOut->stopAtEnd();
}

struct PartF39F70 : Part {
    void initialize() override;
    Animation mIn;                                  // 0x90
    Animation mLoop;                                // 0xa8
    Animation mOut;                                 // 0xc0
    Text mTextInteract;                             // 0xd8
    Pane mWindowInteract;                           // 0xf0
    float _108, mInverseScale;                      // 0x108
};
// family 0x0f39f70 _ZN2ui10PartF39F7010initializeEv
USED void PartF39F70::initialize() {
    mIn = animation("In");
    mLoop = animation("Loop");
    mOut = animation("Out");
    mTextInteract = text(this, "T_Interact_00");
    mWindowInteract = pane(this, "W_Interact_00");
    mInverseScale = 1.0f / mWindowInteract->mScale[0];
    mIn->setEnabled(false);
    mLoop->setEnabled(false);
    mOut->setEnabled(true);
    mOut->stopAtEnd();
}

struct PartF494E0 : Part {
    void initialize() override;
    char _90[0x8];
    Text mTextCollect;                              // 0x98
    Text mTextCollectNum;                           // 0xb0
    Text mTextCollectMaxNum;                        // 0xc8
    Text mTextCollectSlash;                         // 0xe0
    Animation mSet;                                 // 0xf8
};
// family 0x0f494e0 _ZN2ui10PartF494E010initializeEv
USED void PartF494E0::initialize() {
    layout()->mRootPane->setPosition(0.0f, 0.0f, 0.0f);
    mTextCollect = text(this, "T_Collect_00");
    mTextCollectNum = text(this, "T_CollectNum_00");
    mTextCollectMaxNum = text(this, "T_CollectMaxNum_00");
    mTextCollectSlash = text(this, "T_CollectSlash_00");
    mSet = animation("Set");
    setMessage(mTextCollectSlash, "UI:MemorySlash");
}

struct PartF38D80 : Part {
    void initialize() override;
    Animation mIn;                                  // 0x90
    Animation mOut;                                 // 0xa8
    Animation mSetTime;                             // 0xc0
    Text mTextTime;                                 // 0xd8
    Text mTextTime_01;                              // 0xf0
    Text mTextTime_02;                              // 0x108
    Text mTextSign;                                 // 0x120
    Text mT0x138;                                   // 0x138
};
// family 0x0f38d80 _ZN2ui10PartF38D8010initializeEv
USED void PartF38D80::initialize() {
    mIn = animation("In");
    mOut = animation("Out");
    mSetTime = animation("SetTime");
    mTextTime = text(this, "T_Time_00");
    mTextTime_01 = text(this, "T_Time_01");
    mTextTime_02 = text(this, "T_Time_02");
    mTextSign = text(this, "T_Sign_00");
    mT0x138 = text(this, "T_Sign_01");
    setMessage(mTextSign, "UI:TimerSymbolMinute");
    setMessage(mT0x138, "UI:TimerSymbolSecond");
    setVisible(false);
}

struct PartF76570 : Part {
    void initialize() override;
    Animation mProgress;                            // 0x90
    Text mTextTaskStatus;                           // 0xa8
    Text mTextTaskStatus_01;                        // 0xc0
    Text mT0xd8;                                    // 0xd8
};
// family 0x0f76570 _ZN2ui10PartF7657010initializeEv
USED void PartF76570::initialize() {
    mProgress = animation("Progress");
    mTextTaskStatus = text(this, "T_TaskStatus_00");
    mTextTaskStatus_01 = text(this, "T_TaskStatus_01");
    mT0xd8 = text(this, "T_TaskStatus_02");
    setMessage(mTextTaskStatus, "UI:PnlCommonStatusConstructing");
    setMessage(mTextTaskStatus_01, "UI:PnlCommonStatusCompletion");
    setMessage(mT0xd8, "UI:PnlCommonStatusClear");
    mProgress->stop(0.0f);
}

struct PartF6A660 : Part {
    void initialize() override;
    Animation mStateUp;                             // 0x90
    Animation mStateLeft;                           // 0xa8
    Animation mStateRight;                          // 0xc0
    Animation mStateDown;                           // 0xd8
    Pane mPictureStage;                             // 0xf0
    Pane mPictureChest;                             // 0x108
    Pane mPictureBoss;                              // 0x120
    Pane mPictureStart;                             // 0x138
    Pane mPictureEx;                                // 0x150
    Animation mStateNormal;                         // 0x168
    char _180[0x78];
    Animation mStepPosition;                        // 0x1f8
    Animation mExAssign;                            // 0x210
    Animation mExSet;                               // 0x228
    char _240[0x90];
    Pane mNodeVisible;                              // 0x2d0
    Part mLayoutAlert;                              // 0x2e8
    char _378[0x70];
    bool m3e8, m3e9;                                    // 0x3e8
};
// family 0x0f6a660 _ZN2ui10PartF6A66010initializeEv
USED void PartF6A660::initialize() {
    mLayoutAlert.attach(this, "L_Alert_00");
    mLayoutAlert.setVisible(false);
    mStateUp = animation("StateUp_00");
    mStateDown = animation("StateDown_00");
    mStateRight = animation("StateRight_00");
    mStateLeft = animation("StateLeft_00");
    mPictureStage = pane(this, "P_Stage_00");
    mPictureChest = pane(this, "P_Chest_00");
    mPictureBoss = pane(this, "P_Boss_00");
    mPictureStart = pane(this, "P_Start_00");
    mPictureEx = pane(this, "P_Ex_00");
    mStateNormal = animation("StateNormal");
    mStepPosition = animation("StepPosition_00");
    mExAssign = animation("ExAssign");
    mExSet = animation("ExSet");
    mNodeVisible = pane(this, "N_Visible_00");
    mExAssign->setEnabled(false);
    mStateNormal->playAuto(1.0f);
    m3e8 = false;
    m3e9 = false;
}

void showTab(Part* panel, void* tabs, int index);   // 0x0f70090
struct PartF620B0 : Part {
    void initialize() override;
    void m_f62c00();                                // 0x0f62c00
    void m_f62ff0();                                // 0x0f62ff0
    void m_f63190(int);                             // 0x0f63190
    void m_f627e0();                                // 0x0f627e0
    void m_f631f0();                                // 0x0f631f0
    void m_f632c0();                                // 0x0f632c0
    Part mLayoutPageCenter;                         // 0x90
    char _120[0x710];
    Part mLayoutPageLeft;                           // 0x830
    char _8c0[0x710];
    Part mLayoutPageRight;                          // 0xfd0
    char _1060[0x710];
    Part mLayoutPageLeft_01;                        // 0x1770
    char _1800[0x710];
    Part mLayoutPageRight_01;                       // 0x1f10
    char _1fa0[0x710];
    char mTabs[0x1b0];                              // 0x26b0
    bool mIsShown[18];                              // 0x2860
    int mPositions[18][2];                          // 0x2874
    Part mLayoutTabPanel;                           // 0x2908
    char _2998[0x1490];
    Animation mPageNext;                            // 0x3e28
    Animation mPageBack;                            // 0x3e40
    char _3e58[0x18];
    Animation mOutDisable;                          // 0x3e70
    Animation mInDisable;                           // 0x3e88
};
// family 0x0f620b0 _ZN2ui10PartF620B010initializeEv
USED void PartF620B0::initialize() {
    mLayoutPageCenter.attach(this, "L_PageCenter_00");
    mLayoutPageLeft.attach(this, "L_PageLeft_00");
    mLayoutPageRight.attach(this, "L_PageRight_00");
    mLayoutPageLeft_01.attach(this, "L_PageLeft_01");
    mLayoutPageRight_01.attach(this, "L_PageRight_01");
    mLayoutTabPanel.attach(this, "L_TabPanel_00");
    mPageNext = animation("PageNext");
    mPageBack = animation("PageBack");
    mOutDisable = animation("OutDisable_00");
    mInDisable = animation("InDisable_00");
    for (int i = 0; i < 18; i++) {
        mIsShown[i] = true;
        mPositions[i][0] = 0;
        mPositions[i][1] = 0;
    }
    m_f62c00();
    showTab(&mLayoutTabPanel, mTabs, 0);
    m_f62ff0();
    m_f63190(0);
    m_f627e0();
    m_f631f0();
    m_f632c0();
}
}
