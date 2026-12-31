// nn::gfx::util::PrimitiveShape as other libraries see it: the small functions are calls there. Member and method names are guesses.
#pragma once
#include "sdk/base.h"
namespace nn { namespace gfx { namespace util {
enum PrimitiveShapeFormat { PrimitiveShapeFormat_Pos = 1, PrimitiveShapeFormat_Normal = 2, PrimitiveShapeFormat_Uv = 4 };
class PrimitiveShape {
public:
    PrimitiveShape(int format, int topology);                              // 0x1148ab0
    virtual ~PrimitiveShape();                                             // 0x1148ae0
    virtual void Calculate(void* vertexBuffer, size_t vertexSize, void* indexBuffer, size_t indexSize) = 0;
    void* GetIndexBuffer() const; void* GetVertexBuffer() const;           // 0x1148b00, 0x1148b10
    size_t GetStride() const;                                              // 0x1148b20
    size_t GetVertexBufferSize() const; size_t GetIndexBufferSize() const; // 0x1148b50, 0x1148b60
    int GetFormat() const; int GetIndexFormat() const;                     // 0x1148b80, 0x1148b90
    int GetVertexCount() const; int GetIndexCount() const;                 // 0x1148ba0, 0x1148bb0
    void SetVertexBuffer(void* p); void SetIndexBuffer(void* p);           // 0x1148bd0, 0x1148be0
    void SetBuffers(void* vertices, size_t vertexSize, void* indices, size_t indexSize);       // 0x1148bc0: calls Calculate
    void SetVertexBufferSize(size_t size); void SetIndexBufferSize(size_t size);         // 0x1148bf0, 0x1148c00
    void SetVertexCount(int count); void SetIndexCount(int count);         // 0x1148c10, 0x1148c20
private:
    void* indexBuffer; void* vertexBuffer; int format, indexFormat, topology, vertexCount, indexCount; size_t vertexBufferSize, indexBufferSize;       // 8, 0x10, 0x18, 0x1c, 0x20, 0x24, 0x28, 0x30, 0x38
};
} } }  // namespace nn::gfx::util
