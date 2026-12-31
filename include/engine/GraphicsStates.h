#pragma once
// Fixed function states: how colours are mixed, how depth and stencil are tested, how triangles are filled.
// Everything in nn::gfx is named after what it does; names are ours.
#include <stddef.h>
#include <stdint.h>

namespace nn { namespace gfx {

struct BlendStateInfoData {             // size 0x30
    uint8_t mTargetCount;
    uint8_t mUnknown1;
    short mFlags;
    float mConstants[4];
    const struct BlendTargetStateInfo* mTargets;    // +0x18
    uint64_t mReserved[2];
};
struct BlendStateInfo : BlendStateInfoData { void setDefault() noexcept; };         // 0x113e060
struct BlendTargetStateInfoData {       // size 0x20
    uint8_t mEnabled : 1;
    uint8_t mColorSource, mColorTarget, mColorOp;   // +0x01
    uint8_t mAlphaSource, mAlphaTarget, mAlphaOp;   // +0x04
    uint8_t mChannels;
    uint64_t mReserved[3];
};
struct BlendTargetStateInfo : BlendTargetStateInfoData { void setDefault() noexcept; };     // 0x113e030

struct StencilStateInfoData {           // size 0x10
    uint8_t mFail, mDepthFail, mPass, mCompare;
    uint8_t mReference;
    uint8_t mReserved[11];
};
struct StencilStateInfo : StencilStateInfoData { void setDefault() noexcept; };     // 0x113e090
struct DepthStencilStateInfoData {      // size 0x40
    uint8_t mDepthCompare;
    uint8_t mStencilReadMask, mStencilWriteMask;
    uint8_t mUnknown3;
    short mDepthTest : 1, mDepthWrite : 1, mStencilTest : 1, mUnknown4 : 13;    // +0x04
    short mUnknown6;
    StencilStateInfo mFront, mBack;     // +0x08
    uint64_t mReserved[3];
};
struct DepthStencilStateInfo : DepthStencilStateInfoData { void setDefault() noexcept; };   // 0x113e0a0

struct RasterizerStateInfoData {        // size 0x40
    uint8_t mFill, mFrontFace, mCull, mTopology;
    short mUnknown4 : 1, mUnknown5 : 1, mDepthClip : 1, mScissor : 1, mUnused4 : 12;     // +0x04
    float mDepthBiasSlope;      // +0x08
    int mDepthBias;
    uint64_t mUnknown10[6];
};
struct RasterizerStateInfo : RasterizerStateInfoData { void setDefault() noexcept; };       // 0x113dfe0

class BlendStateImpl {          // size 0x28
public:
    BlendStateImpl() noexcept;          // 0x1146450
    ~BlendStateImpl() noexcept;         // 0x1146460
    static size_t getRequiredMemorySize(const BlendStateInfo& info) noexcept;       // 0x1146440
    void setMemory(void* memory, size_t size) noexcept;     // 0x1146470
    void* getMemory() noexcept;         // 0x1146480
    void initialize(void* device, const BlendStateInfo& info) noexcept;     // 0x1146490
    void finalize(void* device) noexcept;       // 0x11466a0
    uint64_t mData[5];
};
class DepthStencilStateImpl {   // size 0x1c
public:
    DepthStencilStateImpl() noexcept;   // 0x11466b0
    ~DepthStencilStateImpl() noexcept;  // 0x11466c0
    void initialize(void* device, const DepthStencilStateInfo& info) noexcept;      // 0x11466d0
    void finalize(void* device) noexcept;       // 0x1146880
    int mData[7];
};
class RasterizerStateImpl {     // size 0x30
public:
    RasterizerStateImpl() noexcept;     // 0x1146240
    ~RasterizerStateImpl() noexcept;    // 0x1146250
    void initialize(void* device, const RasterizerStateInfo& info) noexcept;        // 0x1146260
    void finalize(void* device) noexcept;       // 0x1146430
    uint64_t mData[6];
};

class CommandBuffer; class ViewportScissorState;
void setBlendState(CommandBuffer* commands, const BlendStateImpl* state) noexcept;                  // 0x113ec40
void setDepthStencilState(CommandBuffer* commands, const DepthStencilStateImpl* state) noexcept;    // 0x113ecf0
void setRasterizerState(CommandBuffer* commands, const RasterizerStateImpl* state) noexcept;        // 0x113eb40

}}  // namespace nn::gfx

namespace engine {

// How one target is blended.
struct BlendInfo {              // size 0x50
    nn::gfx::BlendStateInfo mState;
    nn::gfx::BlendTargetStateInfo mTarget;
};

// Each keeps what it was made from.
struct BlendState {             // size 0x80
    BlendState() noexcept : mInfo(), mInitialized(false) {}
    inline ~BlendState();
    void initialize(BlendInfo& info) noexcept;       // 0x1015780
    inline void finalize() noexcept;
    nn::gfx::BlendStateImpl mImpl;
    BlendInfo mInfo;            // +0x28
    bool mInitialized;          // +0x78
};
struct __attribute__((packed, aligned(4))) DepthStencilInfoCopy { nn::gfx::DepthStencilStateInfo mInfo; };
struct DepthStencilState {      // size 0x60
    DepthStencilState() noexcept : mInfo(), mInitialized(false) {}
    inline ~DepthStencilState();
    inline void initialize(const nn::gfx::DepthStencilStateInfo& info) noexcept;
    inline void finalize() noexcept;
    nn::gfx::DepthStencilStateImpl mImpl;
    DepthStencilInfoCopy mInfo;     // +0x1c
    bool mInitialized;          // +0x5c
};
struct RasterizerState {        // size 0x78
    RasterizerState() noexcept : mInfo(), mInitialized(false) {}
    inline ~RasterizerState();
    inline void initialize(const nn::gfx::RasterizerStateInfo& info) noexcept;
    inline void finalize() noexcept;
    nn::gfx::RasterizerStateImpl mImpl;
    nn::gfx::RasterizerStateInfo mInfo;     // +0x30
    bool mInitialized;          // +0x70
};

// Fixed function states of one kind of pass.
struct PassState {              // size 0x160
    ~PassState();               // 0x1012420
    void finalize();            // 0x10126e0
    void* mUnknown0;
    BlendState mBlend;          // +0x08
    DepthStencilState mDepthStencil;    // +0x88
    RasterizerState mRasterizer;        // +0xe8
};

enum PassStateKind {
    cState_ZPre = 0, cState_Add = 2, cState_Opacity = 3, cState_Translucent = 4, cState_UnderWaterAdd = 5,
    cState_DecalReceiveZPre = 10, cState_OpacityZPre = 11, cState_Decal = 12, cState_FrontIgnore = 13,
    cState_Front3DOpacity = 14, cState_Front3DTranslucent = 15, cState_Front3DAdd = 16,
};

// One for each PassStateKind.
struct PassStateList {
    PassState m00, m01, m02, m03, m04, m05, m06, m07, m08, m09, m10, m11, m12, m13, m14, m15, m16;
};
class PassStates {              // size 0x1768
public:
    PassStates();               // 0x1011850
    ~PassStates();              // 0x1012980
    void finalize();            // 0x1012a40
    void initialize();          // 0x1012b00
    const PassState& operator[](int kind) const { return (&mStates.m00)[kind]; }
    void* mUnknown0;
    PassStateList mStates;
};

}  // namespace engine
