// Functions picked to tell compiler versions apart. Names are placeholders until their classes are understood.
struct Obj {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
};

struct Behaviour;
struct Owner;
void setNextAction(Behaviour*, int);
void tickAction(Behaviour*);
void applyAction(Behaviour*, unsigned char previous);
void leaveAction(Behaviour*);
struct Behaviour {
    void* mOwner;
    int mFrames;
    bool mFlagC;
    unsigned char mCurrent;
    unsigned char mPrevious;
    void update();
    void change(unsigned char next);
};

// 0x07d4570 _ZN9Behaviour6updateEv
void Behaviour::update() {
    if (mCurrent == 0xff) setNextAction(this, 0);
    tickAction(this);
    mFrames++;
}

// 0x03e59a0 _ZN9Behaviour6changeEh
void Behaviour::change(unsigned char next) {
    leaveAction(this);
    unsigned char prev = mCurrent;
    mCurrent = next;
    mPrevious = prev;
    mFrames = 0;
    mFlagC = false;
    applyAction(this, prev);
}

void checkTarget(void*, void*);
void finishState(void*);
bool isBlocked(void*, void*);
bool isDead(void*);
bool canSee(void*, void*);
void chase(void*, void*);
struct StateBase { virtual void a(); void* mPad; };
struct StateA : StateBase { char mPart[0x40]; void* mTarget; void run(void* w); void step(void* w); void look(void* w); };

// 0x04fb2e0 _ZN6StateA3runEPv
void StateA::run(void* w) { checkTarget(mPart, w); finishState(w); }

// 0x02b5ed0 _ZN6StateA4lookEPv
void StateA::look(void* w) {
    if (canSee(mPart, w)) return;
    chase(mTarget, w);
    void finishAll(void*);
    finishAll(w);
}

struct Holder { char pad[0x18]; Obj* mObj; void fire(); };
// 0x0c542d0 _ZN6Holder4fireEv
void Holder::fire() { if (mObj) mObj->v18(); }

struct Effect { char pad[8]; void* mImpl; char pad2[0x48]; unsigned mHandle; char pad3[0xd4]; int mSerial; };
void stopEffect(void*, unsigned);
struct EffectUser { char pad[0x598]; Effect* mEffect; int mSerial; void stop(); };
// 0x0ab76d0 _ZN10EffectUser4stopEv
void EffectUser::stop() {
    if (mEffect && mSerial == mEffect->mSerial && mEffect->mImpl) stopEffect(mEffect->mImpl, mEffect->mHandle);
}
