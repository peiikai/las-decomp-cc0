#pragma once
// Vertices of the quad that covers a screen. All names are ours.
#include "engine/UniformBlock.h"

namespace nn { namespace gfx {
struct VertexAttributeStateInfo {       // size 0x28
    void setDefault() noexcept;         // 0x113e0e0
    union {
        uint64_t mData[5];
        struct {
            uint8_t mUnknown0[2];
            int mUnknown2 __attribute__((packed));
            uint8_t mUnknown6[2];
            int mOffset, mFormat;
            const char* mName;
        };
        struct { uint8_t mUnknown0b[4]; short mBuffer; };        // +0x04: number of the buffer
    };
};
struct VertexBufferStateInfo {
    void setDefault() noexcept;         // 0x113e100
    union {
        uint64_t mData[2];
        int mStride;
    };
};
struct VertexStateInfo {
    void setDefault() noexcept;         // 0x113e110
    union {
        uint64_t mData[6];
        struct {
            uint16_t mAttributeCount, mBufferCount;
            const VertexAttributeStateInfo* mAttributes;
            const VertexBufferStateInfo* mBuffers;
        };
    };
};
struct VertexState {                    // size 0x20
    VertexState() noexcept;             // 0x1146900
    ~VertexState() noexcept;            // 0x1146910
    static size_t getRequiredMemorySize(const VertexStateInfo& info) noexcept;      // 0x1146890
    void setMemory(void* memory, size_t size) noexcept;     // 0x1146920
    void* getMemory() noexcept;         // 0x1146930
    void initialize(void* device, const VertexStateInfo& info, const void* shader) noexcept;   // 0x1146940
    void finalize(void* device) noexcept;   // 0x1146c80
    uint64_t mData[4];
};
}}  // namespace nn::gfx

namespace engine {

// The layout of the vertices of a screen quad.
class QuadVertexState {     // name is ours
public:
    QuadVertexState() noexcept : mInitialized(false) {}
    ~QuadVertexState();         // 0x10799a0
    void initialize();          // 0x1079ad0
    void finalize();
    nn::gfx::VertexState mState;
    bool mInitialized;      // +0x20
};

struct VertexBuffer : GpuBuffer {       // vtable 0x1c4b908
    ~VertexBuffer() { finalize(); }
    void finalize() {}
};
struct IndexBuffer : GpuBuffer {        // vtable 0x1c4b938
    ~IndexBuffer() { finalize(); }
    void finalize() {}
};

struct QuadBuffers {
    void initialize();          // 0x1079dc0
    GpuPtr<VertexBuffer> mVertices;
    GpuPtr<IndexBuffer> mIndices;
};

}  // namespace engine
