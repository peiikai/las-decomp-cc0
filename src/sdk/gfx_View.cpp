// nn::gfx: views of textures and the builder for textures that are described step by step. Names after nn::gfx as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/gfx_State.h"
namespace nn { namespace gfx { namespace detail {
struct TextureViewInfoData { u8 dimension, depthStencilMode; int format; u8 channels[4]; u32 pc; u16 mipLevel, mipCount; u32 p14[3]; int arrayStart, arrayLength; u64 p28; const TextureData* texture; };       // 0, 1, 4, 8, 0x10, 0x12, 0x20, 0x24, 0x30
struct TargetViewInfoData { u8 dimension; u16 mipLevel; int format, arrayStart, arrayLength; u64 p10; const TextureData* texture; };        // 0, 2, 4, 8, 0xc, 0x18
struct DepthStencilViewInfoData { u8 dimension; u16 mipLevel; u32 p4; int arrayStart, arrayLength; u64 p10; const TextureData* texture; };
void SetTextureViewFormat(NVNtextureView* view, int format, const NVNtexture* texture);        // 0x1148600
namespace { const int g_Swizzles[6] = { 0, 1, 2, 3, 4, 5 }; inline void Begin(TextureViewData* self, const TextureData* texture) { self->texture = texture->texture; self->view = &self->storage; nvnTextureViewSetDefaults(self->view); } inline void End(TextureViewData* self) { self->isShared = false; self->state = 1; } }
// 0x1147970 _ZN2nn3gfx6detail21InitializeTextureViewEPNS1_15TextureViewDataEPNS1_10DeviceDataERKNS1_19TextureViewInfoDataE
void InitializeTextureView(TextureViewData* self, DeviceData*, const TextureViewInfoData& info) {
    Begin(self, info.texture); nvnTextureViewSetLevels(self->view, info.mipLevel, info.mipCount); if (info.dimension != 2) { nvnTextureViewSetLayers(self->view, info.arrayStart, info.arrayLength); }
    SetTextureViewFormat(self->view, GetTextureFormat(info.format), self->texture); nvnTextureViewSetSwizzle(self->view, g_Swizzles[info.channels[0]], g_Swizzles[info.channels[1]], g_Swizzles[info.channels[2]], g_Swizzles[info.channels[3]]);
    nvnTextureViewSetDepthStencilMode(self->view, info.depthStencilMode != 0); nvnTextureViewSetTarget(self->view, GetTextureTarget(info.dimension)); End(self);
}
// 0x1147af0 _ZN2nn3gfx6detail25InitializeColorTargetViewEPNS1_15TextureViewDataEPNS1_10DeviceDataERKNS1_18TargetViewInfoDataE
void InitializeColorTargetView(TextureViewData* self, DeviceData*, const TargetViewInfoData& info) {
    Begin(self, info.texture); nvnTextureViewSetLevels(self->view, info.mipLevel, 1); nvnTextureViewSetLayers(self->view, info.arrayStart, info.arrayLength); nvnTextureViewSetFormat(self->view, GetTextureFormat(info.format)); nvnTextureViewSetTarget(self->view, GetTextureTarget(info.dimension)); End(self);
}
// 0x1147c10 _ZN2nn3gfx6detail26InitializeDepthStencilViewEPNS1_15TextureViewDataEPNS1_10DeviceDataERKNS1_24DepthStencilViewInfoDataE
void InitializeDepthStencilView(TextureViewData* self, DeviceData*, const DepthStencilViewInfoData& info) {
    Begin(self, info.texture); nvnTextureViewSetLevels(self->view, info.mipLevel, 1); nvnTextureViewSetLayers(self->view, info.arrayStart, info.arrayLength); nvnTextureViewSetTarget(self->view, GetTextureTarget(info.dimension)); End(self);
}
// A texture description that hands every change to the driver's builder at once.
class TextureBuilder {
public:
    void SetDefault(); void SetFormat(int format); void SetAccess(u32 access); void SetWidth(int width);
private:
    enum { Dimension_1d, Dimension_2d, Dimension_3d }; enum { Storage_Linear = 1, Access_Compressible = 0x180 };
    NVNtextureBuilder* Builder() { return reinterpret_cast<NVNtextureBuilder*>(storage); }
    void UpdateTarget() { nvnTextureBuilderSetTarget(Builder(), GetTextureTarget(GetImageDimension(storageDimension, arrayLength > 1, sampleCount > 1))); }
    void UpdateHeight() { nvnTextureBuilderSetHeight(Builder(), storageDimension == 1 && arrayLength > 1 ? arrayLength : height); }
    void UpdateDepth() { nvnTextureBuilderSetDepth(Builder(), storageDimension == 2 && arrayLength > 1 ? arrayLength : depth); }
    void UpdateFlags() {
        const u32 compress = access & Access_Compressible; int flags = compress == 0 || imageStorage == Storage_Linear ? 4 : 0xc; flags |= access >> 10 & 1;
        if (imageStorage == Storage_Linear) { const size_t alignment = compress == 0 ? 0x20 : 0x80; flags |= compress == 0 ? 0x10 : 0x40; nvnTextureBuilderSetStride(Builder(), util::AlignUp(GetRowPitch(width, format >> 8), alignment)); }
        nvnTextureBuilderSetFlags(Builder(), flags);
    }
    void SetStorageDimension(int value) { storageDimension = value; UpdateTarget(); UpdateHeight(); UpdateDepth(); }
    void SetImageStorage(int value) { imageStorage = value; UpdateFlags(); } void SetHeight(int value) { height = value; UpdateHeight(); } void SetDepth(int value) { depth = value; UpdateDepth(); }
    void SetMipCount(int value) { nvnTextureBuilderSetLevels(Builder(), value); } void SetArrayLength(int value) { arrayLength = value; UpdateTarget(); UpdateHeight(); UpdateDepth(); } void SetSampleCount(int value) { sampleCount = value; UpdateTarget(); }
    u8 storage[0x80]; u8 storageDimension; u16 sampleCount, imageStorage, p86; u32 arrayLength; u32 access; int format, width, height, depth;       // 0x80, 0x82, 0x84, 0x88, 0x8c, 0x90, 0x94, 0x98, 0x9c
};
// 0x1147d10 _ZN2nn3gfx6detail14TextureBuilder10SetDefaultEv
void TextureBuilder::SetDefault() { nvnTextureBuilderSetDefaults(Builder()); SetStorageDimension(Dimension_3d); SetFormat(0); SetAccess(0); SetImageStorage(0); SetWidth(1); SetHeight(1); SetDepth(1); SetMipCount(1); SetArrayLength(0); SetSampleCount(1); }
// 0x11480f0 _ZN2nn3gfx6detail14TextureBuilder9SetFormatEi
void TextureBuilder::SetFormat(int value) { format = value; nvnTextureBuilderSetFormat(Builder(), GetTextureFormat(value)); UpdateFlags(); }
// 0x11481d0 _ZN2nn3gfx6detail14TextureBuilder9SetAccessEj
void TextureBuilder::SetAccess(u32 value) { access = value; UpdateFlags(); }
// 0x1148290 _ZN2nn3gfx6detail14TextureBuilder8SetWidthEi
void TextureBuilder::SetWidth(int value) { width = value; nvnTextureBuilderSetWidth(Builder(), value); UpdateFlags(); }
} } }
