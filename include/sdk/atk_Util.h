// nn::atk::detail: small helpers. The names follow older sound libraries of the same family.
#pragma once
#include "sdk/atk_Effect.h"
namespace nn { namespace atk { namespace detail {
struct PoolItem { PoolItem* next; };
class PoolImpl {                                                           // 0x18 bytes
public:
    PoolImpl() : next(nullptr), buffer(nullptr), size(0) {}
    int CreateImpl(void* buffer, size_t size, size_t objectSize); int CreateImpl(void* buffer, size_t size, size_t objectSize, size_t alignment);   // 0x110a6c0, 0x110a780
    void DestroyImpl(); void* AllocImpl(); void FreeImpl(void* object); int CountImpl() const;   // 0x110a840, 0x110a8b0, 0x110a8d0, 0x110a890
    PoolItem* next; void* buffer; size_t size;
};
template <class T> class Pool : public PoolImpl { public: int Create(void* buffer, size_t size) { return CreateImpl(buffer, size, sizeof(T)); } void Destroy() { DestroyImpl(); } int Count() const { return CountImpl(); } T* Alloc() { void* p = AllocImpl(); return p != nullptr ? new (p) T() : nullptr; } void Free(T* object) { if (object == nullptr) return; object->~T(); FreeImpl(object); } };
struct BiquadFilterCoefficients { s16 b0, b1, b2, a1, a2; };
enum SampleFormat { SampleFormat_PcmS8, SampleFormat_PcmS16, SampleFormat_DspAdpcm };
enum OutputMode { OutputMode_Monaural, OutputMode_Stereo, OutputMode_Surround };
enum PanCurve : u32 { PanCurve_Sqrt, PanCurve_SinCos, PanCurve_Linear };
struct PanInfo {
    PanInfo() : curve(PanCurve_Sqrt), isCenterZero(false), isZeroClamp(false), p6(false), isFrontBypass(false) {}
    PanCurve curve; bool isCenterZero, isZeroClamp, p6, isFrontBypass;
};
u16 CalculateLpfFrequency(float scale); BiquadFilterCoefficients CalculateLpfCoefficients(int frequency, int sampleRate, bool isTableUsed);   // 0x110ab00, 0x110ab70
float CalculatePan(const PanInfo& info, OutputMode mode, float pan); float CalculateSurroundPan(const PanInfo& info, float pan);          // 0x110ace0, 0x110ad80
float CalculatePitchRatio(int pitch); float CalculateVolumeRatio(float decibel);   // 0x110ade0 (256 is a half tone), 0x110af20
size_t GetByteBySample(size_t samples, SampleFormat format);               // 0x110b160
} } }
