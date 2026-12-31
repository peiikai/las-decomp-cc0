// nn::atk::detail: tables and formulas for volume, pitch, pan and the low-pass filter.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Util.h"
#include <math.h>
namespace nn { namespace atk { namespace detail {
extern const u16 LpfFrequencyTable[24];                                    // 0x1707bcc
extern const BiquadFilterCoefficients LpfTable32000[24], LpfTable48000[24];    // 0x1707bfc, 0x1707cec
extern const float PanTableSqrt[257], PanTableBypass[257];
// Tables of this file. They are not written out here, so they are declared hidden: the code then takes their address as it does for a table of its own file.
#define FILE_TABLE extern __attribute__((visibility("hidden"))) const
FILE_TABLE float g_NoteTable[12]; FILE_TABLE float g_PitchTable[256]; FILE_TABLE float g_VolumeTable[965];    // 0x1707ddc, 0x1707e0c, 0x170820c
namespace {
const float* const g_PanTables[3] = { PanTableSqrt, PanTableSqrt + 1, PanTableSqrt + 2 }; const float* const g_PanTablesBypass[3] = { PanTableBypass, PanTableBypass + 1, PanTableBypass + 2 };
inline float Clamp(float value, float low, float high) { return value > high ? high : value < low ? low : value; }
inline float ClampLow(float value, float low, float high) { return value >= low ? (value < high ? value : high) : low; }
}
// 0x110ab00 _ZN2nn3atk6detail21CalculateLpfFrequencyEf
u16 CalculateLpfFrequency(float scale) {
    scale = ClampLow(scale, 0.0f, 1.0f);
    if (scale < 0.13561438f) return 80;
    if (scale >= 0.9f) return 16000;
    return LpfFrequencyTable[static_cast<int>((scale - 0.13561438f) / (1.0f / 30.0f))];
}
namespace {
inline int FindLpfFrequency(int frequency) {
    int low = 0, high = 23;
    while (low <= high) {
        const int middle = (high + low) / 2;
        if (LpfFrequencyTable[middle] < frequency) low = middle + 1;
        else if (LpfFrequencyTable[middle] > frequency) high = middle - 1;
        else return middle;
    }
    return -1;
}
}
// 0x110ab70 _ZN2nn3atk6detail24CalculateLpfCoefficientsEiib
BiquadFilterCoefficients CalculateLpfCoefficients(int frequency, int sampleRate, bool isTableUsed) {
    if (isTableUsed) {
        const int index = FindLpfFrequency(frequency);
        switch (sampleRate) {
        case 32000: return LpfTable32000[index];
        case 48000: return LpfTable48000[index];
        default: NN_UNEXPECTED_DEFAULT;
        }
    }
    const s64 angle = (static_cast<s64>(frequency) << 32) / sampleRate;
    const float rest = static_cast<float>(static_cast<u32>(angle & 0xffffff)) * (1.0f / 0x1000000);
    const util::detail::SinCosSample& sample = util::detail::SinCosSampleTable[(angle >> 24) & 0xff];
    const float c = 2.0f - (sample.cos + sample.cosStep * rest);
    const s16 a = static_cast<s16>((sqrtf(c * c - 1.0f) - c) * -16384.0f);
    BiquadFilterCoefficients result; result.b0 = static_cast<s16>(16384 - a); result.b1 = 0; result.b2 = 0; result.a1 = a; result.a2 = 0;
    return result;
}
// OPEN 0x110ace0 _ZN2nn3atk6detail12CalculatePanERKNS1_7PanInfoENS1_10OutputModeEf: the same tests, two blocks in another place
float CalculatePan(const PanInfo& info, OutputMode mode, float pan) {
    pan = (ClampLow(pan, -1.0f, 1.0f) + 1.0f) * 0.5f;
    const float* const* tables;
    if (info.p6) tables = g_PanTables; else switch (mode) { case OutputMode_Surround: if (info.isFrontBypass) { tables = g_PanTablesBypass; break; } default: tables = g_PanTables; break; }
    const float* table = tables[info.curve];
    float value = table[static_cast<int>(pan * 256.0f + 0.5f)];
    if (info.isCenterZero) value /= table[128];
    return Clamp(value, 0.0f, info.isZeroClamp ? 1.0f : 2.0f);
}
// 0x110ad80 _ZN2nn3atk6detail20CalculateSurroundPanERKNS1_7PanInfoEf
float CalculateSurroundPan(const PanInfo& info, float pan) {
    pan = ClampLow(pan, 0.0f, 2.0f) * 0.5f;
    return Clamp(g_PanTables[info.curve][static_cast<int>(pan * 256.0f + 0.5f)], 0.0f, 2.0f);
}
// 0x110ade0 _ZN2nn3atk6detail19CalculatePitchRatioEi
float CalculatePitchRatio(int pitch) {
    int octave = 0;
    while (pitch < 0) { --octave; pitch += 0xc00; }
    while (pitch >= 0xc00) { ++octave; pitch -= 0xc00; }
    const int note = pitch / 256, rest = pitch % 256;
    float ratio = 1.0f;
    while (octave > 0) { ratio *= 2.0f; --octave; }
    while (octave < 0) { ratio *= 0.5f; ++octave; }
    if (note != 0) ratio *= g_NoteTable[note];
    if (rest != 0) ratio *= g_PitchTable[rest];
    return ratio;
}
// 0x110af20 _ZN2nn3atk6detail20CalculateVolumeRatioEf
float CalculateVolumeRatio(float decibel) { decibel = Clamp(decibel, -90.4f, 6.0f); return g_VolumeTable[static_cast<int>(decibel * 10.0f) + 904]; }
// 0x110b160 _ZN2nn3atk6detail15GetByteBySampleEmNS1_12SampleFormatE
size_t GetByteBySample(size_t samples, SampleFormat format) {
    size_t result = 0;
    switch (format) {
    case SampleFormat_DspAdpcm: { result = samples / 14 * 8; const size_t rest = samples % 14; if (rest != 0) result += 1 + (rest + 1) / 2; break; }
    case SampleFormat_PcmS8: result = samples; break;
    case SampleFormat_PcmS16: result = samples * 2; break;
    }
    return result;
}
} } }
