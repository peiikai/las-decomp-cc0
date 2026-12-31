#pragma once
#include <functional>
#include <memory>
#include "engine/RenderPass.h"
#include "game/SceneObject.h"
#include "game/Tasks.h"
#include "game/World.h"
#include "util/Singleton.h"

// Placeholder names: the current level and how bright it is drawn.

struct ToneMap {
    float _00;
    float _04;
    float mExposure;  // 0x08
    float _0c;
    float _10;
    float _14;
    float _18;
    float _1c;
};

struct DepthOfField {
    int _00;
    float _04[8];
    float _24[2];
    float _2c[2];
    float _34[4];
    float _44[4];  // the last one is at least a small number
    float _54;
};

// Sets the values of the post processing passes.
class LevelLighting {
public:
    engine::PostProcessFade* fade();                          // 0x1056040
    engine::PostProcessSsao* ssao();                          // 0x10566f0
    engine::PostProcessDepthOfField* depthOfField();          // 0x1056840
    void setDepthOfField(const DepthOfField& values);         // 0x1056990
    void getDepthOfField(DepthOfField* values) const;         // 0x1056aa0
    engine::PostProcessDepthOfField* depthOfField() const;    // 0x1056b80
    engine::PostProcessColorFilter* colorFilter() const;      // 0x1056cd0, null when nothing is drawn
    void getToneMap(ToneMap* toneMap) const;                  // 0x1056e20
    void setBloomEnabled(bool enabled);                       // 0x1056fb0
    engine::PostProcessBloom* bloom();                        // 0x1057120
    void setToneMap(const ToneMap& toneMap) {
        if (engine::PostProcessColorFilter* filter = colorFilter()) {
            filter->_4c0 = toneMap._00;
            filter->_4d8 = toneMap._04;
            filter->mExposure = toneMap.mExposure;
            filter->_3d0 = toneMap._0c;
            filter->_3a0 = toneMap._10;
            filter->_3d8 = toneMap._14;
            filter->_3a4 = toneMap._18;
            filter->_3a8 = toneMap._1c;
        }
    }

    char _00[0x40];
    unsigned mFlags;  // 0x40
    char _44[0x14];
    std::weak_ptr<engine::Renderer> mRenderer;  // 0x58
    engine::PostProcessFade* mFade;  // 0x68
    bool mIsLocked;  // 0x70, a guess: the depth of field is not changed then
};

using CurrentLevel = PostEffects;

class LevelManager : public Singleton<LevelManager> {
public:
    LevelManager();   // 0x00bdaa0
    ~LevelManager();  // 0x00bd430

    // The camera that counts: the last one that is set.
    std::shared_ptr<SceneCamera> camera() const {
        for (int i = 3; i >= 0; i--)
            if (mCameras[i]) return mCameras[i];
        return nullptr;
    }

    // The camera that `index` had before in this place comes back; what is given back is a task, a guess.
    std::shared_ptr<class CameraBlendTask> setCamera(int index, const std::shared_ptr<SceneCamera>& camera, float chaseRatio, int place);  // 0x00bfda0
    std::shared_ptr<class CameraBlendTask> removeCamera(int index, float chaseRatio, int place);  // 0x00c62c0

    // There are two, the second one is for the editor of the Chamber Dungeons (a guess).
    struct Entry {
        std::shared_ptr<CurrentLevel> mLevel;      // 0x00
        std::shared_ptr<SceneCamera> mCameras[4];  // 0x10
    };
    std::shared_ptr<CurrentLevel> mLevel;  // 0x00
    std::shared_ptr<SceneCamera> mCameras[4];  // 0x10
    Entry mSecond;                         // 0x50
    unsigned _a0;
    Entry& entry(int index) { return reinterpret_cast<Entry*>(this)[index]; }
    std::shared_ptr<CurrentLevel> level(int index) { return entry(index).mLevel; }
    std::shared_ptr<SceneCamera> camera(int index, int place) { return entry(index).mCameras[place]; }
    static std::unique_ptr<LevelManager> sInstance;  // 0x1cacb30
};

// Moves a value to another one over some time.
class ValueTask final : public virtual event::UpdateTask, public virtual event::ActionTask {
public:
    ValueTask(float from, float to, float duration, const std::function<void(float)>& set)
        : mFrom(from), mTo(to), mDuration(duration), mTime(0), mSet(set), mIsSkipped(false) {}
    engine::SignalBase<void()>::State& ended() override { return mDone.mState; }
    bool isDone() override { return !mDone.isUsed(); }
    void update() override {
        if (isDone()) return;
        mTime += gSecondsPerFrame;
        if (mTime > mDuration) mTime = mDuration;
        float ratio = std::abs(0.0f - mDuration) < 1e-4f ? 1.0f : mTime / mDuration;
        mSet(mFrom + ratio * (mTo - mFrom));
        if (mTime >= mDuration) {
            engine::Signal<void()>& done = mDone;
            done.emit();
        }
    }
    void skip() override {
        if (isDone() || isSkipped()) return;
        mIsSkipped = true;
        mTime = mDuration;
    }
    bool isSkipped() override { return mIsSkipped; }

private:
    EndSignal mDone;                  // 0x08
    float mFrom;                      // 0x60
    float mTo;                        // 0x64
    float mDuration;                  // 0x68
    float mTime;                      // 0x6c
    std::function<void(float)> mSet;  // 0x70
    bool mIsSkipped;                  // 0xa0
};
