#pragma once
// What is drawn in one frame: a list of views, each with its render passes. All names are ours.
#include <arm_neon.h>
#include <memory>
#include <vector>
#include "engine/UniformBlock.h"

namespace nn { namespace gfx { class CommandBuffer; }}

namespace engine {

class GraphicsFrame;
class RenderView;
struct SceneBlocks;

// Goes through everything in a frame.
class FrameVisitor {
public:
    virtual ~FrameVisitor() {}
    virtual void visit0(void* object) = 0;
    virtual void visit1(void* object) = 0;
    virtual void visit2(void* object) = 0;
    virtual void visit3(void* object) = 0;
};
#define VISITS void visit0(void*) override; void visit1(void*) override; void visit2(void*) override; void visit3(void*) override;
class SetFrameVisitor : public FrameVisitor {       // vtable 0x1c46570
public:
    explicit SetFrameVisitor(int frame) : mFrame(frame) {}
    VISITS
    int mFrame;
};
class PrepareVisitor : public FrameVisitor {        // vtable 0x1c465b0
public:
    explicit PrepareVisitor(GraphicsFrame* frame) : mFrame(frame) {}
    VISITS
    GraphicsFrame* mFrame;
};
class ViewVisitor : public FrameVisitor {           // vtable 0x1c465f0
public:
    ViewVisitor() {}
    VISITS
    RenderView* mView;
};
class ScaleVisitor : public FrameVisitor {          // vtable 0x1c46630
public:
    VISITS
    SceneBlocks* mBlocks;
    float mScale;
};
class BlocksVisitor : public FrameVisitor {         // vtable 0x1c46670
public:
    VISITS
    SceneBlocks* mBlocks;
};
#undef VISITS

struct SceneBlocks {
    UniformBlock* mFirst;
    void* mUnknown8;
    UniformBlock* mSecond;          // +0x10
    uint8_t mUnknown18[0xa0];
    GpuPtr<GpuObject> mObject;      // +0xb8
};

class ViewCamera {
public:
    virtual void unknown0(); virtual void unknown1(); virtual void unknown2(); virtual void unknown3(); virtual void unknown4();
    virtual bool isDirty();         // vtable +0x28
    virtual void unknown6(); virtual void unknown7(); virtual void unknown8();
    virtual void setWaterVisible(); // vtable +0x48
    uint8_t mUnknown8[0x10];
    struct DrawQueues {
        void add(struct DrawItem* item) noexcept;       // 0xffc0e0
        uint8_t mUnknown0[8];
    } mQueues;                      // +0x18
};
struct Sphere { float32x4_t mCenter; float mRadius; };
struct ViewMatrix { float32x4_t v[4]; };        // three axes and the position
struct Plane { float32x4_t mNormal; float mDistance; };
struct ViewFrustum {                // size 0xf0: the planes around what a view shows
    bool contains(const Sphere& sphere) const noexcept;         // 0x1130160
    float32x4_t mMin, mMax;         // the box around it
    Plane mPlanes[6];               // +0x20: they point outwards
    int mCount;                     // +0xe0
};

class RenderView {
public:
    virtual void unknown0(); virtual void unknown1(); virtual void unknown2(); virtual void unknown3(); virtual void unknown4();
    virtual void unknown5(); virtual void unknown6(); virtual void unknown7(); virtual void unknown8();
    virtual void accept(FrameVisitor& visitor);                 // vtable +0x48
    virtual void prepare(int frame, SceneBlocks* blocks);       // vtable +0x50
    virtual void unknownb(); virtual void unknownc(); virtual void unknownd(); virtual void unknowne();
    virtual int getKind() const;                                // vtable +0x78
    std::weak_ptr<ViewCamera> getCamera() const { return mCamera; }
    ViewCamera* getCameraUnchecked() const { return *reinterpret_cast<ViewCamera* const*>(&mCamera); }
    uint8_t mUnknown8[0x18];
    ViewMatrix mViewMatrix;                 // +0x20
    uint8_t mUnknown60[0x80];
    ViewFrustum mFrustum;                   // +0xe0
    bool mCulling;                          // +0x1d0
    int mUnknown1d4;
    float mFar;                             // +0x1d8
    uint8_t mUnknown1e0[0x40];
    ViewMatrix mLightMatrix;                // +0x220
    uint8_t mUnknown260[0x78];
    std::weak_ptr<ViewCamera> mCamera;      // +0x2d8
    uint8_t mUnknown2e8[0x19];
    bool mVisible;                          // +0x301
};

class GraphicsFrame {
public:
    virtual void unknown0(); virtual void unknown1(); virtual void unknown2(); virtual void unknown3(); virtual void unknown4();
    virtual void unknown5(); virtual void unknown6(); virtual void unknown7();
    virtual void accept(FrameVisitor& visitor);                 // vtable +0x40
    virtual void unknown9(); virtual void unknowna(); virtual void unknownb(); virtual void unknownc(); virtual void unknownd();
    virtual void unknowne(); virtual void unknownf(); virtual void unknown10();
    virtual void draw(nn::gfx::CommandBuffer* commands);        // vtable +0x88

    uint8_t mUnknown8[0x18];
    std::vector<std::shared_ptr<RenderView>> mViews;    // +0x20
    int mFrame;                     // +0x38
    SceneBlocks* mBlocks;           // +0x40
};

}  // namespace engine
