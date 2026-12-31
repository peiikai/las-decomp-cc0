#pragma once
#include <functional>

// Runs one of COUNT states of an object. Used by enemies, bosses and characters all over the game.
// The name and all member names are ours.
template <class Owner, int COUNT>
class StateMachine {
public:
    enum { NONE = 0xff };

    // A state that is an object of its own.
    struct Handler {
        virtual ~Handler();
        virtual void enter(Owner* owner);
        virtual void update(Owner* owner);
        virtual void leave(Owner* owner);
    };

    // Otherwise a state is up to three member functions of the owner.
    struct Members {
        void (Owner::*enter)(unsigned char previous);
        void (Owner::*update)();
        void (Owner::*leave)(unsigned char next);
    };

    void change(unsigned char next);
    void leave(unsigned char next) noexcept;
    void enter(unsigned char previous) noexcept;
    void run() noexcept;
    void update() {
        if (mCurrent == NONE) change(0);
        run();
        ++mFrame;
    }

    // Gives a state its name and the functions of the owner.
    void set(unsigned char state, const char* name, void (Owner::*enter)(unsigned char), void (Owner::*update)(),
             void (Owner::*leave)(unsigned char)) {
        mStates[state].members.enter = enter;
        mStates[state].members.update = update;
        mStates[state].members.leave = leave;
        mIsHandler[state >> 3] &= ~(1 << (state & 7));
        mNames[state] = name;
    }

    void setOwner(Owner* owner) {
        mOwner = owner;
        for (unsigned char& bits : mIsHandler) bits = 0;
    }

    int current() const { return mCurrent; }

    union State {
        Members members;
        Handler* handler;
    };

    bool isHandler(unsigned char state) const {
        unsigned char bit = 1ul << (state & 7);
        return static_cast<unsigned char>(mIsHandler[state >> 3] & bit) != 0;
    }

    void* _0;
    int mFrame;               // 0x08, frames spent in this state
    bool mDone;               // 0x0c, set by the states themselves
    unsigned char mCurrent;   // 0x0d
    unsigned char mPrevious;  // 0x0e
    std::function<void(unsigned char, const char*)> mOnChange;  // 0x10
    Owner* mOwner;            // 0x40
    State mStates[COUNT];     // 0x48
    void* _108;
    unsigned char mIsHandler[(COUNT + 7) / 8];  // one bit per state
    const char* mNames[COUNT];
};

template <class Owner, int COUNT>
void StateMachine<Owner, COUNT>::change(unsigned char next) {
    leave(next);
    unsigned char previous = mCurrent;
    mCurrent = next;
    mPrevious = previous;
    mFrame = 0;
    mDone = false;
    enter(previous);
}

template <class Owner, int COUNT>
void StateMachine<Owner, COUNT>::leave(unsigned char next) noexcept {
    if (mCurrent == NONE) return;
    State& state = mStates[mCurrent];
    if (isHandler(mCurrent)) {
        if (state.handler) state.handler->leave(mOwner);
    } else if (state.members.leave) {
        (mOwner->*state.members.leave)(next);
    }
}

template <class Owner, int COUNT>
void StateMachine<Owner, COUNT>::enter(unsigned char previous) noexcept {
    State& state = mStates[mCurrent];
    if (isHandler(mCurrent)) {
        if (state.handler) state.handler->enter(mOwner);
    } else if (state.members.enter) {
        (mOwner->*state.members.enter)(previous);
    }
    if (mOnChange) mOnChange(mCurrent, mNames[mCurrent]);
}

template <class Owner, int COUNT>
void StateMachine<Owner, COUNT>::run() noexcept {
    State& state = mStates[mCurrent];
    if (isHandler(mCurrent)) {
        if (state.handler) state.handler->update(mOwner);
    } else {
        (mOwner->*state.members.update)();
    }
}
