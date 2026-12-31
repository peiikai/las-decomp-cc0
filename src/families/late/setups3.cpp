// Objects of the field with a table of steps: what they do when they are made (include/actor/SetUp.h). Names are guesses, those of the steps are the game's.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/SetUp.h"
#define USED __attribute__((used))

KEPT_POINTER(field::Self<20>)
KEPT_POINTER(field::Part<20>)
KEPT_POINTER(field::Self<21>)
KEPT_POINTER(field::Part<21>)
KEPT_POINTER(field::Self<26>)
KEPT_POINTER(field::Part<26>)
KEPT_POINTER(field::Self<27>)
KEPT_POINTER(field::Part<27>)
KEPT_POINTER(field::Self<28>)
KEPT_POINTER(field::Part<28>)
KEPT_POINTER(field::Self<17>)
KEPT_POINTER(field::Part<17>)
KEPT_POINTER(field::Self<31>)
KEPT_POINTER(field::Part<31>)
KEPT_POINTER(field::Self<30>)
KEPT_POINTER(field::Part<30>)

namespace field {
struct Done { char _0[0x78]; signed char mState; };
template <class T> T* newPart(Node* parent, const Name& name, const char* model);
template <class T> MAKER std::shared_ptr<T> addPart(Node* parent, const Name& name, const char* model) { return std::shared_ptr<T>(newPart<T>(parent, name, model)); }
template <class T> T* newPart(Node* parent, const Name& name, int);
template <class T> MAKER std::shared_ptr<T> addPart(Node* parent, const Name& name, int form) { return std::shared_ptr<T>(newPart<T>(parent, name, form)); }  // another function in the game
extern const float cPotDoor[], cDoor[], cWide[];                    // 0x16fdc84, 0x16fdb7c, 0x16fdc00

struct Switch20 : Self<20> {
    char _2a8[0x8];
    ui::Steps<Switch20, 3> mSteps;                            // 0x2b0
    char _3b0[0x68];
    std::shared_ptr<Part<20>> mPart;                        // 0x418
    void setUp();
    void enterWait(int); void updateWait(); void enterOn(int); void updateOn(); void enterEnd(int); void updateEnd();
};
// family 0x0b90bd0 _ZN5field8Switch205setUpEv
USED void Switch20::setUp() {
    mSteps.setOwner(this);
    mSteps.set(0, "Wait", &Switch20::enterWait, &Switch20::updateWait, nullptr);
    mSteps.set(1, "On", &Switch20::enterOn, &Switch20::updateOn, nullptr);
    mSteps.set(2, "End", &Switch20::enterEnd, &Switch20::updateEnd, nullptr);
    std::shared_ptr<Self<20>> self = selfOf<Self<20>>(weak_from());
    std::shared_ptr<Init<20>> init = addDeferredInit<20>(this, Name("DeferredInit", 12));
    mPart = addPart<Part<20>>(this, Name("Obj", 3));
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<20>>::end(mPart->mLoading, Begin<20>{self, init});
}

struct Door22 : Self<22> {
    char _2a8[0x8];
    ui::Steps<Door22, 3> mSteps;                              // 0x2b0
    char _3b0[0x30];
    std::shared_ptr<PartBase<22>> mPart;                        // 0x3e0
    void setUp();
    void updateWait(); void updateOpen(); void updateEnd();
};
// family 0x0b08270 _ZN5field6Door225setUpEv
USED void Door22::setUp() {
    mSteps.setOwner(this);
    mSteps.set(0, "Wait", nullptr, &Door22::updateWait, nullptr);
    mSteps.set(1, "Open", nullptr, &Door22::updateOpen, nullptr);
    mSteps.set(2, "End", nullptr, &Door22::updateEnd, nullptr);
    std::shared_ptr<Self<22>> self = selfOf<Self<22>>(weak_from());
    std::shared_ptr<Init<22>> init = addDeferredInit<22>(this, Name("DeferredInit", 12));
    switch (mKind) {
    case 0xe2: mPart = addPart<Part<22>>(this, Name("Obj", 3)); break;
    case 0xe4: mPart = addPart<Part<22>>(this, Name("Obj", 3), 1); break;
    }
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<22>>::end(mPart->mLoading, Begin<22>{self, init});
}

struct Thing23 : Self<23> {
    char _2a8[0x8];
    ui::Steps<Thing23, 3> mSteps;                             // 0x2b0
    std::shared_ptr<Part<23>> mPart;                        // 0x3b0
    void setUp();
    void enterWait(int); void updateWait(); void updateOpen(); void enterEnd(int); void updateEnd();
};
// family 0x0a68ce0 _ZN5field7Thing235setUpEv
USED void Thing23::setUp() {
    mSteps.setOwner(this);
    mSteps.set(0, "Wait", &Thing23::enterWait, &Thing23::updateWait, nullptr);
    mSteps.set(1, "Open", nullptr, &Thing23::updateOpen, nullptr);
    mSteps.set(2, "End", &Thing23::enterEnd, &Thing23::updateEnd, nullptr);
    std::shared_ptr<Self<23>> self = selfOf<Self<23>>(weak_from());
    std::shared_ptr<Init<23>> init = addDeferredInit<23>(this, Name("DeferredInit", 12));
    mPart = addPart<Part<23>>(this, Name("Obj", 3));
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<23>>::end(mPart->mLoading, Begin<23>{self, init});
}

struct KeyDoor : Self<26> {
    char _2a8[0x8];
    ui::Steps<KeyDoor, 4> mSteps;                             // 0x2b0
    char _3f0[0x20];
    std::shared_ptr<Part<26>> mPart;                        // 0x410
    void setUp();
    void enterWait(int); void updateWait(); void enterRemoveKey(int); void updateRemoveKey(); void enterOpen(int); void updateOpen(); void enterEnd(int); void updateEnd();
};
// family 0x0aa2c10 _ZN5field7KeyDoor5setUpEv
USED void KeyDoor::setUp() {
    mSteps.setOwner(this);
    mSteps.set(0, "Wait", &KeyDoor::enterWait, &KeyDoor::updateWait, nullptr);
    mSteps.set(1, "RemoveKey", &KeyDoor::enterRemoveKey, &KeyDoor::updateRemoveKey, nullptr);
    mSteps.set(2, "Open", &KeyDoor::enterOpen, &KeyDoor::updateOpen, nullptr);
    mSteps.set(3, "End", &KeyDoor::enterEnd, &KeyDoor::updateEnd, nullptr);
    std::shared_ptr<Self<26>> self = selfOf<Self<26>>(weak_from());
    std::shared_ptr<Init<26>> init = addDeferredInit<26>(this, Name("DeferredInit", 12));
    switch (mKind) {
    case 0xee: mPart = addPart<Part<26>>(this, Name("Obj", 3)); break;
    case 0x255: mPart = addPart<Part<26>>(this, Name("Obj", 3), 1); break;
    }
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<26>>::end(mPart->mLoading, Begin<26>{self, init});
}

struct Breaking : Self<27> {
    char _2a8[0x8];
    ui::Steps<Breaking, 4> mSteps;                            // 0x2b0
    char _3f0[0x30];
    std::shared_ptr<Part<27>> mPart;                        // 0x420
    void setUp();
    void enterWait(int); void updateWait(); void enterBreak(int); void updateBreak(); void enterInvalid(int); void updateInvalid(); void updateEnd();
};
// family 0x0c19110 _ZN5field8Breaking5setUpEv
USED void Breaking::setUp() {
    mSteps.setOwner(this);
    mSteps.set(0, "Wait", &Breaking::enterWait, &Breaking::updateWait, nullptr);
    mSteps.set(1, "Break", &Breaking::enterBreak, &Breaking::updateBreak, nullptr);
    mSteps.set(2, "Invalid", &Breaking::enterInvalid, &Breaking::updateInvalid, nullptr);
    mSteps.set(3, "End", nullptr, &Breaking::updateEnd, nullptr);
    std::shared_ptr<Self<27>> self = selfOf<Self<27>>(weak_from());
    std::shared_ptr<Init<27>> init = addDeferredInit<27>(this, Name("DeferredInit", 12));
    mPart = addPart<Part<27>>(this, Name("Obj", 3));
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<27>>::end(mPart->mLoading, Begin<27>{self, init});
}

struct Falling : Self<28> {
    char _2a8[0x8];
    ui::Steps<Falling, 2> mSteps;                             // 0x2b0
    char _380[0x10];
    std::shared_ptr<Part<28>> mPart;                        // 0x390
    void setUp();
    void enterWait(int); void updateWait(); void enterFall(int); void updateFall();
};
// family 0x0a983f0 _ZN5field7Falling5setUpEv
USED void Falling::setUp() {
    mSteps.setOwner(this);
    mSteps.set(0, "Wait", &Falling::enterWait, &Falling::updateWait, nullptr);
    mSteps.set(1, "Fall", &Falling::enterFall, &Falling::updateFall, nullptr);
    std::shared_ptr<Self<28>> self = selfOf<Self<28>>(weak_from());
    std::shared_ptr<Init<28>> init = addDeferredInit<28>(this, Name("DeferredInit", 12));
    mPart = addPart<Part<28>>(this, Name("Obj", 3));
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<28>>::end(mPart->mLoading, Begin<28>{self, init});
}

struct Thing17 : Self<17> {
    std::shared_ptr<Part<17>> mPart;                        // 0x2a8
    void setUp();
};
// family 0x0a9c230 _ZN5field7Thing175setUpEv
USED void Thing17::setUp() {
    std::shared_ptr<Self<17>> self = selfOf<Self<17>>(weak_from());
    std::shared_ptr<Init<17>> init = addDeferredInit<17>(this, Name("DeferredInit", 12));
    switch (mKind) {
    case 0x1bb: mPart = addPart<Part<17>>(this, Name("Obj", 3)); break;
    case 0x1bc: mPart = addPart<Part<17>>(this, Name("Obj", 3), 1); break;
    }
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<17>>::end(mPart->mLoading, Begin<17>{self, init});
}

struct Once31 : Self<31> {
    char _2a8[0x8];
    ui::Steps<Once31, 2> mSteps;                              // 0x2b0
    std::shared_ptr<Part<31>> mPart;                        // 0x380
    void setUp();
    void updateWait(); void enterHide(int); void updateHide();
};
// family 0x0bfb500 _ZN5field6Once315setUpEv
USED void Once31::setUp() {
    if (!mDone || mDone->mState == 4 || isDone(mDone, nullptr)) {
        destroy(this);
        return;
    }
    std::shared_ptr<Self<31>> self = selfOf<Self<31>>(weak_from());
    std::shared_ptr<Init<31>> init = addDeferredInit<31>(this, Name("DeferredInit", 12));
    mPart = addPart<Part<31>>(this, Name("Obj", 3));
    if (!mPart) {
        destroy(this);
        return;
    }
    std::shared_ptr<After<Loaded<31>>::Ending> loading = mPart->mLoading;
    After<Loaded<31>>::endOf(loading, Begin<31>{self, init});
    mSteps.setOwner(this);
    mSteps.set(0, "Wait", nullptr, &Once31::updateWait, nullptr);
    mSteps.set(1, "Hide", &Once31::enterHide, &Once31::updateHide, nullptr);
}
struct Thing30 : Self<30> {
    std::shared_ptr<Part<30>> mPart;                        // 0x2a8
    char _2b8[0x10];
    unsigned char mFirst;                                           // 0x2c8
    int mSecond, mThird;                                            // 0x2cc
    void setUp();
};
// family 0x0c55950 _ZN5field7Thing305setUpEv
USED void Thing30::setUp() {
    std::shared_ptr<Self<30>> self = selfOf<Self<30>>(weak_from());
    if (mOptions[0].isNumber()) mFirst = mOptions[0].mValue;
    if (mOptions[1].isNumber()) mSecond = mOptions[1].mValue;
    if (mOptions[2].isNumber()) mThird = mOptions[2].mValue;
    std::shared_ptr<Init<30>> init = addDeferredInit<30>(this, Name("DeferredInit", 12));
    mPart = addPart<Part<30>>(this, Name("NpcComponent", 12));
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<30>>::end(mPart->mLoading, Begin<30>{self, init});
}

struct Shutter : Self<21> {
    char _2a8[0x8];
    ui::Steps<Shutter, 5> mSteps;                             // 0x2b0
    char _420[0x60];
    std::shared_ptr<Part<21>> mPart;                        // 0x480
    char _490[0x11];
    unsigned char mFirst, mSecond;                                  // 0x4a1
    bool mIsLow, mThird, mFourth;                                   // 0x4a3
    const float* mShape;                                            // 0x4a8
    void setUp();
    void updateOpenWait(); void updateCloseWait(); void updateOpen(); void updateClose(); void updateEnd();
};
// family 0x0abed70 _ZN5field7Shutter5setUpEv
USED void Shutter::setUp() {
    if (mOptions[0].isNumber() && mOptions[0].mValue <= 1) mFirst = mOptions[0].mValue;
    if (mOptions[1].isNumber() && mOptions[1].mValue <= 2) mSecond = mOptions[1].mValue;
    mIsLow = mSecond < 2;
    if (mOptions[2].isNumber() && mOptions[2].mValue <= 1) mThird = (unsigned char)mOptions[2].mValue == 1;
    if (mOptions[3].isNumber() && mOptions[3].mValue <= 1) mFourth = (unsigned char)mOptions[3].mValue == 1;
    mSteps.setOwner(this);
    mSteps.set(0, "OpenWait", nullptr, &Shutter::updateOpenWait, nullptr);
    mSteps.set(1, "CloseWait", nullptr, &Shutter::updateCloseWait, nullptr);
    mSteps.set(2, "Open", nullptr, &Shutter::updateOpen, nullptr);
    mSteps.set(3, "Close", nullptr, &Shutter::updateClose, nullptr);
    mSteps.set(4, "End", nullptr, &Shutter::updateEnd, nullptr);
    std::shared_ptr<Self<21>> self = selfOf<Self<21>>(weak_from());
    std::shared_ptr<Init<21>> init = addDeferredInit<21>(this, Name("DeferredInit", 12));
    switch (mKind) {
    case 0x149: mPart = addPart<Part<21>>(this, Name("Obj", 3), "ObjClosedPotDoor"); mShape = cPotDoor; break;
    case 0x24f: mPart = addPart<Part<21>>(this, Name("Obj", 3), "PanelBlockedDoor"); mShape = cDoor; break;
    case 0xef: mPart = addPart<Part<21>>(this, Name("Obj", 3), 1); mShape = cDoor; break;
    case 0x228: mPart = addPart<Part<21>>(this, Name("Obj", 3)); mShape = cWide; break;
    }
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<21>>::end(mPart->mLoading, Begin<21>{self, init});
}
}
