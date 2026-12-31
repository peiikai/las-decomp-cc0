// Runs one of N steps of its owner by number. The same machine as in actor/StateTable.h (enemies have StepsPart<5>), here with the owners in the
// user interface. Every owner has a copy of its own. Names are ours.
#pragma once
#include <functional>

namespace ui {
template <class T> struct StepObject {              // a step can be an object instead of three functions; not seen in use here
    virtual ~StepObject();
    virtual void enter(T* owner);                   // 0x10
    virtual void update(T* owner);                  // 0x18
    virtual void leave(T* owner);                   // 0x20
};
template <int N> struct StepNames {
    virtual ~StepNames();
    unsigned char mIsObject[(N + 7) / 8];           // 0x08, a bit for each step
    const char* mNames[N];                          // 0x10
};
template <class T, int N> struct Steps {
    virtual ~Steps();
    union Step {
        StepObject<T>* object;
        struct { void (T::*enter)(int last); void (T::*update)(); void (T::*leave)(int next); };
        Step() {}
    };
    void setOwner(T* owner) {
        mOwner = owner;
        for (auto& bits : mNames.mIsObject) bits = 0;
    }
    void set(int i, const char* name, void (T::*enter)(int), void (T::*update)(), void (T::*leave)(int)) {
        mSteps[i].enter = enter;
        mSteps[i].update = update;
        mSteps[i].leave = leave;
        mNames.mIsObject[i / 8] &= ~(1 << i % 8);
        mNames.mNames[i] = name;
    }
    void change(unsigned char step);
    void begin(unsigned char step) noexcept;        // the same as change(); in some owners none of the steps can throw
    bool isObject(unsigned i) const {
        unsigned char bit = 1 << (i % 8);
        unsigned char found = mNames.mIsObject[i / 8] & bit;
        return found != 0;
    }
    void run() noexcept {
        size_t step = mStep;
        if (isObject(step)) {
            if (mSteps[step].object) mSteps[step].object->update(mOwner);
        } else {
            (mOwner->*mSteps[step].update)();
        }
    }
    // Once a frame; the first step begins by itself.
    void update() {
        if (mStep == 0xff) change(0);
        run();
        mFrame++;
    }

    int mFrame;                                     // 0x08
    bool _c;
    unsigned char mStep, mLast;                     // 0x0d, 0x0e, 0xff: none
    std::function<void(int, const char*)> mOnChange;    // 0x10
    T* mOwner;                                      // 0x40
    Step mSteps[N];                                 // 0x48
    StepNames<N> mNames;
};
}
