// build: lto GpuObject.cpp
// Creation of the passes in the graphics heap, one function per pass.
#include <utility>
#include "engine/EffectPasses.h"
#include "engine/MainPasses.h"
#include "engine/PostProcess.h"

namespace engine {

class HudPass : public RenderPass {     // size 0x1e0, not looked at yet
public:
    HudPass() noexcept;     // 0x10d8380
    uint8_t mUnknown70[0x170];
};

// Returns an object that was created in the graphics heap (the result comes first, see docs/MATCHING.md).
template <class T, class... Args> void create(Owned<T>* out, Args... args) {
    new (out) Owned<T>(new (HeapTag{}) T(args...));
}

// 0x0ecd5f0 _ZN6engine6createINS_7HudPassEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<HudPass>* out);
// 0x0fdaff0 _ZN6engine6createINS_16LightCullingPassEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<LightCullingPass>* out);
// 0x0fdc7f0 _ZN6engine6createINS_13ShadowMapPassEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<ShadowMapPass>* out);
// 0x0fdc8f0 _ZN6engine6createINS_14UnderWaterPassEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<UnderWaterPass>* out);
// 0x0fdc9f0 _ZN6engine6createINS_19WaterReflectionPassEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<WaterReflectionPass>* out);
// 0x0fdcaf0 _ZN6engine6createINS_10Base3DPassEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<Base3DPass>* out);
// 0x0fdcbf0 _ZN6engine6createINS_11Front3DPassEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<Front3DPass>* out);
// 0x0fdccf0 _ZN6engine6createINS_15PostProcessPassEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<PostProcessPass>* out);
// 0x0fdcdf0 _ZN6engine6createINS_11CapturePassEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<CapturePass>* out);
// 0x1007ee0 _ZN6engine6createINS_15PostProcessSsaoEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<PostProcessSsao>* out);
// 0x10081c0 _ZN6engine6createINS_19PostProcessFastSsaoEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<PostProcessFastSsao>* out);
// 0x10082c0 _ZN6engine6createINS_23PostProcessDepthOfFieldEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<PostProcessDepthOfField>* out);
// 0x10083c0 _ZN6engine6createINS_16PostProcessBloomEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<PostProcessBloom>* out);
// 0x10084d0 _ZN6engine6createINS_22PostProcessColorFilterEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<PostProcessColorFilter>* out);
// 0x10085d0 _ZN6engine6createINS_15PostProcessFxaaEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<PostProcessFxaa>* out);
// 0x10086d0 _ZN6engine6createINS_20PostProcessGrayScaleEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<PostProcessGrayScale>* out);
// 0x10087d0 _ZN6engine6createINS_15PostProcessFadeEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<PostProcessFade>* out);
// 0x10817b0 _ZN6engine6createINS_16EffectOpaquePassEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<EffectOpaquePass>* out);
// 0x10818b0 _ZN6engine6createINS_21EffectTranslucentPassEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<EffectTranslucentPass>* out);
// 0x10819b0 _ZN6engine6createINS_15EffectDepthPassEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<EffectDepthPass>* out);
// 0x1081ab0 _ZN6engine6createINS_17EffectStencilPassEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<EffectStencilPass>* out);
// 0x1081bb0 _ZN6engine6createINS_15EffectFrontPassEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<EffectFrontPass>* out);
// 0x1081cb0 _ZN6engine6createINS_16EffectShadowPassEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<EffectShadowPass>* out);
// 0x1081db0 _ZN6engine6createINS_26EffectUnderWaterOpaquePassEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<EffectUnderWaterOpaquePass>* out);
// 0x1081eb0 _ZN6engine6createINS_31EffectUnderWaterTranslucentPassEJEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<EffectUnderWaterTranslucentPass>* out);
// 0x1007fe0 _ZN6engine6createINS_18PostProcessTargetsEJiiEEEvPNSt3__110unique_ptrIT_NS_12EngineDeleteEEEDpT0_
template __attribute__((used)) void create(Owned<PostProcessTargets>* out, int width, int height);

}  // namespace engine
