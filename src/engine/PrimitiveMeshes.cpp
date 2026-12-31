// build: lto
// level: O3
// The meshes of the simple shapes.
#include <new>
#include "engine/PrimitiveRenderer.h"
#include "engine/PrimitiveShape.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// No address: always part of its callers, but only after they were optimized, so it is from another source than they are.
size_t PrimitiveMeshes::getMemorySize() { return 0x8c0; }

inline size_t alignUp(size_t value, size_t alignment) { return (value + alignment - 1) & -alignment; }

// 0x0feb000 _ZN6engine15PrimitiveMeshesC2Ev
USED PrimitiveMeshes::PrimitiveMeshes() noexcept {
    for (auto& shape : mShapes) shape = nullptr;
}

// Room for one shape in a buffer, with every part put at an aligned place.
inline size_t getShapeSize(int vertices, int indices, size_t alignment) {
    return (static_cast<size_t>(vertices) * 32 + alignment * 3) + (static_cast<size_t>(indices) * 4 + alignment);
}

// 0x0feb490 _ZN6engine15PrimitiveMeshes13getBufferSizeEm
USED size_t PrimitiveMeshes::getBufferSize(size_t alignment) {
    using namespace nn::gfx::util;
    size_t size = 0;
    {
        QuadShape shape(3, 3);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        QuadShape shape(5, 3);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        QuadShape shape(1, 2);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        CubeShape shape(3, 3);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        CubeShape shape(7, 3);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        CubeShape shape(1, 1);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        SphereShape shape(3, 3, 16, 8);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        SphereShape shape(7, 3, 16, 8);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        SphereShape shape(1, 1, 16, 8);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        SphereShape shape(3, 3, 8, 4);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        SphereShape shape(7, 3, 8, 4);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        SphereShape shape(1, 1, 8, 4);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    size += getShapeSize(2, 2, alignment);
    size += getShapeSize(1, 1, alignment);
    size += getShapeSize(3, 3, alignment);
    size += getShapeSize(3, 4, alignment);
    {
        CircleShape shape(3, 3, 32);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        CircleShape shape(7, 3, 32);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        CircleShape shape(1, 2, 32);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        CircleShape shape(3, 3, 16);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        CircleShape shape(7, 3, 16);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        CircleShape shape(1, 2, 16);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        QuadShape shape(5, 3);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        QuadShape shape(5, 3);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        ConeShape shape(3, 3, 10);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        ConeShape shape(7, 3, 10);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        ConeShape shape(1, 1, 10);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        PipeShape shape(3, 3, 10);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        PipeShape shape(7, 3, 10);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        PipeShape shape(1, 1, 10);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        CylinderShape shape(3, 3, 10);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        CylinderShape shape(7, 3, 10);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        CylinderShape shape(1, 1, 10);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        CapsuleShape shape(3, 3, 10);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        CapsuleShape shape(7, 3, 10);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    {
        CapsuleShape shape(1, 1, 10);
        size += getShapeSize(shape.getVertexCount(), shape.getIndexCount(), alignment);
    }
    size += getShapeSize(0, 0, alignment);
    return size;
}

template <class Shape> inline void initializeShape(nn::gfx::util::PrimitiveShape** out, Shape* made, FrameMemory* buffer, void** memory) {
    *out = made;
    *memory = static_cast<char*>(*memory) + sizeof(Shape);
    nn::gfx::util::PrimitiveShape* shape = *out;
    size_t vertexSize = shape->getVertexSize();
    size_t indexSize = shape->getIndexSize();
    void* vertices = buffer->take(vertexSize);
    void* indices = buffer->take(indexSize);
    shape->calculate(vertices, vertexSize, indices, indexSize);
}

inline size_t alignPlace(size_t value, size_t alignment) { return (value + (alignment - 1)) & -alignment; }

static const int cPartSizes[4] = {12, 16, 8, 12};
// Takes room for the corners. The parts are the same bits as those of the shapes.
inline bool PrimitiveMesh::initialize(FrameMemory* buffer, int vertices, int indices, int parts) {
    mMemory = buffer;
    mVertexCount = vertices;
    mIndexCount = indices;
    size_t alignment = buffer->mAlignment;
    size_t begin = buffer->mUsed;
    size_t end = begin;
    for (int i = 0; i < 4; i++) {
        if (parts & (1 << i)) end = alignPlace(end + vertices * cPartSizes[i], alignment);
    }
    end = alignPlace(end + indices * 4, alignment);
    void* data = buffer->take(end - begin);
    if (!data) return false;
    char* place = static_cast<char*>(data);
    void** members = reinterpret_cast<void**>(&mPositions);
    for (int i = 0; i < 4; i++) {
        char* begin = reinterpret_cast<char*>(alignPlace(reinterpret_cast<size_t>(place), alignment));
        members[i] = (parts & (1 << i)) == 0 ? nullptr : begin;
        place = (parts & (1 << i)) == 0 ? place : begin + mVertexCount * cPartSizes[i];
    }
    mIndices = reinterpret_cast<int*>(reinterpret_cast<char*>(alignPlace(reinterpret_cast<size_t>(place), alignment)));
    return true;
}

// 0x0fec0f0 _ZN6engine15PrimitiveMeshes14createTriangleEbPNS_11FrameMemoryEPNS_13PrimitiveMeshE
__attribute__((used, noinline)) bool PrimitiveMeshes::createTriangle(bool outline, FrameMemory* buffer, PrimitiveMesh* out) {
    if (!out->initialize(buffer, 3, outline ? 4 : 3, outline ? 1 : 0xf)) return false;
    if (out->mIndices) {
        static const int cIndices[] = {0, 2, 1};
        static const int cOutline[] = {0, 1, 2, 0};
        size_t size = outline ? sizeof cOutline : sizeof cIndices;
        memcpy(out->mIndices, outline ? cOutline : cIndices, size);
    }
    if (PrimitiveMesh::Position* positions = out->mPositions) {
        positions[0] = {0.0f, 1.0f, 0.0f};
        positions[1] = {1.0f, 1.0f, 0.0f};
        positions[2] = {0.0f, 0.0f, 0.0f};
    }
    if (outline) return true;
    if (out->mTexCoords) {
        const float texCoords[] = {0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f};
        memcpy(out->mTexCoords, texCoords, sizeof texCoords);
    }
    if (PrimitiveMesh::Position* normals = out->mNormals) {
        const float values[] = {0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f};
        memcpy(normals, values, sizeof values);
    }
    return true;
}

// 0x0fec2e0 _ZN6engine15PrimitiveMeshes11createPointEPNS_11FrameMemoryEPNS_13PrimitiveMeshE
__attribute__((used, noinline)) bool PrimitiveMeshes::createPoint(FrameMemory* buffer, PrimitiveMesh* out) {
    if (!out->initialize(buffer, 1, 1, 1)) return false;
    out->mIndices[0] = 0;
    if (out->mPositions) memset(out->mPositions, 0, sizeof(PrimitiveMesh::Position));
    return true;
}

// 0x0fec3a0 _ZN6engine15PrimitiveMeshes10createLineEPNS_11FrameMemoryEPNS_13PrimitiveMeshE
__attribute__((used, noinline)) bool PrimitiveMeshes::createLine(FrameMemory* buffer, PrimitiveMesh* out) {
    if (!out->initialize(buffer, 2, 2, 0xf)) return false;
    const int indices[] = {0, 1};
    memcpy(out->mIndices, indices, sizeof indices);
    if (out->mPositions) {
        const float positions[] = {0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f};
        memcpy(out->mPositions, positions, sizeof positions);
    }
    const float texCoords[] = {0.0f, 0.5f, 1.0f, 0.5f};
    memcpy(out->mTexCoords, texCoords, sizeof texCoords);
    return true;
}

// 0x0fec840 _ZN6engine15PrimitiveMeshes10createQuadEPPN2nn3gfx4util14PrimitiveShapeEiiPNS_11FrameMemoryEPPv
__attribute__((noinline)) void PrimitiveMeshes::createQuad(nn::gfx::util::PrimitiveShape** out, int parts, int topology, FrameMemory* buffer, void** memory) {
    initializeShape(out, new (*memory) nn::gfx::util::QuadShape(parts, topology), buffer, memory);
}

// 0x0fec920 _ZN6engine15PrimitiveMeshes10createCubeEPPN2nn3gfx4util14PrimitiveShapeEiiPNS_11FrameMemoryEPPv
__attribute__((noinline)) void PrimitiveMeshes::createCube(nn::gfx::util::PrimitiveShape** out, int parts, int topology, FrameMemory* buffer, void** memory) {
    initializeShape(out, new (*memory) nn::gfx::util::CubeShape(parts, topology), buffer, memory);
}

// 0x0feca00 _ZN6engine15PrimitiveMeshes12createSphereEPPN2nn3gfx4util14PrimitiveShapeEiiPNS_11FrameMemoryEPPvii
__attribute__((noinline)) void PrimitiveMeshes::createSphere(nn::gfx::util::PrimitiveShape** out, int parts, int topology, FrameMemory* buffer, void** memory, int slices, int stacks) {
    initializeShape(out, new (*memory) nn::gfx::util::SphereShape(parts, topology, slices, stacks), buffer, memory);
}

// 0x0fecaf0 _ZN6engine15PrimitiveMeshes12createCircleEPPN2nn3gfx4util14PrimitiveShapeEiiPNS_11FrameMemoryEPPvi
__attribute__((noinline)) void PrimitiveMeshes::createCircle(nn::gfx::util::PrimitiveShape** out, int parts, int topology, FrameMemory* buffer, void** memory, int slices) {
    initializeShape(out, new (*memory) nn::gfx::util::CircleShape(parts, topology, slices), buffer, memory);
}

// 0x0fecbe0 _ZN6engine15PrimitiveMeshes10createConeEPPN2nn3gfx4util14PrimitiveShapeEiiPNS_11FrameMemoryEPPv
__attribute__((noinline)) void PrimitiveMeshes::createCone(nn::gfx::util::PrimitiveShape** out, int parts, int topology, FrameMemory* buffer, void** memory) {
    initializeShape(out, new (*memory) nn::gfx::util::ConeShape(parts, topology, 10), buffer, memory);
}

// 0x0feccd0 _ZN6engine15PrimitiveMeshes10createPipeEPPN2nn3gfx4util14PrimitiveShapeEiiPNS_11FrameMemoryEPPv
__attribute__((noinline)) void PrimitiveMeshes::createPipe(nn::gfx::util::PrimitiveShape** out, int parts, int topology, FrameMemory* buffer, void** memory) {
    initializeShape(out, new (*memory) nn::gfx::util::PipeShape(parts, topology, 10), buffer, memory);
}

// 0x0fecdc0 _ZN6engine15PrimitiveMeshes14createCylinderEPPN2nn3gfx4util14PrimitiveShapeEiiPNS_11FrameMemoryEPPv
__attribute__((noinline)) void PrimitiveMeshes::createCylinder(nn::gfx::util::PrimitiveShape** out, int parts, int topology, FrameMemory* buffer, void** memory) {
    initializeShape(out, new (*memory) nn::gfx::util::CylinderShape(parts, topology, 10), buffer, memory);
}

// 0x0feceb0 _ZN6engine15PrimitiveMeshes13createCapsuleEPPN2nn3gfx4util14PrimitiveShapeEiiPNS_11FrameMemoryEPPv
__attribute__((noinline)) void PrimitiveMeshes::createCapsule(nn::gfx::util::PrimitiveShape** out, int parts, int topology, FrameMemory* buffer, void** memory) {
    initializeShape(out, new (*memory) nn::gfx::util::CapsuleShape(parts, topology, 10), buffer, memory);
}

// 0x0fec4c0 _ZN6engine15PrimitiveMeshes10initializeEPNS_11FrameMemoryEPPvm
USED void PrimitiveMeshes::initialize(FrameMemory* buffer, void** memory, size_t memorySize) {
    if (memorySize < getMemorySize()) return;
    createQuad(&mShapes[0], 3, 3, buffer, memory);
    createQuad(&mShapes[1], 5, 3, buffer, memory);
    createQuad(&mShapes[2], 1, 2, buffer, memory);
    createCube(&mShapes[3], 3, 3, buffer, memory);
    createCube(&mShapes[4], 7, 3, buffer, memory);
    createCube(&mShapes[5], 1, 1, buffer, memory);
    createSphere(&mShapes[6], 3, 3, buffer, memory, 16, 8);
    createSphere(&mShapes[7], 7, 3, buffer, memory, 16, 8);
    createSphere(&mShapes[8], 1, 1, buffer, memory, 16, 8);
    createSphere(&mShapes[9], 3, 3, buffer, memory, 8, 4);
    createSphere(&mShapes[10], 7, 3, buffer, memory, 8, 4);
    createSphere(&mShapes[11], 3, 1, buffer, memory, 8, 4);
    createCircle(&mShapes[16], 3, 3, buffer, memory, 32);
    createCircle(&mShapes[17], 7, 3, buffer, memory, 32);
    createCircle(&mShapes[18], 1, 2, buffer, memory, 32);
    createCircle(&mShapes[19], 3, 3, buffer, memory, 16);
    createCircle(&mShapes[20], 7, 3, buffer, memory, 16);
    createCircle(&mShapes[21], 1, 2, buffer, memory, 16);
    createQuad(&mShapes[22], 5, 3, buffer, memory);
    createQuad(&mShapes[23], 5, 3, buffer, memory);
    createCone(&mShapes[24], 3, 3, buffer, memory);
    createCone(&mShapes[25], 7, 3, buffer, memory);
    createCone(&mShapes[26], 1, 1, buffer, memory);
    createPipe(&mShapes[27], 3, 3, buffer, memory);
    createPipe(&mShapes[28], 7, 3, buffer, memory);
    createPipe(&mShapes[29], 1, 1, buffer, memory);
    createCylinder(&mShapes[30], 3, 3, buffer, memory);
    createCylinder(&mShapes[31], 7, 3, buffer, memory);
    createCylinder(&mShapes[32], 1, 1, buffer, memory);
    createCapsule(&mShapes[33], 3, 3, buffer, memory);
    createCapsule(&mShapes[34], 7, 3, buffer, memory);
    createCapsule(&mShapes[35], 1, 1, buffer, memory);
}

}  // namespace engine
