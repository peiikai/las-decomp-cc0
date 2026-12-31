// build: lto
#include "actor/std.h"
#include "ui/Part.h"
#include "ui/Steps.h"
#define USED __attribute__((used))
namespace ui {
// The three lookups of a pane by name (include/ui/Part.h).
// family 0x0e68ef0 _ZN2ui4findIN2nn4ui2d7TextBoxEEENS_6HandleIT_EEPNS_4PartERKN3ore10StringViewE
// family 0x0e7ff40 _ZN2ui4findIN2nn4ui2d4PaneEEENS_6HandleIT_EEPNS_4PartERKN3ore10StringViewE
// family 0x0eac7f0 _ZN2ui4findIN2nn4ui2d7PictureEEENS_6HandleIT_EEPNS_4PartERKN3ore10StringViewE
struct PartF346A0 : Part {
    void initialize() override;
    Animation mOn;                                  // 0x90
    Animation mOff;                                 // 0xa8
    Animation mLoop;                                // 0xc0
    Animation mDecide;                              // 0xd8
    Animation mNormal;                              // 0xf0
    Animation mDisable;                             // 0x108
    Text mTextList;                                 // 0x120
};
// family 0x0f346a0 _ZN2ui10PartF346A010initializeEv
USED void PartF346A0::initialize() {
    mOn = animation("On");
    mOff = animation("Off");
    mLoop = animation("Loop");
    mDecide = animation("Decide");
    mNormal = animation("Normal");
    mDisable = animation("Disable");
    mTextList = text(this, "T_List_00");
    mOn->setEnabled(false);
    mLoop->setEnabled(false);
    mDecide->setEnabled(false);
    mNormal->setEnabled(false);
    mDisable->setEnabled(false);
    mOff->setEnabled(true);
    mOff->stopAtEnd();
}

struct PartF35000 : Part {
    void initialize() override;
    Animation mIn;                                  // 0x90
    Animation mOut;                                 // 0xa8
    Part mLayoutChoice;                             // 0xc0
    char _150[0x80];
    Part mLayoutChoice_01;                          // 0x1d0
};
// family 0x0f35000 _ZN2ui10PartF3500010initializeEv
USED void PartF35000::initialize() {
    mIn = animation("In");
    mOut = animation("Out");
    mLayoutChoice.attach(this, "L_Choice_00");
    mLayoutChoice_01.attach(this, "L_Choice_01");
    mIn->setEnabled(false);
    mOut->setEnabled(true);
    mOut->stopAtEnd();
}

struct PartF35DE0 : Part {
    void initialize() override;
    Animation mOn;                                  // 0x90
    Animation mOff;                                 // 0xa8
    Animation mEnable;                              // 0xc0
    Animation mDisable;                             // 0xd8
};
// family 0x0f35de0 _ZN2ui10PartF35DE010initializeEv
USED void PartF35DE0::initialize() {
    mOn = animation("On");
    mOff = animation("Off");
    mEnable = animation("Enable");
    mDisable = animation("Disable");
}

struct PartF36810 : Part {
    void initialize() override;
    void m_f346a0();                                // 0x0f346a0
    char _90[0xa8];
    Pane mNodePlayer;                               // 0x138
    Pane mNodeBoss;                                 // 0x150
};
// family 0x0f36810 _ZN2ui10PartF3681010initializeEv
USED void PartF36810::initialize() {
    m_f346a0();
    mNodePlayer = pane(this, "N_Player_00");
    mNodePlayer->setVisible(false);
    mNodeBoss = pane(this, "N_Boss_00");
    mNodeBoss->setVisible(false);
}

struct PartF36AA0 : Part {
    void initialize() override;
    void m_f36ed0();                                // 0x0f36ed0
    Animation mOn;                                  // 0x90
    Animation mOff;                                 // 0xa8
};
// family 0x0f36aa0 _ZN2ui10PartF36AA010initializeEv
USED void PartF36AA0::initialize() {
    setVisible(true);
    mOn = animation("On");
    mOff = animation("Off");
    m_f36ed0();
}

struct PartF38A20 : Part {
    void initialize() override;
    Animation mOn;                                  // 0x90
    Animation mIndoor;                              // 0xa8
    Animation mSideview;                            // 0xc0
};
// family 0x0f38a20 _ZN2ui10PartF38A2010initializeEv
USED void PartF38A20::initialize() {
    mOn = animation("On");
    mIndoor = animation("Indoor");
    mSideview = animation("Sideview");
}

struct PartF39A20 : Part {
    void initialize() override;
    Animation mLoop;                                // 0x90
    Animation mOff;                                 // 0xa8
    Animation mDecide;                              // 0xc0
    Text mTextBtn;                                  // 0xd8
};
// family 0x0f39a20 _ZN2ui10PartF39A2010initializeEv
USED void PartF39A20::initialize() {
    mLoop = animation("Loop");
    mOff = animation("Off");
    mDecide = animation("Decide");
    mTextBtn = text(this, "T_Btn_00");
}

struct PartF3A560 : Part {
    void initialize() override;
    void enterDeactive(int);                        // 0x0f3abd0
    void updateDeactive();                          // 0x0f3abe0
    void enterOn(int);                              // 0x0f3abf0
    void updateOn();                                // 0x0f3ac00
    void enterLoop(int);                            // 0x0f3ac60
    void updateLoop();                              // 0x0f3ac70
    void enterOff(int);                             // 0x0f3ac90
    void updateOff();                               // 0x0f3aca0
    Steps<PartF3A560, 4> mSteps;                    // 0x90
    Animation mOn;                                  // 0x1d0
    Animation mLoop;                                // 0x1e8
    Animation mOff;                                 // 0x200
    Animation mSetMark;                             // 0x218
};
// family 0x0f3a560 _ZN2ui10PartF3A56010initializeEv
USED void PartF3A560::initialize() {
    mSteps.setOwner(this);
    mSteps.set(0, "Deactive", &PartF3A560::enterDeactive, &PartF3A560::updateDeactive, nullptr);
    mSteps.set(1, "On", &PartF3A560::enterOn, &PartF3A560::updateOn, nullptr);
    mSteps.set(2, "Loop", &PartF3A560::enterLoop, &PartF3A560::updateLoop, nullptr);
    mSteps.set(3, "Off", &PartF3A560::enterOff, &PartF3A560::updateOff, nullptr);
    mOn = animation("On");
    mLoop = animation("Loop");
    mOff = animation("Off");
    mSetMark = animation("SetMark");
    mOn->setEnabled(true);
    mLoop->setEnabled(false);
    mOff->setEnabled(false);
    mOn->mFrame = 0.0f;
}

struct PartF3B310 : Part {
    void initialize() override;
    Animation mOn;                                  // 0x90
    Animation mOff;                                 // 0xa8
    Animation mPlainOnOff;                          // 0xc0
    Animation mActive;                              // 0xd8
    Animation mDeactive;                            // 0xf0
    Animation mZoomIn;                              // 0x108
    Animation mZoomOut;                             // 0x120
    char _138[0x18];
    bool m150;                                      // 0x150
};
// family 0x0f3b310 _ZN2ui10PartF3B31010initializeEv
USED void PartF3B310::initialize() {
    mOn = animation("On");
    mOff = animation("Off");
    mPlainOnOff = animation("PlainOnOff");
    mActive = animation("Active");
    mDeactive = animation("Deactive");
    mZoomIn = animation("ZoomIn");
    mZoomOut = animation("ZoomOut");
    mOn->setEnabled(false);
    mOff->setEnabled(false);
    mActive->setEnabled(false);
    mDeactive->setEnabled(false);
    mZoomIn->setEnabled(false);
    mZoomOut->setEnabled(false);
    m150 = 1;
    setVisible(false);
}

struct PartF41110 : Part {
    void initialize() override;
    Animation mIn;                                  // 0x90
    Animation mOut;                                 // 0xa8
    Text mTextBossName;                             // 0xc0
};
// family 0x0f41110 _ZN2ui10PartF4111010initializeEv
USED void PartF41110::initialize() {
    mIn = animation("In");
    mOut = animation("Out");
    mTextBossName = text(this, "T_BossName_00");
    mIn->setEnabled(false);
    mOut->setEnabled(false);
    setVisible(true);
}

struct PartF41500 : Part {
    void initialize() override;
    Animation mIn;                                  // 0x90
    Animation mOut;                                 // 0xa8
};
// family 0x0f41500 _ZN2ui10PartF4150010initializeEv
USED void PartF41500::initialize() {
    mIn = animation("In");
    mOut = animation("Out");
    mIn->setEnabled(true);
    mOut->setEnabled(false);
    mIn->mFrame = 0.0f;
}

struct PartF417E0 : Part {
    void initialize() override;
    Animation mIn;                                  // 0x90
    Animation mOut;                                 // 0xa8
};
// family 0x0f417e0 _ZN2ui10PartF417E010initializeEv
USED void PartF417E0::initialize() {
    mIn = animation("In");
    mOut = animation("Out");
    mIn->setEnabled(true);
    mOut->setEnabled(false);
    mIn->mFrame = 0.0f;
}

struct PartF419D0 : Part {
    void initialize() override;
    char _90[0x8];
    Animation mInOut;                               // 0x98
    Text mTextLocation;                             // 0xb0
};
// family 0x0f419d0 _ZN2ui10PartF419D010initializeEv
USED void PartF419D0::initialize() {
    mInOut = animation("InOut");
    mTextLocation = text(this, "T_Location_00");
    mInOut->setEnabled(false);
}

struct PartF43580 : Part {
    void initialize() override;
    void enterIn(int);                              // 0x0f43b40
    void updateIn();                                // 0x0f43b50
    void enterOut(int);                             // 0x0f43bb0
    void updateOut();                               // 0x0f43bc0
    void enterLoop(int);                            // 0x0f43c20
    void updateLoop();                              // 0x0f43c30
    void updateDeactive();                          // 0x0f43c90
    void updateReqActivate();                       // 0x0f43cc0
    Steps<PartF43580, 5> mSteps;                    // 0x90
    Animation mIn;                                  // 0x200
    Animation mOut;                                 // 0x218
    Animation mLoop;                                // 0x230
};
// family 0x0f43580 _ZN2ui10PartF4358010initializeEv
USED void PartF43580::initialize() {
    mIn = animation("In");
    mOut = animation("Out");
    mLoop = animation("Loop");
    mOut->setEnabled(false);
    mLoop->setEnabled(false);
    mIn->setEnabled(true);
    mIn->stopAtStart();
    mSteps.setOwner(this);
    mSteps.set(0, "In", &PartF43580::enterIn, &PartF43580::updateIn, nullptr);
    mSteps.set(1, "Out", &PartF43580::enterOut, &PartF43580::updateOut, nullptr);
    mSteps.set(2, "Loop", &PartF43580::enterLoop, &PartF43580::updateLoop, nullptr);
    mSteps.set(3, "Deactive", nullptr, &PartF43580::updateDeactive, nullptr);
    mSteps.set(4, "ReqActivate", nullptr, &PartF43580::updateReqActivate, nullptr);
    mSteps.change(3);
}

struct PartF441F0 : Part {
    void initialize() override;
    Animation mSet0;                                // 0x90
    Animation mSet1;                                // 0xa8
    Animation mUnSet;                               // 0xc0
    Animation mActive;                              // 0xd8
    Animation mInactive;                            // 0xf0
    Animation mRentalSet;                           // 0x108
    Part mLayoutItem;                               // 0x120
    char _1b0[0xa0];
    Pane mNodeCursor;                               // 0x250
};
// family 0x0f441f0 _ZN2ui10PartF441F010initializeEv
USED void PartF441F0::initialize() {
    mSet0 = animation("Set0");
    mSet1 = animation("Set1");
    mUnSet = animation("UnSet");
    mActive = animation("Active");
    mInactive = animation("Inactive");
    mRentalSet = animation("RentalSet");
    mActive->setEnabled(false);
    mInactive->setEnabled(true);
    mInactive->playAuto(1.0f);
    mRentalSet->setEnabled(true);
    mRentalSet->stop(0.0f);
    mNodeCursor = pane(this, "N_Cursor_00");
    mLayoutItem.attach(this, "L_Item_00");
    mSet0->setEnabled(false);
    mSet1->setEnabled(false);
    mUnSet->setEnabled(true);
    mUnSet->playAuto(1.0f);
}

struct PartF44E30 : Part {
    void initialize() override;
    void m_f45170();                                // 0x0f45170
    Animation mLoop;                                // 0x90
    Animation mOff;                                 // 0xa8
    Animation mCollectIn;                           // 0xc0
    Animation mItemIn;                              // 0xd8
};
// family 0x0f44e30 _ZN2ui10PartF44E3010initializeEv
USED void PartF44E30::initialize() {
    mLoop = animation("Loop");
    mOff = animation("Off");
    mCollectIn = animation("CollectIn");
    mItemIn = animation("ItemIn");
    mCollectIn->setEnabled(false);
    mItemIn->setEnabled(true);
    mItemIn->stopAtEnd();
    m_f45170();
}

struct PartF45300 : Part {
    void initialize() override;
    Animation mSetDollItem;                         // 0x90
};
// family 0x0f45300 _ZN2ui10PartF4530010initializeEv
USED void PartF45300::initialize() {
    mSetDollItem = animation("SetDollItem");
}

struct PartF455E0 : Part {
    void initialize() override;
    Animation mSetItem;                             // 0x90
    Animation mNumPosFullOn;                        // 0xa8
    Animation mNumPosFullOff;                       // 0xc0
    Animation mNumPosGet;                           // 0xd8
    Animation mRentalSet;                           // 0xf0
    Text mTextItemNum;                              // 0x108
};
// family 0x0f455e0 _ZN2ui10PartF455E010initializeEv
USED void PartF455E0::initialize() {
    mSetItem = animation("SetItem_00");
    mNumPosFullOn = animation("NumPosFullOn");
    mNumPosFullOff = animation("NumPosFullOff");
    mNumPosGet = animation("NumPosGet");
    mRentalSet = animation("RentalSet");
    mNumPosFullOff->setEnabled(true);
    mNumPosFullOn->setEnabled(false);
    mRentalSet->setEnabled(true);
    mRentalSet->stop(0.0f);
    mTextItemNum = text(this, "T_ItemNum_00");
}

struct PartF45DD0 : Part {
    void initialize() override;
    Animation mShow;                                // 0x90
    Animation mHide;                                // 0xa8
    Animation mEnable;                              // 0xc0
    Animation mDisable;                             // 0xd8
};
// family 0x0f45dd0 _ZN2ui10PartF45DD010initializeEv
USED void PartF45DD0::initialize() {
    mShow = animation("Show");
    mHide = animation("Hide");
    mShow->setEnabled(true);
    mHide->setEnabled(false);
    mShow->playAuto(1.0f);
    mEnable = animation("Enable");
    mDisable = animation("Disable");
    mEnable->setEnabled(true);
    mEnable->playAuto(1.0f);
    mDisable->setEnabled(false);
}

struct PartF462B0 : Part {
    void initialize() override;
    Animation mSetTrdItem;                          // 0x90
};
// family 0x0f462b0 _ZN2ui10PartF462B010initializeEv
USED void PartF462B0::initialize() {
    mSetTrdItem = animation("SetTrdItem");
}

struct PartF463C0 : Part {
    void initialize() override;
    Animation mOn;                                  // 0x90
    Animation mLoop;                                // 0xa8
    Animation mOff;                                 // 0xc0
    Animation mDecide;                              // 0xd8
};
// family 0x0f463c0 _ZN2ui10PartF463C010initializeEv
USED void PartF463C0::initialize() {
    mOn = animation("On");
    mLoop = animation("Loop");
    mOff = animation("Off");
    mDecide = animation("Decide");
    mOn->setEnabled(true);
    mLoop->setEnabled(false);
    mOff->setEnabled(false);
    mDecide->setEnabled(false);
    mOn->stopAtStart();
}

struct PartF48410 : Part {
    void initialize() override;
    Animation mOn;                                  // 0x90
    Animation mLoop;                                // 0xa8
    Animation mOff;                                 // 0xc0
    Animation mNormal;                              // 0xd8
    Animation mDisable;                             // 0xf0
    Animation mSetMark;                             // 0x108
};
// family 0x0f48410 _ZN2ui10PartF4841010initializeEv
USED void PartF48410::initialize() {
    mOn = animation("On");
    mLoop = animation("Loop");
    mOff = animation("Off");
    mNormal = animation("Normal");
    mDisable = animation("Disable");
    mSetMark = animation("SetMark");
}

struct PartF49250 : Part {
    void initialize() override;
    Animation mWay;                                 // 0x90
};
// family 0x0f49250 _ZN2ui10PartF4925010initializeEv
USED void PartF49250::initialize() {
    mWay = animation("Way");
}

struct PartF4FB80 : Part {
    void initialize() override;
    void enterDeactive(int);                        // 0x0f50820
    void updateDeactive();                          // 0x0f50830
    void enterOn(int);                              // 0x0f50840
    void updateOn();                                // 0x0f508d0
    void enterWait(int);                            // 0x0f50930
    void updateWait();                              // 0x0f509c0
    void enterOff(int);                             // 0x0f509d0
    void updateOff();                               // 0x0f50a60
    Steps<PartF4FB80, 4> mSteps;                    // 0x90
    Part mLayoutMemoryMark;                         // 0x1d0
    char _260[0x1a0];
    Part mLayoutWay;                                // 0x400
    char _490[0x18];
    Text mTextItem;                                 // 0x4a8
    Text mTextItemNum;                              // 0x4c0
    Picture mA_Item;                                // 0x4d8
    Animation mOn;                                  // 0x4f0
    Animation mLoop;                                // 0x508
    Animation mOff;                                 // 0x520
    Animation mDecide;                              // 0x538
    Animation mNormal;                              // 0x550
    Animation mDisable;                             // 0x568
    Animation mShow;                                // 0x580
    Animation mHide;                                // 0x598
};
// family 0x0f4fb80 _ZN2ui10PartF4FB8010initializeEv
USED void PartF4FB80::initialize() {
    mSteps.setOwner(this);
    mSteps.set(0, "Deactive", &PartF4FB80::enterDeactive, &PartF4FB80::updateDeactive, nullptr);
    mSteps.set(1, "On", &PartF4FB80::enterOn, &PartF4FB80::updateOn, nullptr);
    mSteps.set(2, "Wait", &PartF4FB80::enterWait, &PartF4FB80::updateWait, nullptr);
    mSteps.set(3, "Off", &PartF4FB80::enterOff, &PartF4FB80::updateOff, nullptr);
    mLayoutMemoryMark.attach(this, "L_MemoryMark_00");
    mLayoutWay.attach(this, "L_Way_00");
    mTextItem = text(this, "T_Item_00");
    mTextItemNum = text(this, "T_ItemNum_00");
    mA_Item = picture(this, "A_Item_00");
    mOn = animation("On");
    mLoop = animation("Loop");
    mOff = animation("Off");
    mDecide = animation("Decide");
    mNormal = animation("Normal");
    mDisable = animation("Disable");
    mShow = animation("Show");
    mHide = animation("Hide");
    mOn->setEnabled(false);
    mLoop->setEnabled(false);
    mOff->setEnabled(false);
    mDecide->setEnabled(false);
    mOff->setEnabled(true);
    mOff->playAuto(1.0f);
    mNormal->setEnabled(false);
    mDisable->setEnabled(false);
    mShow->setEnabled(false);
    mHide->setEnabled(false);
    mHide->setEnabled(true);
    mHide->playAuto(1.0f);
}

struct PartF51310 : Part {
    void initialize() override;
    void enterDeactive(int);                        // 0x0f51940
    void updateDeactive();                          // 0x0f51950
    void enterOn(int);                              // 0x0f51960
    void updateOn();                                // 0x0f519e0
    void enterWait(int);                            // 0x0f51a40
    void updateWait();                              // 0x0f51ac0
    void enterOff(int);                             // 0x0f51ad0
    void updateOff();                               // 0x0f51b50
    Steps<PartF51310, 4> mSteps;                    // 0x90
    Animation mOn;                                  // 0x1d0
    Animation mLoop;                                // 0x1e8
    Animation mOff;                                 // 0x200
    Animation mSetMark;                             // 0x218
};
// family 0x0f51310 _ZN2ui10PartF5131010initializeEv
USED void PartF51310::initialize() {
    mSteps.setOwner(this);
    mSteps.set(0, "Deactive", &PartF51310::enterDeactive, &PartF51310::updateDeactive, nullptr);
    mSteps.set(1, "On", &PartF51310::enterOn, &PartF51310::updateOn, nullptr);
    mSteps.set(2, "Wait", &PartF51310::enterWait, &PartF51310::updateWait, nullptr);
    mSteps.set(3, "Off", &PartF51310::enterOff, &PartF51310::updateOff, nullptr);
    mOn = animation("On");
    mLoop = animation("Loop");
    mOff = animation("Off");
    mSetMark = animation("SetMark");
    mOn->setEnabled(false);
    mLoop->setEnabled(false);
    mOff->setEnabled(false);
    mOff->setEnabled(true);
    mOff->playAuto(1.0f);
}

struct PartF521E0 : Part {
    void initialize() override;
    void enterDeactive(int);                        // 0x0f529c0
    void updateDeactive();                          // 0x0f529d0
    void enterOn(int);                              // 0x0f529e0
    void updateOn();                                // 0x0f52aa0
    void enterWait(int);                            // 0x0f52b00
    void updateWait();                              // 0x0f52bc0
    void enterOff(int);                             // 0x0f52bd0
    void updateOff();                               // 0x0f52c90
    Steps<PartF521E0, 4> mSteps;                    // 0x90
    Animation mOn;                                  // 0x1d0
    Animation mLoop;                                // 0x1e8
    Animation mOff;                                 // 0x200
    Animation mEnable;                              // 0x218
    Animation mDisable;                             // 0x230
    Animation mDefault;                             // 0x248
};
// family 0x0f521e0 _ZN2ui10PartF521E010initializeEv
USED void PartF521E0::initialize() {
    mSteps.setOwner(this);
    mSteps.set(0, "Deactive", &PartF521E0::enterDeactive, &PartF521E0::updateDeactive, nullptr);
    mSteps.set(1, "On", &PartF521E0::enterOn, &PartF521E0::updateOn, nullptr);
    mSteps.set(2, "Wait", &PartF521E0::enterWait, &PartF521E0::updateWait, nullptr);
    mSteps.set(3, "Off", &PartF521E0::enterOff, &PartF521E0::updateOff, nullptr);
    mOn = animation("On");
    mLoop = animation("Loop");
    mOff = animation("Off");
    mEnable = animation("Enable");
    mDisable = animation("Disable");
    mDefault = animation("Default");
    mOn->setEnabled(false);
    mLoop->setEnabled(false);
    mOff->setEnabled(false);
    mDisable->setEnabled(false);
    mEnable->setEnabled(false);
    mDefault->setEnabled(false);
    mDefault->setEnabled(false);
    mDefault->playAuto(1.0f);
}

struct PartF55920 : Part {
    void initialize() override;
    void updateWait();                              // 0x0f55de0
    void updateOff();                               // 0x0f55df0
    void updateOn();                                // 0x0f55e50
    Steps<PartF55920, 3> mSteps;                    // 0x90
    Animation mOn;                                  // 0x190
    Animation mOff;                                 // 0x1a8
};
// family 0x0f55920 _ZN2ui10PartF5592010initializeEv
USED void PartF55920::initialize() {
    mOn = animation("On");
    mOff = animation("Off");
    mSteps.setOwner(this);
    mSteps.set(0, "Wait", nullptr, &PartF55920::updateWait, nullptr);
    mSteps.set(1, "Off", nullptr, &PartF55920::updateOff, nullptr);
    mSteps.set(2, "On", nullptr, &PartF55920::updateOn, nullptr);
    mOn->setEnabled(true);
    mOff->setEnabled(false);
    mOn->stopAtStart();
}

struct PartF582A0 : Part {
    void initialize() override;
    Animation mNormal;                              // 0x90
    Animation mDisable;                             // 0xa8
    char _c0[0x30];
    Text mTextOperation;                            // 0xf0
    bool m108;                                      // 0x108
};
// family 0x0f582a0 _ZN2ui10PartF582A010initializeEv
USED void PartF582A0::initialize() {
    mNormal = animation("Normal");
    mDisable = animation("Disable");
    mTextOperation = text(this, "T_Operation_00");
    mNormal->setEnabled(true);
    mDisable->setEnabled(false);
    mNormal->playAuto(1.0f);
    m108 = 1;
}

struct PartF588B0 : Part {
    void initialize() override;
    void m_f58b00();                                // 0x0f58b00
    Animation mOn;                                  // 0x90
    Animation mLoop;                                // 0xa8
    Animation mOff;                                 // 0xc0
};
// family 0x0f588b0 _ZN2ui10PartF588B010initializeEv
USED void PartF588B0::initialize() {
    mOn = animation("On");
    mLoop = animation("Loop");
    mOff = animation("Off");
    m_f58b00();
}

struct PartF58C60 : Part {
    void initialize() override;
    Animation mDefault;                             // 0x90
    Animation mStateController;                     // 0xa8
    Animation mSet;                                 // 0xc0
    Animation mHold;                                // 0xd8
    Animation mRemove;                              // 0xf0
};
// family 0x0f58c60 _ZN2ui10PartF58C6010initializeEv
USED void PartF58C60::initialize() {
    mDefault = animation("Default");
    mStateController = animation("StateController");
    mSet = animation("Set");
    mHold = animation("Hold");
    mRemove = animation("Remove");
}

struct PartF591B0 : Part {
    void initialize() override;
    void m_f59540();                                // 0x0f59540
    Animation mOn;                                  // 0x90
    Animation mLoop;                                // 0xa8
    Animation mOff;                                 // 0xc0
    Text mTextAlert;                                // 0xd8
};
// family 0x0f591b0 _ZN2ui10PartF591B010initializeEv
USED void PartF591B0::initialize() {
    mOn = animation("On");
    mLoop = animation("Loop");
    mOff = animation("Off");
    mTextAlert = text(this, "T_Alert_00");
    m_f59540();
}

struct PartF5A2C0 : Part {
    void initialize() override;
    void m_f5ad20(int);                             // 0x0f5ad20
    Animation mIn;                                  // 0x90
    Animation mOut;                                 // 0xa8
    Animation mEnableChest;                         // 0xc0
    Animation mDisableChest;                        // 0xd8
    Animation mEnableStep;                          // 0xf0
    Animation mDisableStep;                         // 0x108
    Animation mEnableEx;                            // 0x120
    Animation mDisableEx;                           // 0x138
    Animation mExSet;                               // 0x150
    Animation mWayTop;                              // 0x168
    Animation mWayLeft;                             // 0x180
    Animation mWayRight;                            // 0x198
    Animation mWayBottom;                           // 0x1b0
    Text mTextDoor;                                 // 0x1c8
    Part mLayoutPanelPic;                           // 0x1e0
};
// family 0x0f5a2c0 _ZN2ui10PartF5A2C010initializeEv
USED void PartF5A2C0::initialize() {
    mIn = animation("In");
    mOut = animation("Out");
    mEnableChest = animation("EnableChest");
    mDisableChest = animation("DisableChest");
    mEnableStep = animation("EnableStep");
    mDisableStep = animation("DisableStep");
    mEnableEx = animation("EnableEx");
    mDisableEx = animation("DisableEx");
    mExSet = animation("ExSet");
    mWayTop = animation("WayTop");
    mWayLeft = animation("WayLeft");
    mWayRight = animation("WayRight");
    mWayBottom = animation("WayBottom");
    mTextDoor = text(this, "T_Door_00");
    mLayoutPanelPic.attach(this, "L_PanelPic_00");
    m_f5ad20(0);
    mOut->stopAtEnd();
}

struct PartF5E9D0 : Part {
    void initialize() override;
    Animation mOn;                                  // 0x90
    Animation mLoop;                                // 0xa8
    Animation mOff;                                 // 0xc0
    Text mTextTaskName;                             // 0xd8
};
// family 0x0f5e9d0 _ZN2ui10PartF5E9D010initializeEv
USED void PartF5E9D0::initialize() {
    mOn = animation("On");
    mLoop = animation("Loop");
    mOff = animation("Off");
    mTextTaskName = text(this, "T_TaskName_00");
}

struct PartF67400 : Part {
    void initialize() override;
    Animation mOn;                                  // 0x90
    Animation mLoop;                                // 0xa8
    Animation mOff;                                 // 0xc0
    Animation mEnable;                              // 0xd8
    Animation mDisable;                             // 0xf0
    Animation mShow;                                // 0x108
    Animation mHide;                                // 0x120
    char _138[0x30];
    Part mLayoutPanelPic;                           // 0x168
};
// family 0x0f67400 _ZN2ui10PartF6740010initializeEv
USED void PartF67400::initialize() {
    mOn = animation("On");
    mLoop = animation("Loop");
    mOff = animation("Off");
    mEnable = animation("Enable");
    mDisable = animation("Disable");
    mShow = animation("Show");
    mHide = animation("Hide");
    mLayoutPanelPic.attach(this, "L_PanelPic_00");
}

struct PartF68690 : Part {
    void initialize() override;
    void m_f67400();                                // 0x0f67400
    char _90[0x1a8];
    Animation mEnableChest;                         // 0x238
    Animation mDisableChest;                        // 0x250
    Animation mEnableStep;                          // 0x268
    Animation mDisableStep;                         // 0x280
    Animation mEnableExAssign;                      // 0x298
    Animation mDisableExAssign;                     // 0x2b0
    Animation mEnableKey;                           // 0x2c8
    Animation mDisableKey;                          // 0x2e0
    Animation mEnableEx;                            // 0x2f8
    Animation mDisableEx;                           // 0x310
    Animation mExSet;                               // 0x328
    Animation mWayTop;                              // 0x340
    Animation mWayLeft;                             // 0x358
    Animation mWayRight;                            // 0x370
    Animation mWayBottom;                           // 0x388
    Text mTextKeyLock;                              // 0x3a0
};
// family 0x0f68690 _ZN2ui10PartF6869010initializeEv
USED void PartF68690::initialize() {
    m_f67400();
    mEnableChest = animation("EnableChest");
    mDisableChest = animation("DisableChest");
    mEnableStep = animation("EnableStep");
    mDisableStep = animation("DisableStep");
    mEnableExAssign = animation("EnableExAssign");
    mDisableExAssign = animation("DisableExAssign");
    mEnableKey = animation("EnableKey");
    mDisableKey = animation("DisableKey");
    mEnableEx = animation("EnableEx");
    mDisableEx = animation("DisableEx");
    mExSet = animation("ExSet");
    mWayTop = animation("WayTop");
    mWayLeft = animation("WayLeft");
    mWayRight = animation("WayRight");
    mWayBottom = animation("WayBottom");
    mTextKeyLock = text(this, "T_KeyLock_00");
}

struct PartF6E2E0 : Part {
    void initialize() override;
    Animation mState;                               // 0x90
    Pane mWindowBody;                               // 0xa8
    Pane mWindowBodyLeft;                           // 0xc0
    Pane mWindowBodyRight;                          // 0xd8
    char _f0[0x18];
    Text mTextNotice;                               // 0x108
    Text mTextNoticeLeft;                           // 0x120
    Text mTextNoticeRight;                          // 0x138
};
// family 0x0f6e2e0 _ZN2ui10PartF6E2E010initializeEv
USED void PartF6E2E0::initialize() {
    mState = animation("State");
    mWindowBody = pane(this, "W_Body_00");
    mWindowBodyLeft = pane(this, "W_BodyLeft_00");
    mWindowBodyRight = pane(this, "W_BodyRight_00");
    mTextNotice = text(this, "T_Notice_00");
    mTextNoticeLeft = text(this, "T_NoticeLeft_00");
    mTextNoticeRight = text(this, "T_NoticeRight_00");
}

struct PartF71180 : Part {
    void initialize() override;
    void m_f71680();                                // 0x0f71680
    void m_f716f0(int);                             // 0x0f716f0
    Animation mOn;                                  // 0x90
    Animation mLoop;                                // 0xa8
    Animation mOff;                                 // 0xc0
    Animation mEnable;                              // 0xd8
    Animation mDisable;                             // 0xf0
    Text mTextTab;                                  // 0x108
};
// family 0x0f71180 _ZN2ui10PartF7118010initializeEv
USED void PartF71180::initialize() {
    mOn = animation("On");
    mLoop = animation("Loop");
    mOff = animation("Off");
    mEnable = animation("Enable");
    mDisable = animation("Disable");
    mTextTab = text(this, "T_Tab_00");
    m_f71680();
    m_f716f0(1);
}

struct PartF76220 : Part {
    void initialize() override;
    void m_f76460(int);                             // 0x0f76460
    Animation mStateNormal;                         // 0x90
    Animation mStateOver;                           // 0xa8
    Text mTextTotal;                                // 0xc0
};
// family 0x0f76220 _ZN2ui10PartF7622010initializeEv
USED void PartF76220::initialize() {
    mStateNormal = animation("StateNormal");
    mStateOver = animation("StateOver");
    mTextTotal = text(this, "T_Total_00");
    m_f76460(1);
}

struct PartF772F0 : Part {
    void initialize() override;
    void m_f77610();                                // 0x0f77610
    Animation mIn;                                  // 0x90
    Animation mLoop;                                // 0xa8
    Animation mOut;                                 // 0xc0
    Part mLayoutItem;                               // 0xd8
    char _168[0x60];
    Part mLayoutItem_01;                            // 0x1c8
    char _258[0x60];
    Part mLayoutItem_02;                            // 0x2b8
    char _348[0x60];
    Part mLayoutMarkCursor;                         // 0x3a8
    char _438[0x70];
    unsigned char m4a8;                             // 0x4a8
};
// family 0x0f772f0 _ZN2ui10PartF772F010initializeEv
USED void PartF772F0::initialize() {
    mIn = animation("In");
    mLoop = animation("Loop");
    mOut = animation("Out");
    mIn->setEnabled(true);
    mLoop->setEnabled(false);
    mOut->setEnabled(false);
    mLayoutItem.attach(this, "L_Item_00");
    mLayoutItem_01.attach(this, "L_Item_01");
    mLayoutItem_02.attach(this, "L_Item_02");
    mLayoutMarkCursor.attach(this, "L_MarkCursor_00");
    m4a8 = 255;
    m_f77610();
    mIn->stopAtStart();
}

struct PartF77CA0 : Part {
    void initialize() override;
    Pane mWindowScrollHandle;                       // 0x90
    Pane mBoxScrollLimit;                           // 0xa8
};
// family 0x0f77ca0 _ZN2ui10PartF77CA010initializeEv
USED void PartF77CA0::initialize() {
    mWindowScrollHandle = pane(this, "W_ScrollHandle_00");
    mBoxScrollLimit = pane(this, "B_ScrollLimit_00");
}

struct PartF77F90 : Part {
    void initialize() override;
    Animation mShow;                                // 0x90
    Animation mHide;                                // 0xa8
    Animation mIn;                                  // 0xc0
    Animation mOut;                                 // 0xd8
    Part mLayoutItem;                               // 0xf0
};
// family 0x0f77f90 _ZN2ui10PartF77F9010initializeEv
USED void PartF77F90::initialize() {
    mLayoutItem.attach(this, "L_Item_00");
    mShow = animation("Show");
    mHide = animation("Hide");
    mIn = animation("In");
    mOut = animation("Out");
    mShow->setEnabled(false);
    mHide->setEnabled(false);
    mIn->setEnabled(false);
    mOut->setEnabled(false);
    mShow->setEnabled(true);
    mShow->playAuto(1.0f);
}

struct PartF78960 : Part {
    void initialize() override;
    Animation mOn;                                  // 0x90
    Animation mOff;                                 // 0xa8
};
// family 0x0f78960 _ZN2ui10PartF7896010initializeEv
USED void PartF78960::initialize() {
    mOn = animation("On");
    mOff = animation("Off");
}

struct PartF79570 : Part {
    void initialize() override;
    Text mTextOperation;                            // 0x90
};
// family 0x0f79570 _ZN2ui10PartF7957010initializeEv
USED void PartF79570::initialize() {
    mTextOperation = text(this, "T_Operation_00");
}

struct PartF79830 : Part {
    void initialize() override;
    Animation mOn;                                  // 0x90
    Animation mLoop;                                // 0xa8
    Animation mOff;                                 // 0xc0
    Animation mNormal;                              // 0xd8
    Animation mDisable;                             // 0xf0
};
// family 0x0f79830 _ZN2ui10PartF7983010initializeEv
USED void PartF79830::initialize() {
    mOn = animation("On");
    mLoop = animation("Loop");
    mOff = animation("Off");
    mNormal = animation("Normal");
    mDisable = animation("Disable");
    mOn->setEnabled(false);
    mLoop->setEnabled(false);
    mOff->setEnabled(true);
    mOff->stopAtEnd();
}
}
