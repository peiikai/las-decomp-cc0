#pragma once
// Post processing: the effects applied to the finished picture, one pass per effect. The passes are named after the names
// they carry in the game's data; the names of the groups of members are ours.
#include "engine/RenderPass.h"
#include "engine/ScreenShaders.h"
#include "engine/ShaderObjects.h"
#include "engine/Texture.h"
#include "engine/UniformBlock.h"

namespace engine {
class GpuTexture;

// Numbers of parameters in a shader. Separate members, not an array: the compiler joins the
// stores differently.
template <int N> struct ShaderSlots;
template <> struct ShaderSlots<1> { ShaderSlot a; };
template <> struct ShaderSlots<2> { ShaderSlot a, b; };
template <> struct ShaderSlots<3> { ShaderSlot a, b, c; };
template <> struct ShaderSlots<4> { ShaderSlot a, b, c, d; };
template <> struct ShaderSlots<5> { ShaderSlot a, b, c, d, e; };
template <> struct ShaderSlots<-2> { ShaderSlot a; UnsetShaderSlot b; };

// A shader with the slots of its inputs. One type per shader, since the game has the destructor once per type.
// The last parameter: more members.
#define SCREEN_SHADER(Class, Slots, ...) \
    struct Class { \
        ~Class(); \
        void initialize() noexcept; \
        void initialize(const char* name) noexcept; \
        __VA_ARGS__ \
        ScreenShaderPtr mShader{nullptr, nullptr}; \
        ShaderSlots<Slots> mSlots; \
    };
// The same with the factory that makes the shader.
#define SCREEN_SHADER_WITH_FACTORY(Class, Factory, Slots, ...) \
    struct Class { \
        ~Class(); \
        void initialize() noexcept; \
        void initialize(const char* name) noexcept; \
        __VA_ARGS__ \
        Factory mFactory; \
        ScreenShaderPtr mShader{nullptr, nullptr}; \
        ShaderSlots<Slots> mSlots; \
    };
// The same without a destructor of its own.
#define INLINE_SHADER_WITH_FACTORY(Class, Factory, Slots, ...) \
    struct Class { \
        void initialize() noexcept; \
        __VA_ARGS__ \
        Factory mFactory; \
        ScreenShaderPtr mShader{nullptr, nullptr}; \
        ShaderSlots<Slots> mSlots; \
    };

STATIC_SELECTOR(Brightpass0Selector)    // vtable 0x1c4a508, brightpass_mode 0
SHADER_FACTORY(Brightpass0Factory, Brightpass0Selector, ShadingModel)   // vtable 0x1c4a420
STATIC_SELECTOR(Brightpass1Selector)    // vtable 0x1c4a4a0, brightpass_mode 1
SHADER_FACTORY(Brightpass1Factory, Brightpass1Selector, ShadingModel)   // vtable 0x1c4a460
STATIC_SELECTOR(Tonemap0Selector)    // vtable 0x1c4acc8, tonemap_mode 0, use_auto_exposure 0, use_vignette 0, use_color_transform 0, chromatic_aberration_mode 0, radial_blur_mode 0
SHADER_FACTORY(Tonemap0Factory, Tonemap0Selector, ShadingModel)   // vtable 0x1c4a808
STATIC_SELECTOR(Tonemap1Selector)    // vtable 0x1c4ac10, tonemap_mode 1, use_auto_exposure 0, use_vignette 0, use_color_transform 0, chromatic_aberration_mode 0, radial_blur_mode 0
SHADER_FACTORY(Tonemap1Factory, Tonemap1Selector, ShadingModel)   // vtable 0x1c4a868
STATIC_SELECTOR(Tonemap1AutoExposureSelector)    // vtable 0x1c4ab58, tonemap_mode 1, use_auto_exposure 1, use_vignette 0, use_color_transform 0, chromatic_aberration_mode 0, radial_blur_mode 0
SHADER_FACTORY(Tonemap1AutoExposureFactory, Tonemap1AutoExposureSelector, ShadingModel)   // vtable 0x1c4a8c8
STATIC_SELECTOR(Tonemap2Selector)    // vtable 0x1c4aaa0, tonemap_mode 2, use_auto_exposure 0, use_vignette 0, use_color_transform 0, chromatic_aberration_mode 0, radial_blur_mode 0
SHADER_FACTORY(Tonemap2Factory, Tonemap2Selector, ShadingModel)   // vtable 0x1c4a928
STATIC_SELECTOR(Tonemap2AutoExposureSelector)    // vtable 0x1c4a9e8, tonemap_mode 2, use_auto_exposure 1, use_vignette 0, use_color_transform 0, chromatic_aberration_mode 0, radial_blur_mode 0
SHADER_FACTORY(Tonemap2AutoExposureFactory, Tonemap2AutoExposureSelector, ShadingModel)   // vtable 0x1c4a988
STATIC_SELECTOR(ShaderPass0Selector)    // vtable 0x1c4afb8, shader_pass 0
SHADER_FACTORY(ShaderPass0Factory, ShaderPass0Selector, ShadingModel)   // vtable 0x1c4ad80
STATIC_SELECTOR(ShaderPass1Selector)    // vtable 0x1c4af50, shader_pass 1
SHADER_FACTORY(ShaderPass1Factory, ShaderPass1Selector, ShadingModel)   // vtable 0x1c4adc0
STATIC_SELECTOR(ShaderPass2Selector)    // vtable 0x1c4aee8, shader_pass 2
SHADER_FACTORY(ShaderPass2Factory, ShaderPass2Selector, ShadingModel)   // vtable 0x1c4ae00
STATIC_SELECTOR(ShaderPass3Selector)    // vtable 0x1c4ae80, shader_pass 3
SHADER_FACTORY(ShaderPass3Factory, ShaderPass3Selector, ShadingModel)   // vtable 0x1c4ae40
STATIC_SELECTOR(DofFactor0Selector)    // vtable 0x1c4b4a8, dof_factor_pass 0
SHADER_FACTORY(DofFactor0Factory, DofFactor0Selector, ShadingModel)   // vtable 0x1c4b120
STATIC_SELECTOR(DofFactor1Selector)    // vtable 0x1c4b440, dof_factor_pass 1
SHADER_FACTORY(DofFactor1Factory, DofFactor1Selector, ShadingModel)   // vtable 0x1c4b160
STATIC_SELECTOR(DofFactor2Selector)    // vtable 0x1c4b3d8, dof_factor_pass 2
SHADER_FACTORY(DofFactor2Factory, DofFactor2Selector, ShadingModel)   // vtable 0x1c4b1a0
STATIC_SELECTOR(DofFactor3Selector)    // vtable 0x1c4b370, dof_factor_pass 3
SHADER_FACTORY(DofFactor3Factory, DofFactor3Selector, ShadingModel)   // vtable 0x1c4b1e0
STATIC_SELECTOR(DofFactor4Selector)    // vtable 0x1c4b308, dof_factor_pass 4
SHADER_FACTORY(DofFactor4Factory, DofFactor4Selector, ShadingModel)   // vtable 0x1c4b220
STATIC_SELECTOR(DofFactor5Selector)    // vtable 0x1c4b2a0, dof_factor_pass 5
SHADER_FACTORY(DofFactor5Factory, DofFactor5Selector, ShadingModel)   // vtable 0x1c4b260


class PFXBlurParamBlockBase : public PFXBlurParamBlock {
public:
    void initialize(int frames, int width, int height, float scale, float strength);        // 0x1061720
    // The weights and offsets of five samples.
    virtual void calculate(Vector4* out, int width, int height, float scale, float offset, float strength) = 0;
    float mWidth = 0.0f, mHeight = 0.0f;    // +0x80
    float mScale = 1.0f, mOffset = 0.0f, mStrength = 1.0f;
};
class PFXBlurHParamBlock : public PFXBlurParamBlockBase {   // vtable 0x1c4a680, size 0xa0
public:
    PFXBlurHParamBlock();
    virtual ~PFXBlurHParamBlock();
    void calculate(Vector4* out, int width, int height, float scale, float offset, float strength);     // 0x10618d0
};
class PFXBlurVParamBlock : public PFXBlurParamBlockBase {   // vtable 0x1c4a6e0
public:
    PFXBlurVParamBlock();
    virtual ~PFXBlurVParamBlock();
    void calculate(Vector4* out, int width, int height, float scale, float offset, float strength);     // 0x10619c0
};
struct BlurBlocks {     // size 0x140
    BlurBlocks();
    void initialize(int frames, int width, int height) noexcept;       // 0x10778f0
    PFXBlurHParamBlock mHorizontal;
    PFXBlurVParamBlock mVertical;
};

// Light that spreads around bright parts.
class PostProcessBloom : public RenderPass {    // vtable 0x1c4a3b0, size 0xb30
public:
    PostProcessBloom();
    void initialize(int width, int height) noexcept;
    virtual ~PostProcessBloom();
    void resize(int, int width, int height);
    void render(RenderContext& context);

    struct Size {
        int width, height;
    };
    // The picture at a half, a quarter and so on; and how large the textures are.
    struct Sizes {
        Size mPicture[5];
        Size mTexture[4];
    };
    struct Targets {
        void initialize(int frames, const Sizes& sizes);
        Targets() : mTextures() {}
        ~Targets();
        RenderTexture mTextures[8];
    };
    struct Brightpass {
        ~Brightpass();
        void initialize(int frames, const Sizes& sizes);
        void clear();
        void draw(RenderContext& context, RenderTexture& target);
        int mMode = 0;
        Brightpass0Factory mFactory0;       // +0x08
        Brightpass1Factory mFactory1;       // +0x10
        std::vector<ScreenShaderPtr> mShaders;      // +0x18
        ShaderSlots<1> mSlot;                   // +0x30
        PFXSrcTexParamBlock mSource;        // +0x38
        PFXBrightpassParamBlock mParam;     // +0x70
    };
    struct Blur {
        Blur();
        void draw(RenderContext& context, int level, RenderTexture& source, RenderTexture& between, RenderTexture& target);
        void initialize(int frames, const Sizes& sizes);
        ~Blur();
        ScreenShaderPtr mShader{nullptr, nullptr};
        ShaderSlots<1> mSlot;                   // +0x10
        struct Level {
            PFXBlurHParamBlock mHorizontal;
            PFXBlurVParamBlock mVertical;
        };
        Level mLevels[4];              // +0x20
        float mUnknown520 = 1.0f, mUnknown524 = 0.2f;
    };
    struct Reduce {
        ~Reduce();
        void initialize(int frames, const Sizes& sizes);
        ScreenShaderPtr mShader{nullptr, nullptr};
        ShaderSlots<1> mSlot;                   // +0x10
        PFXSrcTexParamBlock mSources[3];    // +0x18
    };
    struct Add {
        ~Add();
        void initialize();
        void draw(RenderContext& context, RenderTexture& texture0, RenderTexture& texture1, RenderTexture& target);
        ScreenShaderPtr mShader{nullptr, nullptr};
        ShaderSlots<2> mSlots;               // +0x10
    };
    struct Composite {
        ~Composite();
        void initialize(int frames);
        void draw(RenderContext& context, GpuTexture* texture0, RenderTexture& texture1);
        ScreenShaderPtr mShader{nullptr, nullptr};
        ShaderSlots<2> mSlots;               // +0x10
        PFXCompositeScaleParamBlock mScale; // +0x20
    };
    Targets mTargets;           // +0x70
    Brightpass mBrightpass;     // +0x3f0
    Blur mBlur;                 // +0x4a0
    Reduce mReduce;             // +0x9d0
    Add mAdd;                   // +0xa90
    Composite mComposite;       // +0xab0
    float mUnknownB10 = 1.0f;
    Vector4 mTint = {1.0f, 1.0f, 1.0f, 1.0f};   // +0xb20
};

// Exposure, tone mapping and colour correction.
class PostProcessColorFilter : public RenderPass {      // vtable 0x1c4a798, size 0x518
public:
    PostProcessColorFilter() noexcept;
    virtual ~PostProcessColorFilter();
    void render(RenderContext& context);

    // Measures how bright the picture is.
    struct AutoExposure {
        AutoExposure();     // 0x1062330
        void draw(RenderContext& context);
        void initialize() noexcept;
        INLINE_SHADER_WITH_FACTORY(Shader0, ShaderPass0Factory, 1, void draw(RenderContext& context, RenderTexture& target, GpuTexture* texture);)
        INLINE_SHADER_WITH_FACTORY(Shader1, ShaderPass1Factory, 1, void draw(RenderContext& context, RenderTexture& target, GpuTexture* texture);)
        INLINE_SHADER_WITH_FACTORY(Shader2, ShaderPass2Factory, 1, void draw(RenderContext& context, RenderTexture& target, RenderTexture& texture);)
        INLINE_SHADER_WITH_FACTORY(Shader3, ShaderPass3Factory, 2, void draw(RenderContext& context, RenderTexture* textures, RenderTexture& texture, UniformBlock& param);)
        Shader0 mShader0;
        Shader1 mShader1;       // +0x20
        Shader2 mShader2;       // +0x40
        Shader3 mShader3;       // +0x60
        RenderTexture mTextures[6];    // +0x80
        PFXAutoExposureParamBlock mParam;   // +0x320
        float mPart = 0.75f;        // +0x368: how much of the picture counts
        bool mStarted = false;      // +0x36c
    };
    class TonemapShader {       // vtable 0x1c4a9c8
    public:
        virtual bool usesAutoExposure() const { return false; }
        virtual ShaderFactory* getFactory() = 0;
        void initialize() noexcept;
        ScreenShaderPtr mShader{nullptr, nullptr};
        ShaderSlots<2> mSlots;
    };
    template <class Factory, bool AutoExposure> class TonemapShaderOf : public TonemapShader {
    public:
        bool usesAutoExposure() const { return AutoExposure; }
        ShaderFactory* getFactory() { return &mFactory; }
        Factory mFactory;       // +0x20
    };
    struct Tonemap {
        Tonemap();      // 0x1062480
        void initialize() noexcept;
        TonemapShaderOf<Tonemap0Factory, false> mShader0;
        TonemapShaderOf<Tonemap1Factory, false> mShader1;               // +0x28
        TonemapShaderOf<Tonemap1AutoExposureFactory, true> mShader1Auto;    // +0x50
        TonemapShaderOf<Tonemap2Factory, false> mShader2;               // +0x78
        TonemapShaderOf<Tonemap2AutoExposureFactory, true> mShader2Auto;    // +0xa0
        std::vector<TonemapShader*> mShaders;   // +0xc8
        uint32_t mMode = 1;                     // +0xe0
        PFXTonemapParamBlock mParam;            // +0xe8
    };
    AutoExposure mAutoExposure;     // +0x70
    Tonemap mTonemap;               // +0x3e0
    bool mEnabled = false;          // +0x510
};

// Blurs what is out of focus.
class PostProcessDepthOfField : public RenderPass {     // vtable 0x1c4b0d0, size 0x960
public:
    PostProcessDepthOfField() noexcept;
    void initialize(int width, int height) noexcept;
    virtual ~PostProcessDepthOfField();
    void resize(int, int width, int height);
    void render(RenderContext& context);

    struct Factors {
        Factors();
        void initialize() noexcept;
        ~Factors();
        SCREEN_SHADER_WITH_FACTORY(Shader0, DofFactor0Factory, 1, void draw(RenderContext& context, RenderTexture& target, PFXDoFParamBlock& param, GpuTexture* texture);)
        SCREEN_SHADER_WITH_FACTORY(Shader1, DofFactor1Factory, 1, void draw(RenderContext& context, RenderTexture* textures, UniformBlock& block, PFXDoFParamBlock& param);)
        SCREEN_SHADER_WITH_FACTORY(Shader2, DofFactor2Factory, 1, void draw(RenderContext& context, RenderTexture* textures, UniformBlock& block, PFXDoFParamBlock& param);)
        SCREEN_SHADER_WITH_FACTORY(Shader3, DofFactor3Factory, -2, void draw(RenderContext& context, RenderTexture* textures);)
        SCREEN_SHADER_WITH_FACTORY(Shader4, DofFactor4Factory, 1, void draw(RenderContext& context, RenderTexture* textures, UniformBlock& block, PFXDoFParamBlock& param);)
        SCREEN_SHADER_WITH_FACTORY(Shader5, DofFactor5Factory, 5, void draw(RenderContext& context, RenderTexture* textures, RenderTexture* others, PFXDoFParamBlock& param, GpuTexture* texture3, GpuTexture* texture4);)
        Shader0 mShader0;
        Shader1 mShader1;
        Shader2 mShader2;
        Shader3 mShader3;
        Shader4 mShader4;
        Shader5 mShader5;
        void draw(RenderContext& context, RenderTexture* textures, UniformBlock& block, PFXDoFParamBlock& param, GpuTexture* texture);
    };
    SCREEN_SHADER(ShaderA, 1, void draw(RenderContext& context, RenderTexture& target, UniformBlock& block, PFXDoFParamBlock& param, GpuTexture* texture);)
    SCREEN_SHADER(ShaderB, 1, void draw(RenderContext& context, RenderTexture& target, UniformBlock& block, PFXDoFParamBlock& param, GpuTexture* texture);)
    SCREEN_SHADER(ShaderC, 4, void draw(RenderContext& context, PFXDoFParamBlock& param, GpuTexture* texture0, GpuTexture* texture1, GpuTexture* texture2, GpuTexture* texture3);)
    SCREEN_SHADER(ShaderD, 1, void draw(RenderContext& context, RenderTexture& target, UniformBlock& block, UniformBlock& direction, GpuTexture* texture);)
    SCREEN_SHADER(ShaderE, 1, void draw(RenderContext& context, RenderTexture& target, UniformBlock& block, GpuTexture* texture);)
    SCREEN_SHADER(ShaderF, 3, void draw(RenderContext& context, UniformBlock& block, GpuTexture* texture0, GpuTexture* texture1, GpuTexture* texture2);)
    SCREEN_SHADER(ShaderG, 4, void draw(RenderContext& context, PFXTiltShiftParamBlock& param, GpuTexture* texture0, GpuTexture* texture1, GpuTexture* texture2, GpuTexture* texture3);)
    SCREEN_SHADER(ShaderH, 2, void draw(RenderContext& context, UniformBlock& block, PFXDoFParamBlock& param, RenderTexture& target, GpuTexture* texture0, GpuTexture* texture1);)
    SCREEN_SHADER(ShaderI, 2, void draw(RenderContext& context, UniformBlock& block, PFXTiltShiftParamBlock& param, RenderTexture& target, GpuTexture* texture0, GpuTexture* texture1);)
    RenderTexture mTextures[6];        // +0x70
    RenderTexture mTextures2[3];       // +0x310
    PFXSrcTexParamBlock mSources[3];        // +0x460
    PFXDoFParamBlock mParam;                // +0x508
    PFXBlurDirParamBlock mBlurDirections[2];    // +0x5a0
    PFXTiltShiftParamBlock mTiltShift;      // +0x620
    ShaderA mShaderA0, mShaderA1, mShaderA2, mShaderA3, mShaderA4;  // +0x6b0
    ShaderB mShaderB;                       // +0x728
    ShaderC mShaderC0, mShaderC1, mShaderC2;  // +0x740
    Factors mFactors;                       // +0x7a0
    ShaderD mShaderD;                       // +0x870
    ShaderE mShaderE0, mShaderE1;        // +0x888
    ShaderF mShaderF;                       // +0x8b8
    ShaderG mShaderG0, mShaderG1;        // +0x8d8
    void* mUnknown918;
    ShaderH mShaderH;                       // +0x920
    ShaderI mShaderI;                       // +0x938
    int mUnknown950 = 0;
    void* mUnknown958;
};

// Ambient occlusion, the cheap version.
class PostProcessFastSsao : public RenderPass {     // vtable 0x1c4b6c0, size 0x260
public:
    PostProcessFastSsao() noexcept;
    void initialize(int width, int height) noexcept;
    virtual ~PostProcessFastSsao();
    void resize(int, int width, int height);
    void render(RenderContext& context);

    SCREEN_SHADER(ShaderA, 1, void draw(RenderContext& context, RenderTexture& target, UniformBlock& param, GpuTexture* texture);)
    SCREEN_SHADER(ShaderB, 2, void draw(RenderContext& context, RenderTexture& target, UniformBlock& param, GpuTexture* texture0, GpuTexture* texture1);)
    SCREEN_SHADER(ShaderC, 2, void draw(RenderContext& context, UniformBlock& param, GpuTexture* texture0, GpuTexture* texture1);)
    RenderTexture mTextures[2];        // +0x70
    FastSSAOParamBlock mParam;                 // +0x150
    ShaderA mShaderA;                       // +0x210
    ShaderB mShaderB;                       // +0x228
    ShaderC mShaderC;                       // +0x240
};

// Ambient occlusion.
class PostProcessSsao : public RenderPass {     // vtable 0x1c4b860, size 0x650
public:
    PostProcessSsao() noexcept;
    void initialize(int width, int height) noexcept;
    virtual ~PostProcessSsao();
    void resize(int, int width, int height);
    void render(RenderContext& context);

    struct Blur {
        Blur() {}
        ~Blur();
        void initialize(int frames, int width, int height) noexcept;
        void draw(RenderContext& context, RenderTexture& source, RenderTexture& between, RenderTexture& target);
        ScreenShaderPtr mShader{nullptr, nullptr};
        ShaderSlots<1> mSlot;                   // +0x10
        BlurBlocks mBlocks;                 // +0x20
    };
    SCREEN_SHADER(ShaderA, 2, void draw(RenderContext& context, RenderTexture& occlusion, GpuTexture* texture);)
    SCREEN_SHADER(ShaderB, 3, inline void draw(RenderContext& context, RenderTexture& occlusion0, RenderTexture& occlusion1, GpuTexture* texture);)
    RenderTexture mTextures[6];        // +0x70
    struct Occlusion {
        void initialize(int frames, int width, int height) noexcept;
        void draw(RenderContext& context, RenderTexture& target);
        std::vector<ScreenShaderPtr> mShaders;
        ShaderSlots<1> mSlot;               // +0x18
        PFXSSAOParamBlock mParam;           // +0x20
        const Camera* mCamera;
        int mUnknown198 = 1;
    };
    Occlusion mOcclusion;                   // +0x310
    Blur mBlur;                             // +0x4b0
    ShaderA mShaderA;                       // +0x610
    ShaderB mShaderB;                       // +0x628
    int mUnknown648 = 2;
};

// Smooths edges.
class PostProcessFxaa : public RenderPass {     // vtable 0x1c4b768, size 0xe8
public:
    PostProcessFxaa() noexcept;
    void initialize(int width, int height) noexcept;
    virtual ~PostProcessFxaa();
    void resize(int, int width, int height);
    void render(RenderContext& context);

    struct Smoothing {
        void initialize(int frames, int width, int height) noexcept;     // 0x1074560
        void draw(RenderContext& context, GpuTexture* texture);
        std::vector<ScreenShaderPtr> mShaders;
        ShaderSlots<1> mSlot;               // +0x18
        PFXAAParamBlock mParam;             // +0x20
        int mUnknown70 = 0;
    };
    Smoothing mSmoothing;                   // +0x70
};

class PostProcessGrayScale : public RenderPass {    // vtable 0x1c4b810, size 0x88
public:
    PostProcessGrayScale() noexcept;
    virtual ~PostProcessGrayScale();
    void render(RenderContext& context);
    void initialize();

    ScreenShaderPtr mShader{nullptr, nullptr};  // +0x70
    ShaderSlots<1> mSlot;                       // +0x80
};

class PostProcessFade : public RenderPass {     // vtable 0x1c4b618, size 0xd0
public:
    PostProcessFade() noexcept;
    virtual ~PostProcessFade();
    void render(RenderContext& context);

    FadeParamBlock mParam;                  // +0x70
    ScreenShaderPtr mShader{nullptr, nullptr};  // +0xb0
    void initialize() noexcept;

    int mOut = 0;           // +0xc0; 0: the picture comes back, else it goes away
    float mDuration = 0.0f;
    float mTime = 0.0f;
    float mValue = 0.0f;    // +0xcc: how much of the colour is seen
};

}  // namespace engine
