// build: lto
#include "actor/std.h"
#include "ui/Part.h"
#include "ui/Steps.h"
#define USED __attribute__((used))
namespace ui {
struct PartF728B0 : Part {
    void initialize() override;
    Text mTextTaskName;                             // 0x90
    Text mTextTimeNum;                              // 0xa8
    Text mTextTimeLimit;                            // 0xc0
    Text mTextHeartNum;                             // 0xd8
    Pane mNodeWepon;                                // 0xf0
    Pane mNodeHeart;                                // 0x108
    Pane mNodeTimeLimit;                            // 0x120
    Part mLayoutTaskBoss;                           // 0x138
    char _1c8[0x38];
    Part mLayoutTaskStart;                          // 0x200
    char _290[0x38];
    Part mLayoutTaskPoint_01;                       // 0x2c8
    char _358[0x50];
    Part mLayoutTaskPoint_02;                       // 0x3a8
    char _438[0x50];
    Part mLayoutTaskPoint_03;                       // 0x488
    char _518[0x68];
    nn::ui2d::TagProcessor mTag;                    // 0x580
};
// family 0x0f728b0 _ZN2ui10PartF728B010initializeEv
USED void PartF728B0::initialize() {
    mTextTaskName = text(this, "T_TaskName_00");
    mTextTimeNum = text(this, "T_TimeNum_00");
    mTextTimeLimit = text(this, "T_TimeLimit_00");
    mTextHeartNum = text(this, "T_HeartNum_00");
    mTextTaskName->setTagProcessor(&mTag);
    mNodeWepon = pane(this, "N_Wepon_00");
    mNodeHeart = pane(this, "N_Heart_00");
    mNodeTimeLimit = pane(this, "N_TimeLimit_00");
    mLayoutTaskBoss.attach(this, "L_TaskBoss_00");
    mLayoutTaskStart.attach(this, "L_TaskStart_00");
    mLayoutTaskPoint_01.attach(this, "L_TaskPoint_01");
    mLayoutTaskPoint_02.attach(this, "L_TaskPoint_02");
    mLayoutTaskPoint_03.attach(this, "L_TaskPoint_03");
    setMessage(mTextTimeLimit, "UI:PnlMenuRestrictionTime");
}

struct PartF75690 : Part {
    void initialize() override;
    void m_f75cb0();                                // 0x0f75cb0
    Animation mOn;                                  // 0x90
    Animation mLoop;                                // 0xa8
    Animation mOff;                                 // 0xc0
    Animation mEnable;                              // 0xd8
    Animation mDisable;                             // 0xf0
    Animation mNotice;                              // 0x108
    Text mTextTaskName;                             // 0x120
    nn::ui2d::TagProcessor mTag;                    // 0x138
    Part mLayoutProgress;                           // 0x250
};
// family 0x0f75690 _ZN2ui10PartF7569010initializeEv
USED void PartF75690::initialize() {
    mOn = animation("On");
    mLoop = animation("Loop");
    mOff = animation("Off");
    mEnable = animation("Enable");
    mDisable = animation("Disable");
    mNotice = animation("Notice");
    mTextTaskName = text(this, "T_TaskName_00");
    mTextTaskName->setTagProcessor(&mTag);
    mLayoutProgress.attach(this, "L_Progress_00");
    m_f75cb0();
    mNotice->stop(0.0f);
}

struct PartF739A0 : Part {
    void initialize() override;
    void enterDeactive(int);                        // 0x0f74240
    void updateDeactive();                          // 0x0f74250
    void enterIn(int);                              // 0x0f74260
    void updateIn();                                // 0x0f742e0
    void updateLoop();                              // 0x0f74340
    void updateSelect();                            // 0x0f747b0
    void enterOut(int);                             // 0x0f74820
    void updateOut();                               // 0x0f74880
    Steps<PartF739A0, 5> mSteps;                    // 0x90
    Animation mIn;                                  // 0x200
    Animation mOut;                                 // 0x218
    Animation mChoice;                              // 0x230
    Text mTextPanelTheme;                           // 0x248
    Text mTextPanelExplanation;                     // 0x260
    Picture mA_Choice;                              // 0x278
    Part mLayoutBtn;                                // 0x290
    char _320[0x60];
    Part mLayoutBtn_01;                             // 0x380
    char _410[0x60];
    Part mLayoutBtn_02;                             // 0x470
    char _500[0x60];
    nn::ui2d::TagProcessor mTag;                    // 0x560
    nn::ui2d::TagProcessor mTag2;                   // 0x678
};
// family 0x0f739a0 _ZN2ui10PartF739A010initializeEv
USED void PartF739A0::initialize() {
    mIn = animation("In");
    mOut = animation("Out");
    mChoice = animation("Choice");
    mTextPanelTheme = text(this, "T_PanelTheme_00");
    mTextPanelExplanation = text(this, "T_PanelExplanation_00");
    mTextPanelTheme->setTagProcessor(&mTag);
    mTextPanelExplanation->setTagProcessor(&mTag2);
    mA_Choice = picture(this, "A_Choice_00");
    mLayoutBtn.attach(this, "L_Btn_00");
    mLayoutBtn_01.attach(this, "L_Btn_01");
    mLayoutBtn_02.attach(this, "L_Btn_02");
    mSteps.setOwner(this);
    mSteps.set(0, "Deactive", &PartF739A0::enterDeactive, &PartF739A0::updateDeactive, nullptr);
    mSteps.set(1, "In", &PartF739A0::enterIn, &PartF739A0::updateIn, nullptr);
    mSteps.set(2, "Loop", nullptr, &PartF739A0::updateLoop, nullptr);
    mSteps.set(3, "Select", nullptr, &PartF739A0::updateSelect, nullptr);
    mSteps.set(4, "Out", &PartF739A0::enterOut, &PartF739A0::updateOut, nullptr);
    mSteps.change(0);
    mIn->setEnabled(false);
    mOut->setEnabled(true);
    mOut->stopAtEnd();
}

struct PartF70750 : Part {
    void initialize() override;
    void m_f70f00();                                // 0x0f70f00
    void m_f70f70();                                // 0x0f70f70
    void m_f70fe0(int);                             // 0x0f70fe0
    Animation mOn;                                  // 0x90
    Animation mLoop;                                // 0xa8
    Animation mOff;                                 // 0xc0
    Animation mPointerOn;                           // 0xd8
    Animation mPointerLoop;                         // 0xf0
    Animation mPointerOff;                          // 0x108
    Animation mEnable;                              // 0x120
    Animation mDisable;                             // 0x138
    int _150;
    nn::ui2d::Rectangle mArea;                      // 0x154
};
// family 0x0f70750 _ZN2ui10PartF7075010initializeEv
USED void PartF70750::initialize() {
    mOn = animation("On");
    mLoop = animation("Loop");
    mOff = animation("Off");
    mPointerOn = animation("PointerOn");
    mPointerLoop = animation("PointerLoop");
    mPointerOff = animation("PointerOff");
    mEnable = animation("Enable");
    mDisable = animation("Disable");
    Pane way = pane(this, "B_WayCategory_00");
    mArea = way->rectangle();
    m_f70f00();
    m_f70f70();
    m_f70fe0(1);
}

struct PartF71820 : Part {
    void initialize() override;
    void m_f72080();                                // 0x0f72080
    void m_f720f0();                                // 0x0f720f0
    void m_f72160(int);                             // 0x0f72160
    Animation mOn;                                  // 0x90
    Animation mLoop;                                // 0xa8
    Animation mOff;                                 // 0xc0
    Animation mPointerOn;                           // 0xd8
    Animation mPointerLoop;                         // 0xf0
    Animation mPointerOff;                          // 0x108
    Animation mWay;                                 // 0x120
    Animation mEnable;                              // 0x138
    Animation mDisable;                             // 0x150
    int _168;
    nn::ui2d::Rectangle mArea;                      // 0x16c
};
// family 0x0f71820 _ZN2ui10PartF7182010initializeEv
USED void PartF71820::initialize() {
    mOn = animation("On");
    mLoop = animation("Loop");
    mOff = animation("Off");
    mPointerOn = animation("PointerOn");
    mPointerLoop = animation("PointerLoop");
    mPointerOff = animation("PointerOff");
    mWay = animation("Way");
    mEnable = animation("Enable");
    mDisable = animation("Disable");
    Pane way = pane(this, "B_Way_00");
    mArea = way->rectangle();
    m_f72080();
    m_f720f0();
    m_f72160(1);
}
}
