// nn::ui2d::Picture: making, copying, working out and drawing. A picture is one rectangle, or a body made of vertices (a rectangle with round corners, a disc). Table 0x1c85038. All names but the virtual ones are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/ui2d_Picture.h"
#include "sdk/ui2d_Material.h"
namespace nn { namespace gfx { namespace detail { class Shader { public: int GetInterfaceSlot(int stage, int kind, const char* name) const; }; } } }      // 0x1145cc0
namespace nn { namespace ui2d {
namespace vg { size_t GetAlignedSize(gfx::Device* device, int access, size_t size); }        // 0x1174910
const struct ResMaterial* GetMaterialBlock(const BuildResSet* resources, u16 index);         // 0x1151b10
const ResShape* GetShapeBlock(const BuildResSet* resources, u32 index);                      // 0x1151b30
// 0x116cbd0 _ZN2nn4ui2d7PictureC2EPNS0_11BuildResultEPNS_3gfx6DeviceEPKNS0_10ResPictureES9_RKNS0_11BuildArgSetE
Picture::Picture(BuildResult* result, gfx::Device* device, const ResPicture* block, const ResPicture* own, const BuildArgSet& args) : Pane(result, device, block, args) {
    shape = nullptr; shapeKind = 0;
    const ResPicture* source = own != nullptr && args.materialUsage == 0 ? own : block; int count = source->texCoordCount; if (count > 3) { count = 3; } const bool hasShape = source->hasShape;
    material = nullptr; memset(vertexColors, 0xff, sizeof(vertexColors));
    if (!hasShape && count > 0) { detail::TexCoordArray* list = reinterpret_cast<detail::TexCoordArray*>(reinterpret_cast<u8*>(this) + 0xf0); list->Initialize(); list->Reserve(count); }
    for (int i = 0; i < 4; ++i) { vertexColors[i] = source->vertexColors[i]; }
    u32 offset = sizeof(ResPicture); if (count != 0) { if (!hasShape && texCoords.capacity != 0) { texCoords.Copy(source + 1, count); } offset += count * sizeof(detail::TexCoordQuad); }
    if (hasShape) { BuildShape(result, device, source, args, *reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(source) + offset)); }
    const ResMaterial* resource = GetMaterialBlock(args.ownResources, block->material); const ResMaterial* ownResource = own != nullptr ? GetMaterialBlock(args.resources, own->material) : nullptr;
    void* memory = Layout::AllocateMemory(sizeof(Material)); material = memory != nullptr ? new (memory) Material(result, device, resource, ownResource, args) : nullptr;
    material->BuildCaptures(result, device, args); BuildProceduralShape(result, device);
}
inline void SetShape(ShapeInfo*& info, detail::TexCoordArray& texCoords, int kind) { if (info != nullptr) { texCoords.capacity = 4; info->kind = kind; } }
// 0x116cdc0 _ZN2nn4ui2d7Picture10BuildShapeEPNS0_11BuildResultEPNS_3gfx6DeviceEPKNS0_10ResPictureERKNS0_11BuildArgSetEj
void Picture::BuildShape(BuildResult* result, gfx::Device* device, const ResPicture* block, const BuildArgSet& args, u32 index) {
    const BuildResSet* resources = args.ownResources; if (args.resources != nullptr && args.resources->shapes != nullptr) { resources = args.resources; }
    const ResShape* resource = GetShapeBlock(resources, index);
    switch (resource->kind) {
    case 1: {
        float x, y; const float width = block->size.width, height = block->size.height;
        if (width > height) { const float aspect = __builtin_fabsf(width / height); y = __builtin_fabsf(static_cast<float>(resource->size) / height); x = y / aspect; }
        else { const float aspect = __builtin_fabsf(height / width); x = __builtin_fabsf(static_cast<float>(resource->size) / width); y = x / aspect; }
        GetShape() = Layout::NewObj<ShapeInfo>(); const int count = resource->count; void* p = Layout::AllocateMemory(sizeof(RoundRectShape)); GetShape()->shape = p != nullptr ? new (p) RoundRectShape(5, 3, x, y, count) : nullptr; break;
    }
    case 2: { GetShape() = Layout::NewObj<ShapeInfo>(); const int count = resource->size; void* p = Layout::AllocateMemory(sizeof(RoundShape)); GetShape()->shape = p != nullptr ? new (p) RoundShape(5, 3, count) : nullptr; break; }
    default: GetShape() = nullptr; return;
    }
    if (GetShape() == nullptr) { return; }
    texCoords.capacity = 4; GetShape()->kind = resource->kind; const size_t vertexSize = GetShape()->shape->GetVertexBufferSize(), indexSize = GetShape()->shape->GetIndexBufferSize();
    gfx::util::PrimitiveShape* shape = GetShape()->shape; void* vertices = Layout::AllocateMemory(vertexSize); shape->SetBuffers(vertices, vertexSize, Layout::AllocateMemory(indexSize), indexSize);
    if (result != nullptr) { result->memorySize += vg::GetAlignedSize(device, 4, vertexSize); result->memorySize += vg::GetAlignedSize(device, 8, indexSize); }
}
// 0x116d0f0 _ZN2nn4ui2d7Picture8CopyFromERKS1_PNS_3gfx6DeviceEPNS0_6LayoutEPKNS0_17RenderTargetStackE
void Picture::CopyFrom(const Picture& other, gfx::Device* device, Layout* layout, const RenderTargetStack* stack) {
    for (int i = 0; i < 4; ++i) { vertexColors[i] = other.vertexColors[i]; }
    if (other.texCoords.capacity <= 3) { const int count = other.texCoords.size; if (count != 0) { texCoords.Initialize(); texCoords.Reserve(count); texCoords.SetSize(count); for (int i = 0; i < count; ++i) { texCoords.SetCoord(i, other.texCoords.data[i]); } } }
    else { CopyShape(other); }
    Material::CopyArgs args; args.device = device; args.p8 = nullptr; args.layout = layout; args.stack = stack;
    const Material* source = other.material; void* p = Layout::AllocateMemory(sizeof(Material)); material = p != nullptr ? new (p) Material(*source, args) : nullptr; GetExtensionData(6);
    if (ProceduralShapeSlots* slots = reinterpret_cast<ProceduralShapeSlots*>(FindExtension(0x12))) { slots->slot = static_cast<const gfx::detail::Shader*>(GetMaterial()->shader->GetPixelShader(GetMaterial()->shaderVariation))->GetInterfaceSlot(4, 3, "uProceduralShape"); }
}
// 0x116d270 _ZN2nn4ui2d7Picture9CopyShapeERKS1_
void Picture::CopyShape(const Picture& other) {
    const ShapeInfo* source = reinterpret_cast<const ShapeInfo*>(other.texCoords.data);
    switch (source->kind) {
    case 1: { GetShape() = Layout::NewObj<ShapeInfo>(); void* p = Layout::AllocateMemory(sizeof(RoundRectShape)); RoundRectShape* shape = p != nullptr ? new (p) RoundRectShape(5, 3, 0.0f, 0.0f, 1) : nullptr; shape->Copy(static_cast<const RoundRectShape*>(source->shape)); GetShape()->shape = shape; break; }
    case 2: { GetShape() = Layout::NewObj<ShapeInfo>(); const gfx::util::PrimitiveShape* from = source->shape; const int count = from->GetVertexCount(); void* p = Layout::AllocateMemory(sizeof(RoundShape)); RoundShape* shape = p != nullptr ? new (p) RoundShape(5, 3, count - 1) : nullptr; shape->Copy(from); GetShape()->shape = shape; break; }
    default: GetShape() = nullptr; return;
    }
    if (GetShape() != nullptr) { texCoords.capacity = 4; GetShape()->kind = source->kind; }
}
inline bool HasColor(const util::Unorm8x4* colors) { for (int i = 0; i < 4; ++i) { for (int k = 0; k < 4; ++k) { if (colors[i].v[k] != 0xff) { return true; } } } return false; }
// 0x116daf0 _ZN2nn4ui2d7Picture9CalculateERNS0_8DrawInfoERNS0_16CalculateContextEb
void Picture::Calculate(DrawInfo& info, CalculateContext& context, bool force) {
    Pane::Calculate(info, context, force); if (material == nullptr) { drawn = 0; return; }
    LoadMatrix(info); if (SkipIfHidden()) { return; } material->Allocate(info); material->SetUpBlend(info);
    const u32 kinds = extensions;
    if (kinds & 1 << 0x12) {
        const ResProceduralShape* shape = reinterpret_cast<const ResProceduralShape*>(GetExtensionData(6)); ProceduralShapeSlots* slots = reinterpret_cast<ProceduralShapeSlots*>(FindExtension(0x12));
        if (slots != nullptr) {
            const size_t alignment = info.graphics->constantBufferAlignment; slots->constantsOffset = info.constants->Allocate(sizeof(ProceduralShapeConstants), alignment);
            if (shape->hasOuterShadow) { slots->shadowVertexOffset = info.constants->Allocate(sizeof(MaterialConstants), alignment); slots->shadowConstantsOffset = info.constants->Allocate(sizeof(ProceduralShapeConstants), alignment); }
        }
    }
    if (material->GetConstants(info) == nullptr || material->GetConstants2(info) == nullptr) { return; }
    if (texCoords.capacity <= 3) {
        if (material->usesVertexColor || HasColor(vertexColors) || globalAlpha != 0xff) {
            material->SetUp(info, globalAlpha, 0, true, globalMatrix, size, GetExtUserDataArray(), GetExtUserDataCount()); MaterialConstants* constants = material->GetConstants(info);
            for (int i = 0; i < 4; ++i) { for (int k = 0; k < 4; ++k) { constants->vertexColors[i][k] = vertexColors[i].v[k]; } }
        } else { material->SetUp(info, 0xff, 1, true, globalMatrix, size, GetExtUserDataArray(), GetExtUserDataCount()); }
        if (extensions & 3) {
            const PaneScale* scale = reinterpret_cast<const PaneScale*>(GetExtensionData(0)); if (scale == nullptr) { scale = reinterpret_cast<const PaneScale*>(GetExtensionData(1)); }
            util::Float2 position = GetVtxPos(); Size drawn = size; position.x += scale->x * drawn.width; position.y -= scale->y * drawn.height; drawn.width *= scale->width; drawn.height *= scale->height;
            DrawQuad(info, material->GetConstants(info), position, drawn, texCoords.size, texCoords.data);
        } else { MaterialConstants* constants = material->GetConstants(info); const util::Float2 position = GetVtxPos(); DrawQuad(info, constants, position, size, texCoords.size, texCoords.data); }
    } else {
        material->SetUp(info, globalAlpha, 2, true, globalMatrix, size, GetExtUserDataArray(), GetExtUserDataCount()); AllocateShape(info);
        MaterialConstants* constants = material->GetConstants(info); constants->quad[0] = size.width * 0.5f; constants->quad[1] = size.height * 0.5f; constants->quad[2] = 0.0f; constants->quad[3] = 0.0f; info.CopyView(constants->view);
    }
    if (HasExtension(0x11)) { SetUpProjections(info); }
    if (kinds & 1 << 0x12) { SetUpProceduralShape(info); }
    if (info.drawCallback != nullptr) { info.drawCallback(info, this, info.drawUser); }
}
// 0x116e0e0 _ZN2nn4ui2d7Picture13AllocateShapeERNS0_8DrawInfoE
void Picture::AllocateShape(DrawInfo& info) {
    const size_t vertexAlignment = info.graphics->vertexBufferAlignment, indexAlignment = info.graphics->indexBufferAlignment; ShapeInfo*& shape = reinterpret_cast<ShapeInfo*&>(texCoords.data); size_t offset;
    { ConstantBuffer* memory = info.constants; offset = memory->AllocateFromEnd((shape->shape->GetVertexBufferSize() + vertexAlignment - 1) & ~(vertexAlignment - 1)); shape->vertexOffset = offset; }
    if (info.constants->mapped != nullptr) { void* to = info.constants->mapped + offset; const void* from = shape->shape->GetVertexBuffer(); ::memcpy(to, from, shape->shape->GetVertexBufferSize()); }
    { ConstantBuffer* memory = info.constants; offset = memory->AllocateFromEnd((shape->shape->GetIndexBufferSize() + indexAlignment - 1) & ~(indexAlignment - 1)); shape->indexOffset = offset; }
    if (info.constants->mapped != nullptr) { void* to = info.constants->mapped + offset; const void* from = shape->shape->GetIndexBuffer(); ::memcpy(to, from, shape->shape->GetIndexBufferSize()); }
}
struct GpuAddressData { u64 address, p8; };
// 0x116efc0 _ZN2nn4ui2d7Picture8DrawSelfERNS0_8DrawInfoERNS_3gfx13CommandBufferE
void Picture::DrawSelf(DrawInfo& info, gfx::CommandBuffer& commands) {
    if (material == nullptr || info.constants->countsOnly) { return; }
    material->Load(info, commands); const ProceduralShapeSlots* slots = nullptr; if (HasExtension(0x12)) { slots = reinterpret_cast<const ProceduralShapeSlots*>(FindExtension(0x12)); }
    if (texCoords.capacity <= 3) {
        LoadVertices(commands, info, material);
        if (slots != nullptr) {
            if (!HasExtension(0x11)) { const ResProceduralShape* shape = reinterpret_cast<const ResProceduralShape*>(GetExtensionData(6)); if (shape->hasOuterShadow && shape->outerShadowColor[3] > 0.0f) { DrawOuterShadow(info, commands, shape, slots); } }
            GpuAddressData a; reinterpret_cast<GpuAddress&>(a) = info.constants->addresses[info.constants->current]; a.address += slots->constantsOffset; if (slots->slot >= 0) { commands.SetConstantBuffer(slots->slot, 4, &a, sizeof(ProceduralShapeConstants)); }
        }
        if (HasExtension(0x11)) { LoadCaptureState(commands, info); }
        DrawQuads(commands, info);
    } else {
        if (info.RecordShader(material->shader, material->shaderVariation)) { material->LoadShader(commands); }
        const ShapeInfo* const& shape = reinterpret_cast<const ShapeInfo* const&>(texCoords.data);
        GpuAddress a; a = info.constants->addresses[info.constants->current]; a.Offset(shape->vertexOffset); { const long stride = shape->shape->GetStride(); commands.SetVertexBuffer(0, &a, stride, shape->shape->GetVertexBufferSize()); }
        info.stateLoaded = 1; material->LoadE(commands, info); if (HasExtension(0x11)) { LoadCaptureState(commands, info); }
        a = info.constants->addresses[info.constants->current]; a.Offset(shape->indexOffset); { const int format = shape->shape->GetIndexFormat(); commands.DrawIndexed(3, format, &a, shape->shape->GetIndexCount(), 0); }
    }
}
} }  // namespace nn::ui2d
