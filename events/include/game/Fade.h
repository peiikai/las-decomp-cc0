#pragma once
#include <stdint.h>
#include <memory>
#include "event/EventArgs.h"
#include "game/Hud.h"

// Placeholder names: covers the screen with a color.
struct FadeColor {
    FadeColor() {}
    FadeColor(float red, float green, float blue) : mRed(red), mGreen(green), mBlue(blue) {}
    float mRed;
    float mGreen;
    float mBlue;
};
struct FadeParam {
    FadeParam(int mode, const FadeColor& color, float seconds) : mMode(mode), mColor(color), mSeconds(seconds) {}
    int mId;
    int mMode;       // 0x04
    FadeColor mColor;  // 0x08
    float mSeconds;  // 0x14
};

struct TableFile;
// A parameter set and the loaded file it belongs to (none when it is a local variable).
struct FadeParamRef {
    FadeParamRef() : mParam(nullptr) {}
    FadeParamRef(std::shared_ptr<TableFile> owner, const FadeParam* param) : mOwner(owner), mParam(param) {}
    std::shared_ptr<const TableFile> mOwner;
    const FadeParam* mParam;  // 0x10
};

struct TableResource {
    FadeParamRef get(unsigned id) const {
        const void* entry = find(id, sizeof(FadeParam));
        if (entry == nullptr) return {};
        return FadeParamRef(mOwner, static_cast<const FadeParam*>(entry));
    }
    const void* find(unsigned id, size_t entrySize) const;  // 0x0fa6200
    char _00[0x60];
    std::shared_ptr<TableFile> mOwner;  // 0x60
};

class FadePresets {
public:
    static FadePresets& instance() {
        if (sInstance == nullptr) sInstance = new FadePresets;
        return *sInstance;
    }
    FadeParamRef find(uint8_t id) const {
        if (mTable == nullptr) return {};
        FadeParamRef param = mTable->get(id);
        return param;
    }

    std::shared_ptr<TableResource> mTable;
    static FadePresets* sInstance;  // 0x1cb24e8
};

// The screen that covers the others with a color.
class FadeScreen : public Screen {
public:
    static const int KIND = 0x22;
    enum State { cState_Start, cState_Again = 2 };
    void start(FadeParamRef param, int state) {
        mMode = param.mParam->mMode;
        mColor = param.mParam->mColor;
        mSeconds = param.mParam->mSeconds;
        mState = state;
        restart();
    }
    bool fadeInAgain() {
        if (mMode != 1) return false;
        mMode = 0;
        mState = cState_Again;
        restart();
        return true;
    }
    bool isCovering() const { return mPart->mAlpha > 229; }
    void setAlpha(int alpha) {
        if (mPart != nullptr) mPart->mAlpha = alpha;
    }
    void setColor(float red, float green, float blue);  // 0x0e8b5d0
    void restart();                                     // 0x0e8b420
    bool isDone() const { return mIsDone; }

private:
    struct Part {
        char _00[0x59];
        uint8_t mAlpha;  // 0x59
    };
    char _08[0x80];
    Part* mPart;      // 0x88
    int mMode;        // 0x90
    float mSeconds;   // 0x94
    int _98;
    int mState;       // 0x9c, meaning of the values unknown
    bool mIsDone;     // 0xa0
    char _a1[0x23];
    FadeColor mColor; // 0xc4
};

class FadeTask final : public virtual event::UpdateTask, public virtual event::ActionTask {
public:
    explicit FadeTask(std::shared_ptr<FadeScreen> screen) : mScreen(screen), mIsSkipped(false) {}
    engine::SignalBase<void()>::State& ended() override { return mDone.mState; }
    bool isDone() override { return !mDone.isUsed(); }
    void update() override {
        if (isDone() || (!mScreen->isDone() && !mIsSkipped)) return;
        engine::Signal<void()>& done = mDone;
        done.emit();
    }
    void skip() override {
        if (isDone() || isSkipped()) return;
        mIsSkipped = true;
    }
    bool isSkipped() override { return mIsSkipped; }

private:
    EndSignal mDone;                      // 0x08
    std::shared_ptr<FadeScreen> mScreen;  // 0x60
    bool mIsSkipped;                      // 0x70
};

event::ActionResult startFade(FadeParamRef param);  // 0x0809940
inline event::ActionResult startFade(FadeParam param) { return startFade(FadeParamRef(nullptr, &param)); }
void startFade(FadeParamRef param, int state);      // 0x0f8c020
bool fadeInAgain();                                        // 0x0f8c2f0, ends what covers the screen
bool isFading();                                           // 0x0f8c520
bool isScreenCovered();                                    // 0x0f8c6a0
