// build: lto
// What changes when the console is put into its dock, and the list of things to be done later. Names are ours.
#include "engine/GraphicsResources.h"
#include "engine/Heap.h"
#include "engine/PrimitiveRenderer.h"
#include "engine/RenderTargets.h"
#include <algorithm>

#define USED __attribute__((used))      // called from other files

namespace nn { namespace vi {
class Layer;
void SetLayerCrop(Layer* layer, int x, int y, int width, int height) noexcept;
}}

namespace engine {

// 0x10212c0 _ZN6engine17GraphicsResources14removeCallbackEi
USED void GraphicsResources::removeCallback(int id) {
    std::lock_guard<std::recursive_mutex> lock(mCallbackMutex);
    auto it = std::find_if(mCallbacks.begin(), mCallbacks.end(), [id](Callback callback) { return callback.mId == id; });
    if (it != mCallbacks.end()) mCallbacks.erase(it);
}

// The size of the picture depends on the mode.
// 0x1023720 _ZN6engine17GraphicsResources7setModeEiNSt3__18weak_ptrINS_10WindowListEEE
USED void GraphicsResources::setMode(int mode, std::weak_ptr<WindowList> windows) {
    mMode = mode;
    int width = 0, height = 0, scale = mScale[cMode_Handheld];
    if (mode == cMode_Docked) {
        width = 1920;
        height = 1080;
        scale = mScale[cMode_Docked];
    } else if (mode == cMode_Handheld) {
        width = 1280;
        height = 720;
    }
    Graphics::instance().mResources->setDisplaySize(width, height);
    setScale(scale, windows);
}

template <class T, class U> inline T* castTo(U* object) noexcept {
    const TypeInfo* type = T::type();
    return object && object->isKindOf(type) ? static_cast<T*>(object) : nullptr;
}

// 0x10238c0 _ZN6engine17GraphicsResources14setDisplaySizeEii
USED void GraphicsResources::setDisplaySize(int width, int height) {
    mScreenWidth = width;
    mScreenHeight = height;
    nn::vi::SetLayerCrop(static_cast<nn::vi::Layer*>(Graphics::instance().mResources->mLayer), 0, 0, mScreenWidth, mScreenHeight);
    castTo<ScreenColor>(Graphics::instance().mResources->mDefaultColor)->resize(mScreenWidth, mScreenHeight);
    castTo<ScreenTarget>(Graphics::instance().mResources->mDefaultDepth)->resize(mScreenWidth, mScreenHeight);
    int width2 = mScreenWidth;
    Graphics::instance().mPrimitives->setWidth(width2);
    Graphics::instance().mPrimitives->setHeight(mScreenHeight);
}

// 0x1023ce0 _ZN6engine17GraphicsResources8setScaleEiNSt3__18weak_ptrINS_10WindowListEEE
USED void GraphicsResources::setScale(int scale, std::weak_ptr<WindowList> windows) {
    std::shared_ptr<WindowList> list = windows.lock();
    if (!list) return;
    int height = 1080 - scale * 36;
    int width = height * (16.0f / 9.0f);
    if (mMode == cMode_Docked) {
        mScale[1] = scale;
        mRenderSize[1].mWidth = width;
        mRenderSize[1].mHeight = height;
    } else if (mMode == cMode_Handheld) {
        mScale[0] = scale;
        mRenderSize[0].mWidth = width;
        mRenderSize[0].mHeight = height;
    }
    for (int i = 0; i < list->getCount(); i++) {
        if (std::shared_ptr<Window> window = list->get(i).lock()) window->resize(width, height);
    }
}

// Changes the mode at the next occasion.
struct ChangeMode {
    void operator()() const;
    GraphicsResources* mResources;
    int mId;
    int mMode;
    std::weak_ptr<WindowList> mWindows;
};

// 0x10235f0 _ZNK6engine10ChangeModeclEv
USED void ChangeMode::operator()() const {
    mResources->setMode(mMode, mWindows);
    Graphics::instance().mResources->removeCallback(mId);
}

// 0x10234a0 _ZNSt3__110__function6__funcIN6engine10ChangeModeENS_9allocatorIS3_EEFvvEED2Ev
// 0x10234c0 _ZNSt3__110__function6__funcIN6engine10ChangeModeENS_9allocatorIS3_EEFvvEED0Ev
// 0x1023500 _ZNKSt3__110__function6__funcIN6engine10ChangeModeENS_9allocatorIS3_EEFvvEE7__cloneEv
// 0x1023560 _ZNKSt3__110__function6__funcIN6engine10ChangeModeENS_9allocatorIS3_EEFvvEE7__cloneEPNS0_6__baseIS6_EE
// 0x10235a0 _ZNSt3__110__function6__funcIN6engine10ChangeModeENS_9allocatorIS3_EEFvvEE7destroyEv
// 0x10235b0 _ZNSt3__110__function6__funcIN6engine10ChangeModeENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
// 0x10235e0 _ZNSt3__110__function6__funcIN6engine10ChangeModeENS_9allocatorIS3_EEFvvEEclEv
USED void changeModeLater(std::function<void()>* out, const ChangeMode& change) { *out = change; }

}  // namespace engine
