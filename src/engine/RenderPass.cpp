// build: lto RenderContext.cpp
// flags: -g
// The base class of all render passes, and the simple passes that draw their queue with one fixed state.
#include "engine/RenderPass.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// 0x0ffc060 _ZN6engine10RenderPass6resizeEiii
void RenderPass::resize(int a, int width, int height) {
    for (auto& child : mChildren) child->resize(a, width, height);
}

// 0x0ffc0e0 _ZN6engine10RenderPass5queueEPNS_8DrawableE
void RenderPass::queue(Drawable* drawable) {
    uint64_t id = mId, mask = drawable->mPassMask;
    if (!(1ull << id & mask)) return;
    mQueue.push_back(drawable);
    for (auto& child : mChildren) child->queue(drawable);
}

// 0x0ffc300 _ZN6engine10RenderPass6renderERNS_13RenderContextE
void RenderPass::render(RenderContext& context) {
    for (auto& c : mChildren) {
        RenderPass* child = c.get();
        if (!child->mEnabled) continue;
        context.mPassId = child->mId;
        child->render(context);
    }
}

// 0x0fdbea0 _ZN6engine10RenderPassD2Ev
RenderPass::~RenderPass() {}

// 0x0ffd9d0 _ZN6engine10RenderPass7setNameEPKc
USED void RenderPass::setName(const char* name) noexcept { mName.assign(name); }

// 0x0ffc460 _ZN6engine10RenderPassC2EhPKc

struct HasId {
    uint8_t mId;
    bool operator()(const Owned<RenderPass>& pass) const { return pass->getId() == mId; }
};

// The pass with this id in the tree below.
// 0x0ffc760 _ZNK6engine10RenderPass4findEh
USED RenderPass* RenderPass::find(uint8_t id) const {
    auto it = std::find_if(mChildren.begin(), mChildren.end(), HasId{id});
    if (it != mChildren.end()) return it->get();
    for (auto& child : mChildren) {
        if (RenderPass* found = child->find(id)) return found;
    }
    return nullptr;
}

// 0x0ffcd50 _ZN6engine10RenderPass13clearChildrenEv
USED void RenderPass::clearChildren() noexcept {
    for (auto& child : mChildren) child->clearChildren();
    mChildren.clear();
}

// 0x0ffcde0 _ZN6engine10RenderPass10clearQueueEv
USED void RenderPass::clearQueue() {
    mQueue.clear();
    for (auto& child : mChildren) child->clearQueue();
}

struct BySortKey {
    bool operator()(const Drawable* a, const Drawable* b) const { return a->mSortKey < b->mSortKey; }
};

// 0x0ffce30 _ZN6engine10RenderPass9sortQueueEv
USED void RenderPass::sortQueue() noexcept {
    std::sort(mQueue.begin(), mQueue.end(), BySortKey{});
    for (auto& child : mChildren) {
        if (child->mEnabled) child->sortQueue();
    }
}

// 0x0ffd920 _ZN6engine10Base3DPassC2Ev
USED Base3DPass::Base3DPass() noexcept : RenderPass(0xff, "RenderPass") {
    mId = 5;
    setName("Base3DPass");
    mColor = Color{0x00, 0x4c, 0x4c, 0xff};
}

// 0x0ffdb90 _ZN6engine10Base3DPass14createChildrenEv
USED void Base3DPass::createChildren() {
    Color color = mColor;
    addNew<DecalReceiveZPrePass>(color);
    addNew<OpacityZPrePass>(color);
    emplace<OpacityPass>(0x2a, "DecalReceive", color);
    addNew<DecalPass>(Color{0xcc, 0x99, 0x33, 0xff});
    emplace<OpacityPass>(0x13, "Base3DOpacity", color);
    addNew<FrontIgnorePass>(color);
    emplace<ZPrePass>(0x14, "Base3DTranslucentZPre", color);
    emplace<TranslucentPass>(0x15, "Base3DTranslucent", color);
    addNew<AddPass>(color);
}

AddPass::AddPass(const Color& color) {
    mId = 0x17;
    setName("Base3DAdd");
    mColor = color;
}

// 0x0ffeaf0 _ZN6engine7AddPass6renderERNS_13RenderContextE
void AddPass::render(RenderContext& context) {
    context.setPassState<cState_Add>();
    context.setColorAndDepthTarget();
    drawQueue(context);
}

TranslucentPass::TranslucentPass(int id, const char* name, const Color& color) {
    mId = id;
    setName(name);
    mColor = color;
}

// 0x0ffed70 _ZN6engine15TranslucentPass6renderERNS_13RenderContextE
void TranslucentPass::render(RenderContext& context) {
    context.setPassState<cState_Translucent>();
    context.setColorAndDepthTarget();
    drawQueue(context);
}

ZPrePass::ZPrePass(int id, const char* name, const Color& color) {
    mId = id;
    setName(name);
    mColor = color;
}

// 0x0ffeff0 _ZN6engine8ZPrePass6renderERNS_13RenderContextE
void ZPrePass::render(RenderContext& context) {
    context.setPassState<cState_ZPre>();
    context.setDepthTargetOnly();
    drawQueue(context);
}

FrontIgnorePass::FrontIgnorePass(const Color& color) {
    mId = 0x2c;
    setName("FrontIgnore");
    mColor = color;
}

// 0x0fff3d0 _ZN6engine15FrontIgnorePass6renderERNS_13RenderContextE
void FrontIgnorePass::render(RenderContext& context) {
    context.setPassState<cState_FrontIgnore>();
    context.setColorAndDepthTarget();
    drawQueue(context);
}

DecalPass::DecalPass(const Color& color) {
    mId = 0x2b;
    setName("Decal");
    mColor = color;
}

// 0x0fff7d0 _ZN6engine9DecalPass6renderERNS_13RenderContextE
void DecalPass::render(RenderContext& context) {
    sortQueue();
    context.setPassState<cState_Decal>();
    context.setColorAndDepthTarget();
    drawQueue(context);
}

OpacityPass::OpacityPass(int id, const char* name, const Color& color) {
    mId = id;
    setName(name);
    mColor = color;
}

// 0x0fffa50 _ZN6engine11OpacityPass6renderERNS_13RenderContextE
void OpacityPass::render(RenderContext& context) {
    context.setPassState<cState_Opacity>();
    context.setColorAndDepthTarget();
    drawQueue(context);
}

OpacityZPrePass::OpacityZPrePass(const Color& color) {
    mId = 0x12;
    setName("Base3DOpacityZPre");
    mColor = color;
}

// 0x0fffe50 _ZN6engine15OpacityZPrePass6renderERNS_13RenderContextE
void OpacityZPrePass::render(RenderContext& context) {
    context.setPassState<cState_OpacityZPre>();
    context.setDepthTargetOnly();
    drawQueue(context);
}

DecalReceiveZPrePass::DecalReceiveZPrePass(const Color& color) {
    mId = 0x29;
    setName("DecalReceiveZPre");
    mColor = color;
}

// 0x1000230 _ZN6engine20DecalReceiveZPrePass6renderERNS_13RenderContextE
void DecalReceiveZPrePass::render(RenderContext& context) {
    context.setPassState<cState_DecalReceiveZPre>();
    context.setDepthTargetOnly();
    drawQueue(context);
}

// 0x1003a10 _ZN6engine11Front3DPassC2Ev
USED Front3DPass::Front3DPass() noexcept : RenderPass(0xff, "RenderPass"), mTarget(nullptr, nullptr) {
    mId = 6;
    setName("Front3DPass");
    mColor = Color{0x00, 0x26, 0x26, 0xff};
}

// 0x1003b30 _ZN6engine11Front3DPassD2Ev
Front3DPass::~Front3DPass() {}

USED void Front3DPass::createChildren() {
    Color color = mColor;
    addNew<Front3DOpacityPass>(color);
    addNew<Front3DZPrePass>(0x14, "Base3DTranslucentZPre", color);
    emplace<TranslucentPass>(0x15, "Base3DTranslucent", color);
    addNew<Front3DTranslucentPass>(color);
    addNew<Front3DAddPass>(color);
    addNew<Front3DZPrePass>(0x12, "Base3DOpacityZPre", color);
}

// 0x1003bb0 _ZN6engine11Front3DPass6resizeEiii
void Front3DPass::resize(int a, int width, int height) {
    mTarget->resize(uint32_t(width), uint32_t(height));
    RenderPass::resize(a, width, height);
}

Front3DAddPass::Front3DAddPass(const Color& color) {
    mId = 0x17;
    setName("Base3DAdd");
    mColor = color;
}

// 0x1004b40 _ZN6engine14Front3DAddPass6renderERNS_13RenderContextE
void Front3DAddPass::render(RenderContext& context) {
    context.setPassState<cState_Front3DAdd>();
    context.setColorAndDepthTarget();
    drawQueue(context);
}

Front3DTranslucentPass::Front3DTranslucentPass(const Color& color) {
    mId = 0x16;
    setName("Base3DTranslucentZNone");
    mColor = color;
}

// 0x1004f40 _ZN6engine22Front3DTranslucentPass6renderERNS_13RenderContextE
void Front3DTranslucentPass::render(RenderContext& context) {
    context.setPassState<cState_Front3DTranslucent>();
    context.setColorAndDepthTarget();
    drawQueue(context);
}

Front3DZPrePass::Front3DZPrePass(int id, const char* name, const Color& color) {
    mId = id;
    setName(name);
    mColor = color;
}

// 0x1005350 _ZN6engine15Front3DZPrePass6renderERNS_13RenderContextE
void Front3DZPrePass::render(RenderContext& context) {
    context.setPassState<cState_Front3DOpacity>();
    context.setDepthTargetOnly();
    drawQueue(context);
}

Front3DOpacityPass::Front3DOpacityPass(const Color& color) {
    mId = 0x13;
    setName("Base3DOpacity");
    mColor = color;
}

// 0x1005730 _ZN6engine18Front3DOpacityPass6renderERNS_13RenderContextE
void Front3DOpacityPass::render(RenderContext& context) {
    context.setPassState<cState_Front3DOpacity>();
    context.setColorAndDepthTarget();
    drawQueue(context);
}

// 0x100bc80 _ZN6engine14UnderWaterPassC2Ev
USED UnderWaterPass::UnderWaterPass() noexcept : RenderPass(0xff, "RenderPass") {
    mId = 3;
    setName("UnderWaterPass");
    mColor = Color{0x2e, 0x8b, 0x57, 0xff};
}

// 0x100be90 _ZN6engine14UnderWaterPassD2Ev
UnderWaterPass::~UnderWaterPass() {}

// 0x100c130 _ZN6engine14UnderWaterPass14createChildrenEjj
USED void UnderWaterPass::createChildren(uint32_t width, uint32_t height) {
    mTargets.initialize(width, height);
    mView.initialize(Graphics::instance().mResources->mFrameCount);
    Color color = mColor;
    addNew<UnderWaterWriteSurfaceDepthPass>(color);
    emplace<ZPrePass>(0xb, "UnderWaterOpacityZPre", color);
    emplace<OpacityPass>(0xc, "UnderWaterOpacity", color);
    emplace<ZPrePass>(0xd, "UnderWaterTranslucentZPre", color);
    emplace<TranslucentPass>(0xe, "UnderWaterTranslucent", color);
    addNew<UnderWaterAddPass>(color);
}

UnderWaterAddPass::UnderWaterAddPass(const Color& color) {
    mId = 0xf;
    setName("UnderWaterAdd");
    mColor = color;
}

// 0x100c6e0 _ZN6engine17UnderWaterAddPass6renderERNS_13RenderContextE
void UnderWaterAddPass::render(RenderContext& context) {
    context.setPassState<cState_UnderWaterAdd>();
    context.setColorAndDepthTarget();
    drawQueue(context);
}

UnderWaterWriteSurfaceDepthPass::UnderWaterWriteSurfaceDepthPass(const Color& color) {
    mId = 0xa;
    setName("UnderWaterWriteSurfaceDepth");
    mColor = color;
}

// 0x100cae0 _ZN6engine31UnderWaterWriteSurfaceDepthPass6renderERNS_13RenderContextE
void UnderWaterWriteSurfaceDepthPass::render(RenderContext& context) {
    context.setPassState<cState_ZPre>();
    context.setSurfaceDepthOnly();
    drawQueue(context);
}

// Copies of the templates in the header.
// 0x0ffc580 _ZNSt3__16vectorINS_10unique_ptrIN6engine10RenderPassENS2_12EngineDeleteEEENS_9allocatorIS5_EEE21__push_back_slow_pathIS5_EEvOT_
// 0x0fdbee0 _ZNSt3__113__vector_baseINS_10unique_ptrIN6engine10RenderPassENS2_12EngineDeleteEEENS_9allocatorIS5_EEED2Ev
// 0x0ffdc60 _ZN6engine10RenderPass6addNewINS_20DecalReceiveZPrePassEEEvRKN2nn4util8Color4u8E
// 0x0ffdd70 _ZN6engine10RenderPass6addNewINS_15OpacityZPrePassEEEvRKN2nn4util8Color4u8E
// 0x0ffde80 _ZN6engine10RenderPass7emplaceINS_11OpacityPassEEEviPKcRKN2nn4util8Color4u8E
// 0x0ffe0e0 _ZN6engine10RenderPass6addNewINS_9DecalPassEEEvRKN2nn4util8Color4u8E
// 0x0ffe1f0 _ZN6engine10RenderPass6addNewINS_15FrontIgnorePassEEEvRKN2nn4util8Color4u8E
// 0x0ffe300 _ZN6engine10RenderPass7emplaceINS_8ZPrePassEEEviPKcRKN2nn4util8Color4u8E
// 0x0ffe560 _ZN6engine10RenderPass7emplaceINS_15TranslucentPassEEEviPKcRKN2nn4util8Color4u8E
// 0x0ffe7c0 _ZN6engine10RenderPass6addNewINS_7AddPassEEEvRKN2nn4util8Color4u8E
// 0x0ffe8d0 _ZN6engine10RenderPass4makeINS_7AddPassEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEERKN2nn4util8Color4u8E
// 0x0fff1b0 _ZN6engine10RenderPass4makeINS_15FrontIgnorePassEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEERKN2nn4util8Color4u8E
// 0x0fff5b0 _ZN6engine10RenderPass4makeINS_9DecalPassEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEERKN2nn4util8Color4u8E
// 0x0fffc30 _ZN6engine10RenderPass4makeINS_15OpacityZPrePassEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEERKN2nn4util8Color4u8E
// 0x1000010 _ZN6engine10RenderPass4makeINS_20DecalReceiveZPrePassEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEERKN2nn4util8Color4u8E
// 0x10044e0 _ZN6engine10RenderPass6addNewINS_18Front3DOpacityPassEEEvRKN2nn4util8Color4u8E
// 0x10045f0 _ZN6engine10RenderPass6addNewINS_15Front3DZPrePassEEEviPKcRKN2nn4util8Color4u8E
// 0x1004700 _ZN6engine10RenderPass6addNewINS_22Front3DTranslucentPassEEEvRKN2nn4util8Color4u8E
// 0x1004810 _ZN6engine10RenderPass6addNewINS_14Front3DAddPassEEEvRKN2nn4util8Color4u8E
// 0x1004920 _ZN6engine10RenderPass4makeINS_14Front3DAddPassEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEERKN2nn4util8Color4u8E
// 0x1004d20 _ZN6engine10RenderPass4makeINS_22Front3DTranslucentPassEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEERKN2nn4util8Color4u8E
// 0x1005120 _ZN6engine10RenderPass4makeINS_15Front3DZPrePassEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEiPKcRKN2nn4util8Color4u8E
// 0x1005510 _ZN6engine10RenderPass4makeINS_18Front3DOpacityPassEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEERKN2nn4util8Color4u8E
// 0x100c2a0 _ZN6engine10RenderPass6addNewINS_31UnderWaterWriteSurfaceDepthPassEEEvRKN2nn4util8Color4u8E
// 0x100c3b0 _ZN6engine10RenderPass6addNewINS_17UnderWaterAddPassEEEvRKN2nn4util8Color4u8E
// 0x100c4c0 _ZN6engine10RenderPass4makeINS_17UnderWaterAddPassEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEERKN2nn4util8Color4u8E
// 0x100c8c0 _ZN6engine10RenderPass4makeINS_31UnderWaterWriteSurfaceDepthPassEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEERKN2nn4util8Color4u8E

// Type information.
// 0x0ffbfd0 _ZNK6engine10RenderPass8isKindOfEPK8TypeInfo
// 0x0ffc000 _ZNK6engine10RenderPass7getTypeEv
// 0x0ecd790 _ZN6engine10RenderPass4typeEv
// 0x0fff9b0 _ZNK6engine11OpacityPass8isKindOfEPK8TypeInfo
// 0x0fffa00 _ZNK6engine11OpacityPass7getTypeEv
// 0x0fffbe0 _ZN6engine11OpacityPass4typeEv
// 0x0ffef50 _ZNK6engine8ZPrePass8isKindOfEPK8TypeInfo
// 0x0ffefa0 _ZNK6engine8ZPrePass7getTypeEv
// 0x0fff160 _ZN6engine8ZPrePass4typeEv
// 0x0ffecd0 _ZNK6engine15TranslucentPass8isKindOfEPK8TypeInfo
// 0x0ffed20 _ZNK6engine15TranslucentPass7getTypeEv
// 0x0ffef00 _ZN6engine15TranslucentPass4typeEv
// 0x1000190 _ZNK6engine20DecalReceiveZPrePass8isKindOfEPK8TypeInfo
// 0x10001e0 _ZNK6engine20DecalReceiveZPrePass7getTypeEv
// 0x10003a0 _ZN6engine20DecalReceiveZPrePass4typeEv
// 0x0fffdb0 _ZNK6engine15OpacityZPrePass8isKindOfEPK8TypeInfo
// 0x0fffe00 _ZNK6engine15OpacityZPrePass7getTypeEv
// 0x0ffffc0 _ZN6engine15OpacityZPrePass4typeEv
// 0x0fff730 _ZNK6engine9DecalPass8isKindOfEPK8TypeInfo
// 0x0fff780 _ZNK6engine9DecalPass7getTypeEv
// 0x0fff960 _ZN6engine9DecalPass4typeEv
// 0x0fff330 _ZNK6engine15FrontIgnorePass8isKindOfEPK8TypeInfo
// 0x0fff380 _ZNK6engine15FrontIgnorePass7getTypeEv
// 0x0fff560 _ZN6engine15FrontIgnorePass4typeEv
// 0x0ffea50 _ZNK6engine7AddPass8isKindOfEPK8TypeInfo
// 0x0ffeaa0 _ZNK6engine7AddPass7getTypeEv
// 0x0ffec80 _ZN6engine7AddPass4typeEv
// 0x0ffdaa0 _ZNK6engine10Base3DPass8isKindOfEPK8TypeInfo
// 0x0ffdaf0 _ZNK6engine10Base3DPass7getTypeEv
// 0x0ffdb40 _ZN6engine10Base3DPass4typeEv
// 0x1005690 _ZNK6engine18Front3DOpacityPass8isKindOfEPK8TypeInfo
// 0x10056e0 _ZNK6engine18Front3DOpacityPass7getTypeEv
// 0x10058c0 _ZN6engine18Front3DOpacityPass4typeEv
// 0x10052b0 _ZNK6engine15Front3DZPrePass8isKindOfEPK8TypeInfo
// 0x1005300 _ZNK6engine15Front3DZPrePass7getTypeEv
// 0x10054c0 _ZN6engine15Front3DZPrePass4typeEv
// 0x1004ea0 _ZNK6engine22Front3DTranslucentPass8isKindOfEPK8TypeInfo
// 0x1004ef0 _ZNK6engine22Front3DTranslucentPass7getTypeEv
// 0x10050d0 _ZN6engine22Front3DTranslucentPass4typeEv
// 0x1004aa0 _ZNK6engine14Front3DAddPass8isKindOfEPK8TypeInfo
// 0x1004af0 _ZNK6engine14Front3DAddPass7getTypeEv
// 0x1004cd0 _ZN6engine14Front3DAddPass4typeEv
// 0x1003ac0 _ZNK6engine11Front3DPass8isKindOfEPK8TypeInfo
// 0x1003b10 _ZNK6engine11Front3DPass7getTypeEv
// 0x10040f0 _ZN6engine11Front3DPass4typeEv
// 0x100ca40 _ZNK6engine31UnderWaterWriteSurfaceDepthPass8isKindOfEPK8TypeInfo
// 0x100ca90 _ZNK6engine31UnderWaterWriteSurfaceDepthPass7getTypeEv
// 0x100cc50 _ZN6engine31UnderWaterWriteSurfaceDepthPass4typeEv
// 0x100c640 _ZNK6engine17UnderWaterAddPass8isKindOfEPK8TypeInfo
// 0x100c690 _ZNK6engine17UnderWaterAddPass7getTypeEv
// 0x100c870 _ZN6engine17UnderWaterAddPass4typeEv
// 0x100be20 _ZNK6engine14UnderWaterPass8isKindOfEPK8TypeInfo
// 0x100be70 _ZNK6engine14UnderWaterPass7getTypeEv
// 0x0fdb840 _ZN6engine14UnderWaterPass4typeEv

}  // namespace engine
