// nn::atk::detail::driver: the envelope of a note and its slow oscillators. The names follow older sound libraries of the same family.
#pragma once
#include "sdk/atk_Effect.h"
namespace nn { namespace atk { namespace detail { namespace driver {
class CurveAdshr {                                                         // 0x1c bytes
public:
    enum Status { Status_Attack, Status_Hold, Status_Decay, Status_Sustain, Status_Release };
    CurveAdshr() { Initialize(); } void Initialize(); void Reset(float decibel); float GetValue() const; void Update(int milliseconds);   // 0x1109700, 0x1109730, 0x1109900, 0x1109930
    void SetAttack(int value); void SetHold(int value); void SetSustain(int value); void SetDecay(int value); void SetRelease(int value);                  // 0x11097b0, 0x1109850
    Status GetStatus() const { return status; } void SetStatus(Status s) { status = s; }
    Status status; float value, decay, release, attack; u16 hold, holdCounter; u8 sustain;
};
struct CurveLfoParameter { CurveLfoParameter() { Initialize(); } void Initialize();   /* 0x1109b60 */ float depth, speed; u32 delay; u8 range, curve, phase, padding; };
class CurveLfo {                                                           // 0x20 bytes
public:
    typedef float (*Function)(float); enum { Curve_Random = 4, Curve_Count = 128 };
    CurveLfo() : delayCounter(0), phase(0.0f), randomValue(1.0f), isStarted(false), isNext(false) {}
    static void InitializeCurveTable(); void Reset(); void Update(int milliseconds); float GetValue() const;   // 0x1109b80, 0x1109ba0, 0x1109c40
    CurveLfoParameter parameter; u32 delayCounter; float phase; mutable float randomValue; bool isStarted, isNext;
};
} } } }
