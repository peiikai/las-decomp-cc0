// nn::atk::detail::driver: the ten built-in filters, see the header.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_BiquadFilter.h"
namespace nn { namespace atk { namespace detail { namespace driver {
// 0x10f2c40 _ZN2nn3atk6detail6driver19BiquadFilterLowPassD0Ev
// 0x10f2920 _ZNK2nn3atk6detail6driver19BiquadFilterLowPass15GetCoefficientsEPNS1_24BiquadFilterCoefficientsEif
void BiquadFilterLowPass::GetCoefficients(BiquadFilterCoefficients* out, int, float value) const { BiquadFilterTable::Get(out, LowPassTable, 111, value * 111.0f); }
// 0x10f2c50 _ZN2nn3atk6detail6driver20BiquadFilterHighPassD0Ev
// 0x10f2970 _ZNK2nn3atk6detail6driver20BiquadFilterHighPass15GetCoefficientsEPNS1_24BiquadFilterCoefficientsEif
void BiquadFilterHighPass::GetCoefficients(BiquadFilterCoefficients* out, int, float value) const { BiquadFilterTable::Get(out, HighPassTable, 96, value * 96.0f); }
// 0x10f2c60 _ZN2nn3atk6detail6driver23BiquadFilterBandPass512D0Ev
// 0x10f29c0 _ZNK2nn3atk6detail6driver23BiquadFilterBandPass51215GetCoefficientsEPNS1_24BiquadFilterCoefficientsEif
void BiquadFilterBandPass512::GetCoefficients(BiquadFilterCoefficients* out, int, float value) const { int index = static_cast<int>(121.0f * (value * (2.0f - value))); index = index < 0 ? 0 : index; index = index < 121 ? index : 121; *out = BandPass512Table[index]; }
// 0x10f2c70 _ZN2nn3atk6detail6driver24BiquadFilterBandPass1024D0Ev
// 0x10f2a10 _ZNK2nn3atk6detail6driver24BiquadFilterBandPass102415GetCoefficientsEPNS1_24BiquadFilterCoefficientsEif
void BiquadFilterBandPass1024::GetCoefficients(BiquadFilterCoefficients* out, int, float value) const { int index = static_cast<int>(92.0f * (value * (2.0f - value))); index = index < 0 ? 0 : index; index = index < 92 ? index : 92; *out = BandPass1024Table[index]; }
// 0x10f2c80 _ZN2nn3atk6detail6driver24BiquadFilterBandPass2048D0Ev
// 0x10f2a60 _ZNK2nn3atk6detail6driver24BiquadFilterBandPass204815GetCoefficientsEPNS1_24BiquadFilterCoefficientsEif
void BiquadFilterBandPass2048::GetCoefficients(BiquadFilterCoefficients* out, int, float value) const { int index = static_cast<int>(92.0f * (value * (2.0f - value))); index = index < 0 ? 0 : index; index = index < 92 ? index : 92; *out = BandPass2048Table[index]; }
// 0x10f2c90 _ZN2nn3atk6detail6driver29BiquadFilterLowPassCompatibleD0Ev
// 0x10f2ab0 _ZNK2nn3atk6detail6driver29BiquadFilterLowPassCompatible15GetCoefficientsEPNS1_24BiquadFilterCoefficientsEif
void BiquadFilterLowPassCompatible::GetCoefficients(BiquadFilterCoefficients* out, int, float value) const { BiquadFilterTable::Get(out, LowPassCompatibleTable, 111, value * 111.0f); }
// 0x10f2ca0 _ZN2nn3atk6detail6driver30BiquadFilterHighPassCompatibleD0Ev
// 0x10f2b00 _ZNK2nn3atk6detail6driver30BiquadFilterHighPassCompatible15GetCoefficientsEPNS1_24BiquadFilterCoefficientsEif
void BiquadFilterHighPassCompatible::GetCoefficients(BiquadFilterCoefficients* out, int, float value) const { BiquadFilterTable::Get(out, HighPassCompatibleTable, 96, value * 96.0f); }
// 0x10f2cb0 _ZN2nn3atk6detail6driver33BiquadFilterBandPass512CompatibleD0Ev
// 0x10f2b50 _ZNK2nn3atk6detail6driver33BiquadFilterBandPass512Compatible15GetCoefficientsEPNS1_24BiquadFilterCoefficientsEif
void BiquadFilterBandPass512Compatible::GetCoefficients(BiquadFilterCoefficients* out, int, float value) const { int index = static_cast<int>(121.0f * (value * (2.0f - value))); index = index < 0 ? 0 : index; index = index < 121 ? index : 121; *out = BandPass512CompatibleTable[index]; }
// 0x10f2cc0 _ZN2nn3atk6detail6driver34BiquadFilterBandPass1024CompatibleD0Ev
// 0x10f2ba0 _ZNK2nn3atk6detail6driver34BiquadFilterBandPass1024Compatible15GetCoefficientsEPNS1_24BiquadFilterCoefficientsEif
void BiquadFilterBandPass1024Compatible::GetCoefficients(BiquadFilterCoefficients* out, int, float value) const { int index = static_cast<int>(92.0f * (value * (2.0f - value))); index = index < 0 ? 0 : index; index = index < 92 ? index : 92; *out = BandPass1024CompatibleTable[index]; }
// 0x10f2cd0 _ZN2nn3atk6detail6driver34BiquadFilterBandPass2048CompatibleD0Ev
// 0x10f2bf0 _ZNK2nn3atk6detail6driver34BiquadFilterBandPass2048Compatible15GetCoefficientsEPNS1_24BiquadFilterCoefficientsEif
void BiquadFilterBandPass2048Compatible::GetCoefficients(BiquadFilterCoefficients* out, int, float value) const { int index = static_cast<int>(92.0f * (value * (2.0f - value))); index = index < 0 ? 0 : index; index = index < 92 ? index : 92; *out = BandPass2048CompatibleTable[index]; }
} } } }
