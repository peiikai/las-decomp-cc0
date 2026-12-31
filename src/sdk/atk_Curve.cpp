// nn::atk::detail::driver: the envelope of a note and its slow oscillators. The names follow older sound libraries of the same family.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Curve.h"
namespace nn { namespace atk { namespace detail { namespace driver {
extern const s16 DecibelSquareTable[128];                                  // 0x1707828
namespace {
inline float CalculateRelease(int value) {
    if (value == 127) return 65535.0f;
    if (value == 126) return 120.0f / 5;
    if (value < 50) return (value * 2 + 1) / 128.0f / 5;
    return 60.0f / (126 - value) / 5;
}
}
// 0x1109700 _ZN2nn3atk6detail6driver10CurveAdshr10InitializeEv
void CurveAdshr::Initialize() {
    attack = 0.0f;
    hold = 0;
    decay = 65535.0f;
    sustain = 127;
    release = 65535.0f;
    value = -904.0f;
    status = Status_Attack;
}
// 0x1109730 _ZN2nn3atk6detail6driver10CurveAdshr5ResetEf
void CurveAdshr::Reset(float decibel) {
    Initialize(); value = decibel * 10.0f; status = Status_Attack;
}
// 0x11097b0 _ZN2nn3atk6detail6driver10CurveAdshr8SetDecayEi
void CurveAdshr::SetDecay(int n) { decay = CalculateRelease(n); }
// 0x1109850 _ZN2nn3atk6detail6driver10CurveAdshr10SetReleaseEi
void CurveAdshr::SetRelease(int n) { release = CalculateRelease(n); }
// 0x1109930 _ZN2nn3atk6detail6driver10CurveAdshr6UpdateEi
void CurveAdshr::Update(int milliseconds) {
    switch (status) {
    case Status_Attack:
        while (milliseconds > 0) { value *= attack; --milliseconds; if (value > -1.0f / 32.0f) { value = 0.0f; status = Status_Hold; holdCounter = hold; return; } }
        break;
    case Status_Hold:
        if (milliseconds < holdCounter) { holdCounter -= milliseconds; return; }
        milliseconds -= holdCounter; holdCounter = 0; status = Status_Decay;
    case Status_Decay: {
        const float target = static_cast<float>(DecibelSquareTable[sustain]);
        value -= decay * milliseconds;
        if (value < target) { value = target; status = Status_Sustain; }
        break;
    }
    case Status_Sustain: break;
    case Status_Release: value -= release * milliseconds; break;
    }
}
// 0x1109a90 _ZN2nn3atk6detail6driver12GetSineCurveEf
float GetSineCurve(float phase) {
    const u32 angle = static_cast<u32>(phase * 4294967296.0f);
    const util::detail::SinCosSample& sample = util::detail::SinCosSampleTable[angle >> 24]; const float rest = static_cast<float>(angle & 0xffffff) * (1.0f / 0x1000000);
    return sample.sin + rest * sample.sinStep;
}
// 0x1109ad0 _ZN2nn3atk6detail6driver16GetTriangleCurveEf
float GetTriangleCurve(float phase) {
    static const float slope[] = { 4.0f, -4.0f, -4.0f, 4.0f, 4.0f }; static const float start[] = { 0.0f, 2.0f, 2.0f, -4.0f, 0.0f };
    const u32 index = static_cast<u32>(phase * 4.0f);
    return slope[index] * phase + start[index];
}
static CurveLfo::Function g_CurveTable[CurveLfo::Curve_Count];                    // 0x1cd6e88
u16 GetRandom();                                                          // 0x110af60
namespace {
float GetSawCurve(float phase) { return phase; }                           // 0x1109b00
float GetSquareCurve(float phase) { return phase < 0.5f ? 0.0f : 1.0f; }   // 0x1109b10
float GetRandomCurve(float) { return GetRandom() / 65535.0f; }             // 0x1109b30
}
void CurveLfo::InitializeCurveTable() {                                    // 0x1109a20
    g_CurveTable[0] = GetSineCurve; g_CurveTable[1] = GetTriangleCurve; g_CurveTable[2] = GetSawCurve; g_CurveTable[3] = GetSquareCurve; g_CurveTable[4] = GetRandomCurve;
    for (int i = 5; i < Curve_Count; ++i) g_CurveTable[i] = nullptr;
}
// 0x1109b80 _ZN2nn3atk6detail6driver8CurveLfo5ResetEv
void CurveLfo::Reset() {
    randomValue = 1.0f;
    isNext = false;
    phase = 0.0f;
    delayCounter = 0;
    isStarted = false;
}
// 0x1109ba0 _ZN2nn3atk6detail6driver8CurveLfo6UpdateEi
void CurveLfo::Update(int milliseconds) {
    if (delayCounter < parameter.delay) {
        if (delayCounter + milliseconds <= parameter.delay) { delayCounter += milliseconds; return; }
        milliseconds = delayCounter + milliseconds - parameter.delay; delayCounter = parameter.delay;
    }
    if (parameter.speed > 0.0f) {
        if (!isStarted) { phase = parameter.phase / 127.0f; isStarted = true; }
        phase += parameter.speed * milliseconds / 1000.0f;
        isNext = phase >= 1.0f;
        phase -= static_cast<int>(phase);
    }
}
// 0x1109c40 _ZNK2nn3atk6detail6driver8CurveLfo8GetValueEv
float CurveLfo::GetValue() const {
    if (parameter.depth == 0.0f) return 0.0f;
    if (delayCounter < parameter.delay) return 0.0f;
    float value; const Function function = g_CurveTable[parameter.curve];
    if (function != nullptr) {
        if (parameter.curve == Curve_Random) { if (isNext) randomValue = function(phase); value = randomValue; }
        else value = function(phase);
    } else value = 1.0f;
    value *= parameter.depth; value *= parameter.range;
    return value;
}
} } } }
