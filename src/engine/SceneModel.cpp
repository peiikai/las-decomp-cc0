// build: lto GpuObject.cpp ShapeRecord.cpp DepthShape.cpp OtherShape.cpp
// Models as the engine draws them.
#include <algorithm>
#include <array>
#include <cfloat>
#include "engine/RenderPass.h"
#include "engine/SceneModel.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x0fd61e0 _ZNK6engine12RenderEntity8isKindOfEPK8TypeInfo
// 0x0fd6260 _ZNK6engine12RenderEntity7getTypeEv
// 0x0fd62c0 _ZN6engine12RenderEntityD2Ev
// 0x0fd6330 _ZN6engine12RenderEntity7addViewEl
// 0x0fd63a0 _ZN6engine12RenderEntity10removeViewEl
// 0x0fd63b0 _ZNK6engine12RenderEntity7getViewEi
// 0x0fd63c0 _ZNK6engine12RenderEntity12getViewCountEv
// 0x0fd63d0 _ZN6engine12RenderEntity7addPassEh
// 0x0fd64e0 _ZN6engine12RenderEntity10removePassEh
// 0x0fd6580 _ZNK6engine12RenderEntity7getPassEi
// 0x0fd6590 _ZNK6engine12RenderEntity9getPassesEv
// 0x0fd65a0 _ZNK6engine12RenderEntity12getPassCountEv
// 0x0fd65c0 _ZN6engine12RenderEntity11clearPassesEv
// 0x0fd65d0 _ZNK6engine12RenderEntity7getNameEv
// 0x0cd9b50 _ZNSt3__16vectorIiNS_9allocatorIiEEE21__push_back_slow_pathIRKiEEvOT_
// 0x0fd65f0 _ZN6engine9NumberSetIiE6removeEl
// 0x10372e0 _ZNK6engine10SceneModel8isKindOfEPK8TypeInfo
// 0x10373c0 _ZNK6engine10SceneModel7getTypeEv
// 0x1037810 _ZN6engine10SceneModel6acceptEPNS_19RenderEntityVisitorE
// 0x1037ae0 _ZNK6engine10SceneModel8getCountEv
// 0x1037af0 _ZNK6engine10SceneModel11isInstancedEv

// 0x10365e0 _ZN6engine10SceneModelC2Ev
USED SceneModel::SceneModel() {
    mPosition = nn::util::Vector3f(FLT_MAX, FLT_MAX, FLT_MAX);
    mUnknown1a8.clear();
}

// 0x1037420 _ZN6engine10SceneModelD2Ev
USED SceneModel::~SceneModel() { finalize(); }

// 0x10369d0 _ZN6engine10SceneModel10initializeERKNS_8ModelRefE
USED void SceneModel::initialize(const ModelRef& model) {
    if (mInitialized) return;
    mResource = loadModel(model, 2);
    mBones = std::unique_ptr<BoneBuffer, void (*)(BoneBuffer*)>(new (HeapTag{}) BoneBuffer(), [](BoneBuffer* p) { EngineDelete()(p); });
    mBones->initialize(1, Graphics::instance().mResources->mFrameCount);
    createRenderers();
    mUnknown1a8.clear();
    setPassMode(1);
    int shapes = mResource->mData->mShapeCount;
    for (int i = 0; i < shapes; i++) mShapeVisible.push_back(true);
    mBoneCallback.mModel = this;
    mInitialized = true;
}

// 0x1038800 _ZN6engine10SceneModel15createRenderersEv
void SceneModel::createRenderers() {
    for (size_t i = 0, count = mResource->mData->mShapeCount; i < count; i++) {
        const ModelMaterial& material = mResource->mData->mMaterials[i];
        bool water = material.mWater;
        bool other = material.mUnknown2a;
        if (water) {
            SharedShapeRenderer* renderer = new (HeapTag{}) SharedShapeRenderer;
            renderer->mResource = mResource->mUnknown48;
            mRenderers.push_back(Owned<ShapeRenderer>(renderer));
        } else {
            ShapeRenderer* renderer = new (HeapTag{}) ShapeRenderer;
            renderer->mResource = mResource->mUnknown48;
            mRenderers.push_back(Owned<ShapeRenderer>(renderer));
        }
        DepthShapeRenderer* depth = new (HeapTag{}) DepthShapeRenderer;
        depth->mResource = mResource->mUnknown48;
        mDepthRenderers.push_back(Owned<DepthShapeRenderer>(depth));
        if (other) {
            OtherShapeRenderer* renderer = new (HeapTag{}) OtherShapeRenderer;
            renderer->mResource = mResource->mUnknown48;
            mOtherRenderers.push_back(Owned<OtherShapeRenderer>(renderer));
        } else {
            mOtherRenderers.push_back(nullptr);
        }
    }
}

// 0x103b8c0 _ZN6engine10SceneModel8finalizeEv
USED void SceneModel::finalize() {
    if (!mInitialized) return;
    mBoneCallback.mModel = nullptr;
    mBoneSignals.clear();
    mResource->mData->mSkeleton->mCallback = nullptr;
    mSignal(1);
    mSignal.Signal::clear();
    mShapeVisible.clear();
    mRenderers.clear();
    mDepthRenderers.clear();
    mOtherRenderers.clear();
    mInitialized = false;
}

// 0x103ba50 _ZNSt3__16__treeINS_12__value_typeIiNS_10unique_ptrIN6engine6SignalIFvRKNS3_9BoneEventEEEEPFvPS9_EEEEENS_19__map_value_compareIiSE_NS_4lessIiEELb1EEENS_9allocatorISE_EEE7destroyEPNS_11__tree_nodeISE_PvEE
// 0x1037190 _ZNK6engine12BoneCallback4callERNS_12BoneArgumentE
void BoneCallback::call(BoneArgument& argument) const noexcept {
    if (mSignals->empty()) return;
    int bone = argument.mBone;
    auto i = mSignals->find(bone);
    if (i == mSignals->end()) return;
    SceneModel* model = mModel;
    int number = *argument.mFrame;
    BoneEvent event{model, number};
    i->second->emit(event);
    ++i;
    if (i == mSignals->end()) {
        i = mSignals->begin();
        argument.mBone = i == mSignals->end() ? -1 : i->first;
    } else {
        argument.mBone = i->first;
    }
}

// 0x1036ec0 _ZN6engine10SceneModel11setPassModeEh
USED void SceneModel::setPassMode(uint8_t mode) {
    mPassMode = mode;
    clearPasses();
    if (mPassMode == 1) {
        addPass(0);
        addPass(1);
        addPass(3);
        addPass(4);
        addPass(mMainPass);
        addPass(10);
        addPass(11);
        addPass(12);
        addPass(13);
        addPass(14);
        addPass(15);
        addPass(16);
        addPass(17);
        addPass(41);
        addPass(42);
        addPass(44);
        addPass(18);
        addPass(19);
        addPass(20);
        addPass(21);
        addPass(22);
        addPass(23);
    } else if (mPassMode == 2) {
        addPass(0);
        addPass(1);
    }
}

// 0x1037bf0 _ZN6engine10SceneModel7newItemEv
DrawItem* SceneModel::newItem() { return new (allocate(sizeof(DrawItem))) DrawItem(); }

// 0x0fe4920 _ZN6engine8DrawItemD2Ev
// 0x1039a70 _ZN6engine8DrawItemD0Ev

// The passes that draw a shape, for each way of blending.
static bool isSet(const bool& flag) { return reinterpret_cast<const uint8_t&>(flag) != 0; }   // read as a byte

// Near things first, but what is seen through from the back to the front.
static uint64_t sortKey(int blend, const RenderView& view, float32x4_t center) {
    ViewMatrix m = view.mViewMatrix;
    float32x4_t p = vmulq_laneq_f32(m.v[0], center, 0);
    p = vfmaq_laneq_f32(p, m.v[1], center, 1);
    p = vfmaq_laneq_f32(p, m.v[2], center, 2);
    float depth = -(m.v[3][2] + p[2]) / view.mFar;
    float scaled = std::min(depth, 1.0f) * 65535.0f;
    if (depth < 0.0f) scaled = 0.0f;
    int distance = scaled;
    distance = blend < 2 ? distance : 0xffff - distance;
    return uint64_t(uint16_t(distance)) | uint64_t(blend & 3) << 54;
}

// 0x1037c60 _ZN6engine10SceneModel9drawShapeERNS_10RenderViewEibbPKNS_13InstanceRangeE
void SceneModel::drawShape(RenderView& view, int shape, bool noCulling, bool instanced, const InstanceRange* instances) {
    const ModelShape* shapes = mResource->mData->mShapes;
    const ModelShape* shapeObject = &shapes[shape];
    DrawItem* item = newItem();
    item->mFrame = mFrame;
    item->mIndex = shape;
    item->mShape = shapeObject;
    item->mData = mResource->mData;
    item->mModel = this;
    item->mRenderer = mRenderers[shape].get();
    item->mDepthRenderer = mDepthRenderers[shape].get();
    item->mOtherRenderer = mOtherRenderers[shape].get();
    item->mShadow = mResource->mData->mMaterials[shape].mShadow && mUnknown268;
    item->mUnknown51 = mResource->mData->mMaterials[shape].mUnknown2a;
    item->mUnknown52 = mResource->mData->mMaterials[shape].mUnknown2b;
    item->mWater = mResource->mData->mMaterials[shape].mWater;
    item->mUnknown54 = mUnknown26a;
    item->mUnknown55 = mUnknown26b;
    item->mUnknown56 = !mUnknown26a && !mUnknown26b;
    item->mUnknown57 = mUnknown26c;
    item->mUnknown58 = !mUnknown26c;
    item->mUnknown59 = view.getKind() != 100;
    item->mUnknown5c = mResource->mData->mMaterials[shape].mUnknown30;
    item->mUnknown6c = mResource->mData->mMaterials[shape].mUnknown34;
    item->mInstanced = instanced;
    if (instanced) {
        if (instances) {
            item->mInstances = instances->mFirst;
            item->mFirstInstance = instances->mCount;
        } else {
            item->mInstanced = false;
        }
    }
    item->mSortKey = sortKey(mResource->mData->mMaterials[shape].mBlend, view, shapes[shape].mBounds->mCenter);
    uint64_t allowed = getPasses();
    if (noCulling) allowed &= ~0x78ull;
    static const std::array<std::function<uint64_t(DrawItem*)>, 4> cPasses = {{
        [](DrawItem* item) {
            return 0x79 | uint64_t(item->mShadow) << 1 | uint64_t(item->mUnknown51) << 11 | uint64_t(item->mUnknown51) << 12 | uint64_t(item->mUnknown52) << 16 |
                   uint64_t(item->mUnknown52) << 17 | uint64_t(item->mWater) << 10 | uint64_t(item->mUnknown54) << 41 | uint64_t(item->mUnknown54) << 42 |
                   uint64_t(item->mUnknown55) << 18 | uint64_t(item->mUnknown55) << 44 | uint64_t(item->mUnknown56) << 18 | uint64_t(item->mUnknown56) << 19;
        },
        [](DrawItem* item) {
            return 0x79 | uint64_t(item->mShadow) << 1 | uint64_t(item->mUnknown51) << 11 | uint64_t(item->mUnknown51) << 12 | uint64_t(item->mUnknown54) << 41 |
                   uint64_t(item->mUnknown54) << 42 | uint64_t(item->mUnknown55) << 18 | uint64_t(item->mUnknown55) << 44 | uint64_t(item->mUnknown56) << 18 |
                   uint64_t(item->mUnknown56) << 19;
        },
        [](DrawItem* item) {
            return 0x79 | uint64_t(isSet(item->mUnknown51)) << 13 | uint64_t(isSet(item->mUnknown51)) << 14 | uint64_t(isSet(item->mUnknown57)) << 22 |
                   uint64_t(isSet(item->mUnknown58)) << 20 | uint64_t(isSet(item->mUnknown58)) << 21;
        },
        [](DrawItem* item) { return 0x800079 | uint64_t(isSet(item->mUnknown51)) << 15; },
    }};
    item->mPasses = cPasses[item->mSortKey >> 54 & 3](item) & allowed;
    if (item->mWater) {
        std::shared_ptr<ViewCamera> camera = view.getCamera().lock();
        if (camera) camera->setWaterVisible();
    }
    view.getCameraUnchecked()->mQueues.add(item);
}

// 0x10361f0 _ZNSt3__15arrayINS_8functionIFmPN6engine8DrawItemEEEELm4EED2Ev
// 0x1039a10 _ZNSt3__110__function6__funcIZN6engine10SceneModel9drawShapeERNS2_10RenderViewEibbPKNS2_13InstanceRangeEE3$_1NS_9allocatorIS9_EEFmPNS2_8DrawItemEEEclEOSD_
// 0x1039950 _ZNSt3__110__function6__funcIZN6engine10SceneModel9drawShapeERNS2_10RenderViewEibbPKNS2_13InstanceRangeEE3$_2NS_9allocatorIS9_EEFmPNS2_8DrawItemEEEclEOSD_
// 0x1039890 _ZNSt3__110__function6__funcIZN6engine10SceneModel9drawShapeERNS2_10RenderViewEibbPKNS2_13InstanceRangeEE3$_3NS_9allocatorIS9_EEFmPNS2_8DrawItemEEEclEOSD_
// 0x1039800 _ZNSt3__110__function6__funcIZN6engine10SceneModel9drawShapeERNS2_10RenderViewEibbPKNS2_13InstanceRangeEE3$_4NS_9allocatorIS9_EEFmPNS2_8DrawItemEEEclEOSD_

// 0x1037830 _ZN6engine10SceneModel7prepareERNS_13RenderContextE
void SceneModel::prepare(RenderContext& context) { mResource->mData->calculateView(0, context.mUnknown10, context.mScreen); }
// 0x10380e0 _ZN6engine10SceneModel9isVisibleERNS_10RenderViewE
bool SceneModel::isVisible(RenderView& view) { return view.mFrustum.contains(*mResource->mData->mBounds); }

// 0x1037850 _ZN6engine10SceneModel6updateEi
void SceneModel::update(int frame) {
    if (mBeforeUpdate) mBeforeUpdate(*this, frame);
    updateMatrices(frame);
    if (mAfterUpdate) mAfterUpdate(*this, frame);
}

static inline float32x4_t toVector3(float32x4_t v) { return vcombine_f32(vget_low_f32(v), vset_lane_f32(vgetq_lane_f32(v, 2), vdup_n_f32(0), 0)); }
static inline float32x4_t getColumnZ(const ViewMatrix& m) {
    float32x2_t xy = vset_lane_f32(vgetq_lane_f32(m.v[1], 2), vset_lane_f32(vgetq_lane_f32(m.v[0], 2), vdup_n_f32(0), 0), 1);
    return vcombine_f32(xy, vset_lane_f32(vgetq_lane_f32(m.v[2], 2), vdup_n_f32(0), 0));
}

// 0x103a840 _ZN6engine10SceneModel13drawSubMeshesERNS_10RenderViewEi
USED void SceneModel::drawSubMeshes(RenderView& view, int shape) {
    const ModelShape* shapes = mResource->mData->mShapes;
    const ModelShape* own = &shapes[shape];
    std::vector<bool> drawn;
    drawn.resize(own->mInfo->mMesh->mSubMeshCount);
    {
        InstanceRange range;
        while (findSubMeshes(own, &range, &view.mFrustum, 0)) {
            drawShape(view, shape, false, true, &range);
            for (int i = 0; i < range.mCount; i++) drawn[range.mFirst + i] = true;
        }
    }
    const SubMeshBounds* bounds = shapes[shape].mSubMeshBounds;
    if (!bounds) return;
    for (size_t i = 0; i < own->mInfo->mMesh->mSubMeshCount; i++) {
        if (drawn[i]) continue;
        if (castsShadow(view.mFrustum, toVector3(bounds[i].mMin), toVector3(bounds[i].mMax), vsubq_f32(vdupq_n_f32(0), getColumnZ(view.mLightMatrix)))) {
            InstanceRange one;
            one.mFirst = i;
            one.mCount = 1;
            drawShape(view, shape, true, true, &one);
        }
    }
}

// 0x10378c0 _ZN6engine10SceneModel4drawERNS_10RenderViewE
void SceneModel::draw(RenderView& view) {
    if (!mPassMode) return;
    bool onlyShadow = false;
    mCulled = false;
    if (mVisible) {
        if (view.mCulling) {
            bool visible = isVisible(view);
            mCulled = !visible;
            if (!visible) {
                const Sphere* bounds = mResource->mData->mBounds;
                if (!castsShadow(view, bounds->mCenter, bounds->mRadius)) return;
                onlyShadow = true;
                mCulled = false;
            }
        } else {
            mCulled = false;
        }
    }
    int mode = mVisible ? mCullMode : 0;
    for (size_t i = 0, count = mResource->mData->mShapeCount; i < count; i++) {
        if (mShapeVisible[i] != 1) continue;
        const ModelData* data = mResource->mData;
        const ModelShape& shape = data->mShapes[i];
        if (!data->isBoneVisible(shape.mInfo->mBone) || !data->isMaterialVisible(shape.mInfo->mMaterial)) continue;
        switch (mode) {
        case 0:
            drawShape(view, i, onlyShadow, false, nullptr);
            break;
        case 2:
            if (shape.mInfo->mMesh->mSubMeshCount >= 2) {
                drawSubMeshes(view, i);
                break;
            }
        case 1:
            if (view.mFrustum.contains(*shape.mBounds)) {
                drawShape(view, i, onlyShadow, false, nullptr);
            } else if (castsShadow(view, shape.mBounds->mCenter, shape.mBounds->mRadius)) {
                drawShape(view, i, true, false, nullptr);
            }
            break;
        }
    }
}

// 0x1037b00 _ZN6engine10SceneModel8allocateEm
void* SceneModel::allocate(size_t size) {
    FrameHeap& heap = Graphics::instance().mResources->mFrameHeap;
    void* p = heap.mCurrent;
    heap.mCurrent += size;
    return p;
}

// The types of the renderers are built where the vtables are used.
// 0x103da40 _ZNK6engine18DepthShapeRenderer8isKindOfEPK8TypeInfo
// 0x103dae0 _ZNK6engine18DepthShapeRenderer7getTypeEv
// 0x103da90 _ZN6engine18DepthShapeRenderer4typeEv
// 0x103e120 _ZNK6engine18OtherShapeRenderer8isKindOfEPK8TypeInfo
// 0x103e1c0 _ZNK6engine18OtherShapeRenderer7getTypeEv
// 0x103e170 _ZN6engine18OtherShapeRenderer4typeEv

}  // namespace engine
