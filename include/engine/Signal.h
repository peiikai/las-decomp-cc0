#pragma once
// Functions that others hang onto an object, to be called when something happens. The game has the whole class once per
// type of argument, about 32 times. All names are ours.
#include <atomic>
#include <functional>
#include <map>
#include <mutex>
#include <vector>

namespace engine {

template <class Function> class SignalBase;
template <class... Args> class SignalBase<void(Args...)> {
public:
    using Slot = std::function<void(Args...)>;

    // Tells from outside whether anybody listens.
    struct State {
        explicit State(SignalBase* signal) : mSignal(signal) {}
        ~State() { mSignal = nullptr; }
        virtual bool isUsed() const { return mSignal->isUsed(); }
        SignalBase* mSignal;
    };

    SignalBase() : mState(this) {}
    virtual ~SignalBase() {}
    virtual void clear() = 0;
    virtual bool isUsed() const noexcept = 0;
    virtual unsigned connect(const Slot& slot) = 0;
    virtual bool disconnect(unsigned id) = 0;
    virtual void emit(Args... args) = 0;
    void operator()(Args... args) { emit(args...); }

    State mState;               // +0x08
};

template <class Function> class Signal;
template <class... Args> class Signal<void(Args...)> : public SignalBase<void(Args...)> {    // size 0x58
public:
    using Slot = std::function<void(Args...)>;
    enum Mode { cMode_Always, cMode_Once };

    Signal() : mNextId(1), mMode(cMode_Always) {}
    explicit Signal(Mode mode) : mNextId(1), mMode(mode) {}
    virtual ~Signal() {}

    void clear() {
        std::lock_guard<std::recursive_mutex> lock(mMutex);
        mNextId = 0;
        mSlots.clear();
    }
    bool isUsed() const noexcept { return mNextId != 0; }

    // Returns a number for disconnect.
    unsigned connect(const Slot& slot) {
        std::lock_guard<std::recursive_mutex> lock(mMutex);
        if (!isUsed()) return 0;
        unsigned id = mNextId++;
        mSlots.emplace(id, slot);
        return id;
    }
    bool disconnect(unsigned id) {
        std::lock_guard<std::recursive_mutex> lock(mMutex);
        bool found = mSlots.find(id) != mSlots.end();
        if (found) mSlots.erase(id);
        return found;
    }

    // The slots are copied first, since they may disconnect themselves.
    void emit(Args... args) {
        std::lock_guard<std::recursive_mutex> lock(mMutex);
        if (isUsed()) {
            if (mMode == cMode_Once) mNextId = 0;
            size_t count = mSlots.size();
            if (count == 1) {
                Slot slot = mSlots.begin()->second;
                slot(std::forward<Args>(args)...);
            } else if (count > 0) {
                std::vector<Slot> slots;
                slots.reserve(count);
                for (auto& entry : mSlots) slots.push_back(entry.second);
                for (auto& slot : slots) slot(args...);
            }
            if (mMode == cMode_Once) mSlots.clear();
        }
    }

    std::map<unsigned, Slot> mSlots;    // +0x18
    std::atomic<unsigned> mNextId;      // +0x30; 0: closed
    int mMode;                          // +0x34
    std::recursive_mutex mMutex;        // +0x38
};

}  // namespace engine
