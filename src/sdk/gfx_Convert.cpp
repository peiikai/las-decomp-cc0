// nn::gfx: conversions from the library's enumerations to those of the driver. Names after nn::gfx as far as known, others are guesses.
// level: O3 no-exceptions
// flags: -g
#include <algorithm>
#include "sdk/gfx_State.h"
namespace nn {
namespace detail { [[noreturn]] void UnexpectedDefaultImpl(const char* function, const char* file, int line); }
#define NN_UNEXPECTED_DEFAULT ::nn::detail::UnexpectedDefaultImpl("", "", 0)
namespace gfx { namespace detail {
namespace {
// Pairs of a format of the library and one of the driver, in ascending order.
struct FormatPair { int format, driverFormat; };
FormatPair g_TextureFormats[98] = { { 0x201, 0x1 }, { 0x202, 0x2 }, { 0x203, 0x3 }, { 0x204, 0x4 }, { 0x301, 0x39 }, { 0x501, 0x3b }, { 0x601, 0x98 }, { 0x701, 0x3c }, { 0x801, 0x95 }, { 0x901, 0xd }, { 0x902, 0xe }, { 0x903, 0xf }, { 0x904, 0x10 }, { 0xa01, 0x6 }, { 0xa02, 0x7 }, { 0xa03, 0x8 }, { 0xa04, 0x9 }, { 0xa05, 0x5 }, { 0xa07, 0x32 }, { 0xb01, 0x25 }, { 0xb02, 0x26 }, { 0xb03, 0x27 }, { 0xb04, 0x28 }, { 0xb06, 0x38 }, { 0xc01, 0x9a }, { 0xc06, 0x9c }, { 0xd05, 0x40 }, { 0xe01, 0x3d }, { 0xe03, 0x3e }, { 0xf05, 0x3f }, { 0x1201, 0x12 }, { 0x1202, 0x13 }, { 0x1203, 0x14 }, { 0x1204, 0x15 }, { 0x1205, 0x11 }, { 0x1307, 0x35 }, { 0x1403, 0xb }, { 0x1404, 0xc }, { 0x1405, 0xa }, { 0x1407, 0x34 }, { 0x1501, 0x2a }, { 0x1502, 0x2b }, { 0x1503, 0x2c }, { 0x1504, 0x2d }, { 0x1505, 0x29 }, { 0x1607, 0x36 }, { 0x1703, 0x17 }, { 0x1704, 0x18 }, { 0x1705, 0x16 }, { 0x1803, 0x23 }, { 0x1804, 0x24 }, { 0x1805, 0x22 }, { 0x1903, 0x2f }, { 0x1904, 0x30 }, { 0x1905, 0x2e }, { 0x1a01, 0x42 }, { 0x1a06, 0x46 }, { 0x1b01, 0x43 }, { 0x1b06, 0x47 }, { 0x1c01, 0x44 }, { 0x1c06, 0x48 }, { 0x1d01, 0x49 }, { 0x1d02, 0x4a }, { 0x1e01, 0x4b }, { 0x1e02, 0x4c }, { 0x1f05, 0x4f }, { 0x1f0a, 0x50 }, { 0x2001, 0x4d }, { 0x2006, 0x4e }, { 0x2d01, 0x79 }, { 0x2d06, 0x87 }, { 0x2e01, 0x7a }, { 0x2e06, 0x88 }, { 0x2f01, 0x7b }, { 0x2f06, 0x89 }, { 0x3001, 0x7c }, { 0x3006, 0x8a }, { 0x3101, 0x7d }, { 0x3106, 0x8b }, { 0x3201, 0x7e }, { 0x3206, 0x8c }, { 0x3301, 0x7f }, { 0x3306, 0x8d }, { 0x3401, 0x80 }, { 0x3406, 0x8e }, { 0x3501, 0x81 }, { 0x3506, 0x8f }, { 0x3601, 0x82 }, { 0x3606, 0x90 }, { 0x3701, 0x83 }, { 0x3706, 0x91 }, { 0x3801, 0x84 }, { 0x3806, 0x92 }, { 0x3901, 0x85 }, { 0x3906, 0x93 }, { 0x3a01, 0x86 }, { 0x3a06, 0x94 }, { 0x3b01, 0x97 } };
const FormatPair g_AttributeFormats[56] = { { 0x101, 0x0 }, { 0x201, 0x1 }, { 0x202, 0x2 }, { 0x203, 0x3 }, { 0x204, 0x4 }, { 0x208, 0x51 }, { 0x209, 0x52 }, { 0x901, 0xd }, { 0x902, 0xe }, { 0x903, 0xf }, { 0x904, 0x10 }, { 0x908, 0x57 }, { 0x909, 0x58 }, { 0xa01, 0x6 }, { 0xa02, 0x7 }, { 0xa03, 0x8 }, { 0xa04, 0x9 }, { 0xa05, 0x5 }, { 0xa08, 0x53 }, { 0xa09, 0x54 }, { 0xb01, 0x25 }, { 0xb02, 0x26 }, { 0xb03, 0x27 }, { 0xb04, 0x28 }, { 0xb08, 0x63 }, { 0xb09, 0x64 }, { 0xe01, 0x3d }, { 0xe02, 0x69 }, { 0xe03, 0x3e }, { 0xe04, 0x6a }, { 0x1201, 0x12 }, { 0x1202, 0x13 }, { 0x1203, 0x14 }, { 0x1204, 0x15 }, { 0x1205, 0x11 }, { 0x1208, 0x59 }, { 0x1209, 0x5a }, { 0x1403, 0xb }, { 0x1404, 0xc }, { 0x1405, 0xa }, { 0x1501, 0x2a }, { 0x1502, 0x2b }, { 0x1503, 0x2c }, { 0x1504, 0x2d }, { 0x1505, 0x29 }, { 0x1508, 0x65 }, { 0x1509, 0x66 }, { 0x1703, 0x17 }, { 0x1704, 0x18 }, { 0x1705, 0x16 }, { 0x1803, 0x23 }, { 0x1804, 0x24 }, { 0x1805, 0x22 }, { 0x1903, 0x2f }, { 0x1904, 0x30 }, { 0x1905, 0x2e } };
const int g_TextureTargets[10] = { 0, 1, 2, 8, 3, 4, 5, 6, 9, 7 }; const int g_WrapModes[5] = { 1, 6, 7, 5, 3 }; const int g_CompareFunctions[8] = { 1, 2, 3, 4, 5, 6, 7, 8 }; const int g_ReductionFilters[3] = { 0, 1, 2 }; const float g_BorderColors[3][4] = { { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 1.0f } };
template <class T> inline int FindFormat(T* first, T* last, int format) { T* pair = std::lower_bound(first, last, format, [](const FormatPair& a, int b) { return a.format < b; }); if (pair == last) { return 0; } if (pair->format > format) { return 0; } return pair->driverFormat; }
}
// 0x1143f60 _ZN2nn3gfx6detail16GetTextureFormatEi
int GetTextureFormat(int imageFormat) { return FindFormat(g_TextureFormats, g_TextureFormats + 98, imageFormat); }
// 0x1143fd0 _ZN2nn3gfx6detail18GetAttributeFormatEi
int GetAttributeFormat(int format) { return FindFormat(g_AttributeFormats, g_AttributeFormats + 56, format); }
// 0x1144040 _ZN2nn3gfx6detail16GetTextureTargetEi
int GetTextureTarget(int dimension) { return g_TextureTargets[static_cast<u32>(dimension)]; }
struct TextureInfoData { u8 flags, storageDimension; u16 imageStorage, swizzle, mipCount, sampleCount; int format; u32 access; int width, height, depth, arrayLength; u32 layout[7]; };       // 0, 1, 2, 4, 6, 8, 0xc, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24
struct SamplerInfoData { u8 address[3], compareFunction, borderColor, maxAnisotropy; u16 mipFilter : 2, magFilter : 2, minFilter : 2, isAnisotropic : 1, isCompareEnabled : 1, reductionFilter : 2; float minLod, maxLod, lodBias; };       // 0, 3, 4, 5, 6, 8, 0xc, 0x10
enum { TextureStorage_Linear = 1, TextureAccess_Compressible = 0x180 };
// 0x1144540 _ZN2nn3gfx6detail19SetupTextureBuilderEP17NVNtextureBuilderRKNS1_15TextureInfoDataE
void SetupTextureBuilder(NVNtextureBuilder* builder, const TextureInfoData& info) {
    const int arrayLength = info.arrayLength; const int dimension = GetImageDimension(info.storageDimension, arrayLength > 1, info.sampleCount > 1); const int target = GetTextureTarget(dimension);
    nvnTextureBuilderSetDefaults(builder); nvnTextureBuilderSetWidth(builder, info.width); nvnTextureBuilderSetHeight(builder, dimension == 4 ? arrayLength : info.height); nvnTextureBuilderSetDepth(builder, target == 4 || target == 6 ? arrayLength : info.depth);
    nvnTextureBuilderSetLevels(builder, info.mipCount); if (info.sampleCount > 1) { nvnTextureBuilderSetSamples(builder, info.sampleCount); }
    nvnTextureBuilderSetTarget(builder, target); nvnTextureBuilderSetFormat(builder, GetTextureFormat(info.format));
    const u32 compress = info.access & TextureAccess_Compressible; int flags = compress == 0 || info.imageStorage == TextureStorage_Linear ? 4 : 0xc; flags |= info.access >> 10 & 1; flags |= (info.flags >> 2 & 1) << 5;
    if (info.imageStorage == TextureStorage_Linear) { const size_t alignment = compress == 0 ? 0x20 : 0x80; flags |= compress == 0 ? 0x10 : 0x40; nvnTextureBuilderSetStride(builder, util::AlignUp(GetRowPitch(info.width, info.format >> 8), alignment)); }
    nvnTextureBuilderSetFlags(builder, flags); if (info.flags & 1) { nvnTextureBuilderSetPackagedTextureLayout(builder, reinterpret_cast<const NVNpackagedTextureLayout*>(info.layout)); }
}
inline int GetMinFilter(const SamplerInfoData& info) { switch (info.minFilter) { case 1: switch (info.mipFilter) { case 1: return 2; case 2: return 4; default: return 0; } case 2: switch (info.mipFilter) { case 1: return 3; case 2: return 5; default: return 1; } default: NN_UNEXPECTED_DEFAULT; } }
inline int GetMagFilter(int filter) { switch (filter) { case 1: return 0; case 2: return 1; default: NN_UNEXPECTED_DEFAULT; } }
// 0x11447b0 _ZN2nn3gfx6detail19SetupSamplerBuilderEP17NVNsamplerBuilderRKNS1_15SamplerInfoDataE
void SetupSamplerBuilder(NVNsamplerBuilder* builder, const SamplerInfoData& info) {
    nvnSamplerBuilderSetDefaults(builder);
    const int minFilter = GetMinFilter(info); const int magFilter = GetMagFilter(info.magFilter);
    nvnSamplerBuilderSetMinMagFilter(builder, minFilter, magFilter); nvnSamplerBuilderSetWrapMode(builder, g_WrapModes[info.address[0]], g_WrapModes[info.address[1]], g_WrapModes[info.address[2]]); nvnSamplerBuilderSetLodClamp(builder, info.minLod, info.maxLod); nvnSamplerBuilderSetLodBias(builder, info.lodBias);
    nvnSamplerBuilderSetCompare(builder, info.isCompareEnabled, g_CompareFunctions[info.compareFunction]); nvnSamplerBuilderSetBorderColor(builder, g_BorderColors[info.borderColor]); if (info.isAnisotropic) { nvnSamplerBuilderSetMaxAnisotropy(builder, info.maxAnisotropy); }
    nvnSamplerBuilderSetReductionFilter(builder, g_ReductionFilters[static_cast<u32>(info.reductionFilter)]);
}
} } }
