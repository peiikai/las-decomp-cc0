#pragma once
// Blending of the key shapes of a model. Names are guesses.
#include <cstdint>
#include <memory>
#include <mutex>
#include <vector>
#include "engine/GraphicsResources.h"
#include "engine/ResDic.h"

namespace engine {
using nn::util::ResDic;
struct Attribute {                                      // 0x10
    const char* mName;
    int mFormat;                                        // 0x08
    uint16_t mOffset;                                   // 0x0c
    uint8_t mBuffer;                                    // 0x0e
};
struct BufferLayout { int mStride; int mDivisor; uint64_t mReserved; };             // 0x10
struct VertexBuffer : nn::gfx::Buffer { void invalidateMappedRange(ptrdiff_t offset, size_t size) const noexcept; };            // 0x113e590
struct VertexRes {
    int findAttribute(const char* name) const {
        if (__builtin_expect(mNames != nullptr, 1)) return mNames->find(name);
        return -1;
    }
    char _0[8];
    const Attribute* mAttributes;                       // 0x08
    const ResDic* mNames;                               // 0x10
    char _18[0x10];
    const VertexBuffer* const* mBuffers;                // 0x28
    char _30[8];
    const BufferLayout* mLayouts;                       // 0x38
};
struct ShapeRes { char _0[0x10]; const VertexRes* mVertex; };                       // 0x10
struct ShapeObj {                                       // 0x70
    const VertexBuffer* getOwnBuffer(int buffer, int frame) const;                  // 0x1132970
    const VertexBuffer* getBuffer(int buffer) const {
        if (mFlags & 4) return getOwnBuffer(buffer, Graphics::instance().mResources->mFrame);
        return mRes->mVertex->mBuffers[buffer];
    }
    const Attribute* findAttribute(const char* name) const {
        int index = mRes->mVertex->findAttribute(name);
        if (index == -1) return nullptr;
        return &mRes->mVertex->mAttributes[index];
    }
    bool isUsed(int key) const { return mUsedKeys[key >> 5] & 1 << (key & 31); }
    const ShapeRes* mRes;
    uint8_t mFlags;                                     // 0x08
    char _9[0x1f];
    const float* mWeights;                              // 0x28
    const uint32_t* mUsedKeys;                          // 0x30
    char _38[0x38];
};
inline bool isFloat(int format) {                       // three or four floats
    switch (format) {
        case 0x1805: case 0x1905: return true;
        default: return false;
    }
}
struct Model { char _0[0x40]; ShapeObj* mShapes; };     // 0x40
struct FrameBuffers {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual const VertexBuffer* get(int index) const;
};
struct Position { float x, y, z; };
struct Position4 { float x, y, z, w; };
class KeyShapes {
public:
    void update();
    void updateShapes();
public:
    struct Shape {                                      // 0x88
        int mIndex;
        uint32_t mVertexCount;                          // 0x04
        int mKeyCount;                                  // 0x08
        int mSize;                                      // 0x0c
        char _10[0x40];
        std::vector<std::shared_ptr<FrameBuffers>> mVertices;           // 0x50
        std::shared_ptr<FrameBuffers> mWeights;         // 0x68
        char _78[0x10];
        void writeWeights(const float* weights) const;      // to the buffer of this frame
    };
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual Model* getModel();
    char _8[0x28];
    std::vector<Shape> mShapes;                         // 0x30
    char _48[0x28];
    std::mutex mMutex;                                  // 0x70
};
}  // namespace engine
