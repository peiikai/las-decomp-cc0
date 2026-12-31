#pragma once
// The shape builders of the SDK (nn::gfx::util). The names of the classes and functions are ours.
#include <stddef.h>
#include <stdint.h>

namespace nn { namespace gfx { namespace util {
class PrimitiveShape {          // size 0x40
public:
    virtual ~PrimitiveShape();                  // 0x1148ae0
    void* getIndices() const;                   // 0x1148b00
    void* getVertices() const;                  // 0x1148b10
    size_t getStride() const;                   // 0x1148b20
    size_t getVertexSize() const;               // 0x1148b50
    size_t getIndexSize() const;                // 0x1148b60
    int getTopology() const;                    // 0x1148b70
    int getIndexFormat() const;                 // 0x1148b90
    int getVertexCount() const;                 // 0x1148ba0
    int getIndexCount() const;                  // 0x1148bb0
    void calculate(void* vertices, size_t vertexSize, void* indices, size_t indexSize);     // 0x1148bc0
    uint64_t mUnknown8[7];
};
// The destructors do nothing, and the linker made them one function.
class CubeShape : public PrimitiveShape {
public:
    CubeShape(int parts, int topology);                          // 0x1149980
    ~CubeShape();                                                // 0x1148ae0
};
class QuadShape : public PrimitiveShape {
public:
    QuadShape(int parts, int topology);                          // 0x114a6a0
    ~QuadShape();                                                // 0x1148ae0
};
class SphereShape : public PrimitiveShape {
public:
    SphereShape(int parts, int topology, int slices, int stacks); // 0x1148c40
    ~SphereShape();                                              // 0x1148ae0
    int mSlices, mStacks;
};
class CircleShape : public PrimitiveShape {
public:
    CircleShape(int parts, int topology, int slices);            // 0x11495c0
    ~CircleShape();                                              // 0x1148ae0
    int mSlices;
};
class ConeShape : public PrimitiveShape {
public:
    ConeShape(int parts, int topology, int slices);              // 0x114a9a0
    ~ConeShape();                                                // 0x1148ae0
    int mSlices;
};
class PipeShape : public PrimitiveShape {
public:
    PipeShape(int parts, int topology, int slices);              // 0x114b180
    ~PipeShape();                                                // 0x1148ae0
    int mSlices;
};
class CylinderShape : public PrimitiveShape {
public:
    CylinderShape(int parts, int topology, int slices);          // 0x114b610
    ~CylinderShape();                                            // 0x1148ae0
    int mSlices;
};
class CapsuleShape : public PrimitiveShape {
public:
    CapsuleShape(int parts, int topology, int slices);           // 0x114c210
    ~CapsuleShape();                                             // 0x1148ae0
    int mSlices;
};
}}}
