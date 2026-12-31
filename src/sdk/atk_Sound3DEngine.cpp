// nn::atk::Sound3DEngine: turns the place of a sound into volume, pan, pitch and filter. The names follow older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Sound3DCalculator.h"
namespace nn { namespace atk {
using namespace detail;
template <class T> inline T Max(T a, T b) { return b < a ? a : b; }
// 0x10e1410 _ZN2nn3atk13Sound3DEngineC2Ev
Sound3DEngine::Sound3DEngine() { pan.stereoAngle = util::detail::FloatPi * 0.25f; pan.frontAngle = util::detail::FloatPi / 6.0f; pan.rearAngle = util::detail::FloatPi * 2.0f / 3.0f; pan.initialPan = 0.0f; }
// 0x10e1460 _ZN2nn3atk13Sound3DEngine9CalculateEPNS0_6detail10BasicSound12AmbientParamEPKNS0_14Sound3DManagerEPKNS0_12Sound3DParamEjj
void Sound3DEngine::Calculate(BasicSound::AmbientParam* out, const Sound3DManager* manager, const Sound3DParam* param, u32, u32 flags) {
    ListenerList& listeners = const_cast<ListenerList&>(manager->listeners);
    if (flags & 2) { out->priority = -manager->maxPriorityReduction; }
    if (flags & 0x10) { out->biquadValue = 0.0f; }
    if (flags & 1) { out->output.volume = 0.0f; }
    if (listeners.size() != 1) { flags &= ~0x20u; }
    int count = 0; for (ListenerList::iterator it = listeners.begin(); it != listeners.end(); ++it) { if (it->flags & 1) { count++; } }
    for (ListenerList::iterator it = listeners.begin(); it != listeners.end(); ++it) {
        const Sound3DListener& listener = *it; const u8 isEar = listener.flags & 1; Float32x4 difference; float distance = 0.0f;
        if (flags & 0x33) { difference = vsubq_f32(param->position.v, listener.position.v); distance = VectorLength(difference); }
        if (flags & 3) {
            float volume; int priority; Sound3DCalculator::CalculateVolume(&volume, &priority, distance, *manager, listener, *param);
            if ((flags & 1) && isEar) { out->output.volume = Max(out->output.volume, volume); }
            if (flags & 2) { out->priority = Max(out->priority, priority); }
        }
        if (count == 1 && isEar) { if (flags & 0xc) {
            float p, s; Sound3DCalculator::CalculatePan(&p, &s, *manager, listener, *param, pan);
            if (flags & 4) { out->output.pan = p; } if (flags & 8) { out->output.surroundPan = s; }
        } }
        if (flags & 0x20) { float pitch; Sound3DCalculator::CalculatePitch(&pitch, distance, *manager, listener, *param, difference); out->pitch = pitch; }
        if (flags & 0x10) { float value; Sound3DCalculator::CalculateFilter(&value, distance, *manager, listener, *param); out->biquadType = manager->biquadType; out->biquadValue = Max(out->biquadValue, value); }
    }
}
// 0x10e17f0 _ZN2nn3atk13Sound3DEngine18UpdateAmbientParamEPKNS0_14Sound3DManagerEPKNS0_12Sound3DParamEjPNS0_6detail10BasicSound12AmbientParamE
void Sound3DEngine::UpdateAmbientParam(const Sound3DManager* manager, const Sound3DParam* param, u32 id, BasicSound::AmbientParam* out) { u32 flags = param->flags & 0x1f; if (param->dopplerFactor > 0) { flags |= 0x20; } Calculate(out, manager, param, id, flags); }
// 0x10e1830 _ZN2nn3atk13Sound3DEngine18GetAmbientPriorityEPKNS0_14Sound3DManagerEPKNS0_12Sound3DParamEj
int Sound3DEngine::GetAmbientPriority(const Sound3DManager* manager, const Sound3DParam* param, u32 id) { const u32 flags = (param->flags & 2) | 0x1000000; BasicSound::AmbientParam out; Calculate(&out, manager, param, id, flags); return out.priority; }
// 0x10e18a0 _ZN2nn3atk13Sound3DEngineD0Ev
} }
