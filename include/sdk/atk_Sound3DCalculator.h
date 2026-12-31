// nn::atk: the sums behind the sounds with a place. The names are guesses.
#pragma once
#include "sdk/atk_Sound3DListener.h"
namespace nn { namespace atk {
class Sound3DCalculator {                                                  // name is ours
public:
    static void CalculateVolume(float* volume, int* priority, float distance, const Sound3DManager& manager, const Sound3DListener& listener, const Sound3DParam& param);
    static void CalculatePan(float* pan, float* surroundPan, const Sound3DManager& manager, const Sound3DListener& listener, const Sound3DParam& param, const Sound3DEngine::PanParam& panParam);
    static void CalculatePitch(float* pitch, float distance, const Sound3DManager& manager, const Sound3DListener& listener, const Sound3DParam& param, const Float32x4& direction);
    static void CalculateFilter(float* value, float distance, const Sound3DManager& manager, const Sound3DListener& listener, const Sound3DParam& param);
    static void CalculatePanFromPosition(const Vector3f& position, float* pan, float* surroundPan, float interiorSize, float length, float panRange, float front, float rear, float initialPan);
};
} }
