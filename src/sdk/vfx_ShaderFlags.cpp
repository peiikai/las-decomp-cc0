// nn::vfx: which parts a shader needs for an emitter, and the animations and fields that follow an emitter in the file. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/gfx.h"
#include "sdk/vfx.h"
namespace nn { namespace vfx { namespace detail {
struct ShaderFlags { void Initialize(EmitterResource* resource); u32 particle, field; };
inline void SetTable(ResTexturePattern* p) { for (int i = 0; static_cast<float>(i) < p->count; ++i) { p->table[i] = i; } p->tableCount = p->count; }
// 0x118b030 _ZN2nn3vfx6detail11ShaderFlags10InitializeEPNS1_15EmitterResourceE
void ShaderFlags::Initialize(EmitterResource* resource) {
    ResEmitter* e = const_cast<ResEmitter*>(resource->emitter); if (e->isWorldGravity) { particle |= 8; }
    switch (e->waveType) { case 0: particle |= 1; break; case 1: particle |= 2; break; case 2: particle |= 4; break; }
    if (e->textureSampler[0].patternType == 1) { particle |= 0x10; } if (e->textureSampler[0].patternType == 2) { particle |= 0x20; } if (e->textureSampler[0].patternType == 3) { particle |= 0x40; } if (e->textureSampler[0].patternType == 4) { SetTable(&e->texturePattern[0]); particle |= 0x80; }
    if (e->textureSampler[1].patternType == 1) { particle |= 0x100; } if (e->textureSampler[1].patternType == 2) { particle |= 0x200; } if (e->textureSampler[1].patternType == 3) { particle |= 0x400; } if (e->textureSampler[1].patternType == 4) { SetTable(&e->texturePattern[1]); particle |= 0x800; }
    if (e->textureSampler[2].patternType == 1) { particle |= 0x1000; } if (e->textureSampler[2].patternType == 2) { particle |= 0x2000; } if (e->textureSampler[2].patternType == 3) { particle |= 0x4000; } if (e->textureSampler[2].patternType == 4) { SetTable(&e->texturePattern[2]); particle |= 0x8000; }
    if (e->mirrorX) { particle |= 0x10000; } if (e->mirrorY) { particle |= 0x20000; } if (e->mirrorZ) { particle |= 0x40000; }
    if (e->textureSampler[0].isScroll) { particle |= 0x80000; } if (e->textureSampler[0].isRotate) { particle |= 0x100000; } if (e->textureSampler[1].isScroll) { particle |= 0x200000; } if (e->textureSampler[1].isRotate) { particle |= 0x400000; } if (e->textureSampler[2].isScroll) { particle |= 0x800000; } if (e->textureSampler[2].isRotate) { particle |= 0x1000000; }
    if (e->textureSampler[0].isScale) { particle |= 0x2000000; } if (e->textureSampler[1].isScale) { particle |= 0x4000000; } if (e->textureSampler[2].isScale) { particle |= 0x8000000; }
    if (e->p8b3) { particle |= 0x10000000; } if (e->rotationOrder == 1) { particle |= 0x40000000; } if (e->rotationOrder == 0) { particle |= 0x20000000; } if (e->p8b4) { field |= 1; }
    if (resource->fieldRandom != nullptr) { field |= 2; } if (resource->fieldRandomSimple != nullptr) { field |= 0x100; } if (resource->fieldAddPosition != nullptr) { field |= 4; } if (resource->fieldMagnet != nullptr) { field |= 8; } if (resource->fieldConvergence != nullptr) { field |= 0x10; }
    if (resource->fieldSpin != nullptr) { field |= 0x20; } if (resource->fieldCollision != nullptr) { field |= 0x40; } if (resource->fieldCurlNoise != nullptr) { field |= 0x80; }
    switch (e->followType) { case 0: field |= 0x200; break; case 1: field |= 0x800; break; case 2: field |= 0x400; break; }
}
template <class T> inline void SetPointer(T** out, void* p) { *out = static_cast<T*>(p); }
#define TAG(a, b, c, d) ((a) | (b) << 8 | (c) << 16 | (d) << 24)
// 0x118b4b0 _ZN2nn3vfx6detail15EmitterResource10ReadBlocksEPNS1_8ResBlockE
void EmitterResource::ReadBlocks(ResBlock* emitterBlock) {
    ResBlock* b = emitterBlock->first == 0xffffffff ? nullptr : reinterpret_cast<ResBlock*>(reinterpret_cast<char*>(emitterBlock) + emitterBlock->first);
    while (b != nullptr) {
        char* p = reinterpret_cast<char*>(b);
#define DATA(member) SetPointer(&member, p + b->data)
        switch (b->tag) {
        case TAG('C', 'A', 'D', 'P'): DATA(customActionData); break;
        case TAG('C', 'S', 'D', 'P'): DATA(customShaderData); customShaderSize = b->size - sizeof(ResBlock) - 8; break;
        case TAG('C', 'U', 'D', 'P'): DATA(p318); break;
        case TAG('E', 'P', '0', '1'): DATA(pluginData); pluginType = 1; break;
        case TAG('E', 'P', '0', '2'): DATA(pluginData); pluginType = 2; break;
        case TAG('E', 'P', '0', '3'): DATA(pluginData); pluginType = 3; break;
        case TAG('E', 'P', '0', '4'): DATA(pluginData); pluginType = 4; break;
        case TAG('F', 'R', 'N', 'D'): DATA(fieldRandom); hasField = true; break;
        case TAG('F', 'R', 'N', '1'): DATA(fieldRandomSimple); hasField = true; break;
        case TAG('F', 'M', 'A', 'G'): DATA(fieldMagnet); hasField = true; break;
        case TAG('F', 'S', 'P', 'N'): DATA(fieldSpin); hasField = true; break;
        case TAG('F', 'C', 'O', 'L'): DATA(fieldCollision); hasField = true; break;
        case TAG('F', 'C', 'O', 'V'): DATA(fieldConvergence); hasField = true; break;
        case TAG('F', 'P', 'A', 'D'): DATA(fieldAddPosition); hasField = true; break;
        case TAG('F', 'C', 'L', 'N'): DATA(fieldCurlNoise); hasField = true; break;
        case TAG('F', 'C', 'S', 'F'): DATA(fieldCustom); hasField = true; break;
        case TAG('E', 'A', 'E', 'S'): DATA(p290[0]); p1 = true; p2 = true; break;
        case TAG('E', 'A', 'E', 'R'): DATA(p290[1]); p1 = true; p2 = true; break;
        case TAG('E', 'A', 'E', 'T'): DATA(p290[2]); p1 = true; p2 = true; break;
        case TAG('E', 'A', 'A', '0'): DATA(p2c8[0]); p1 = true; break;
        case TAG('E', 'A', 'A', '1'): DATA(p2c8[1]); p1 = true; break;
        case TAG('E', 'A', 'O', 'V'): DATA(p2c8[2]); p1 = true; break;
        case TAG('E', 'A', 'D', 'V'): DATA(p2c8[3]); p1 = true; break;
        case TAG('E', 'A', 'S', 'L'): DATA(p2c8[4]); p1 = true; break;
        case TAG('E', 'A', 'S', 'S'): DATA(p2c8[5]); p1 = true; break;
        case TAG('E', 'A', 'G', 'V'): DATA(p2c8[6]); p1 = true; break;
        case TAG('E', 'A', 'C', '0'): DATA(p290[3]); p1 = true; break;
        case TAG('E', 'A', 'C', '1'): DATA(p290[4]); p1 = true; break;
        case TAG('E', 'A', 'T', 'R'): DATA(emissionAnimation); p1 = true; break;
        case TAG('E', 'A', 'P', 'L'): DATA(lifeAnimation); p1 = true; break;
        }
        b = b->next == 0xffffffff ? nullptr : reinterpret_cast<ResBlock*>(p + b->next);
    }
}
} } }
