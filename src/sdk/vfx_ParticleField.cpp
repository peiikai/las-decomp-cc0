// nn::vfx: the fields that move the particles on the CPU. Names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/vfx.h"
namespace nn { namespace vfx { namespace detail {
static float s_FullCircle = 2.0f * util::FloatPi;

float CalculateFieldRandomWave(const ResFieldRandom& field, float position, float rate);
float CalculateFieldRandomDifference(float a, float b, float c, float d, float frequency, float amplitude);
float CalculateFieldRandomNoise(float a, float b);
// OPEN 0x1197b50 _ZN2nn3vfx6detail16ApplyFieldRandomEPNS_4util12Vector3fTypeEPKNS1_7EmitterERKNS1_14ParticleArraysEiRKS3_f: register allocation and spills; the structure agrees
void ApplyFieldRandom(util::Vector3fType* out, const Emitter* emitter, const ParticleArrays& particles, int index, const util::Vector3fType& power, float time) {
    const ResFieldRandom* field = emitter->data->fieldRandom;
    const float step = emitter->step;
    const float period = static_cast<float>(field->period);
    float& t = time;
    if (field->airResist) {
        const float resist = emitter->data->uniforms->airResist;
        const float rest = resist + (1.0f - step) * (1.0f - resist);
        if (rest != 1.0f) t = (1.0f - powf(rest, time)) / (1.0f - rest);
    }
    float fx, fy, fz;
    if (field->unify) {
        const float speed = field->speed / 100.0f * period, range = field->range / 100.0f * period;
        const float32x4_t phase = vmulq_n_f32(float32x4_t{ 0.0f, 0.31415f, 0.92653f, 0.58979f }, period);
        const util::Float4& random = particles.random[index];
        const float base = speed * emitter->time - range, twice = 2.0f * range;
        const float px = vgetq_lane_f32(phase, 0) + base + twice * random.x, py = vgetq_lane_f32(phase, 1) + base + twice * random.y, pz = vgetq_lane_f32(phase, 2) + base + twice * random.z;
        const float move = step * speed, rate = s_FullCircle / static_cast<float>(field->period);
        if (field->detail) {
            fx = CalculateFieldRandomWave(*field, move + (step + (t + px)), rate) - CalculateFieldRandomWave(*field, t + px, rate) - (CalculateFieldRandomWave(*field, move + px, rate) - CalculateFieldRandomWave(*field, px, rate));
            fy = CalculateFieldRandomWave(*field, move + (step + (t + py)), rate) - CalculateFieldRandomWave(*field, t + py, rate) - (CalculateFieldRandomWave(*field, move + py, rate) - CalculateFieldRandomWave(*field, py, rate));
            fz = CalculateFieldRandomWave(*field, move + (step + (t + pz)), rate) - CalculateFieldRandomWave(*field, t + pz, rate) - (CalculateFieldRandomWave(*field, move + pz, rate) - CalculateFieldRandomWave(*field, pz, rate));
        } else {
            const float stepRate = step * rate, moveRate = move * rate;
            { const float at = (t + px) * rate, to = moveRate + (at + stepRate), from = px * rate, end = from + moveRate;
              fx = CalculateFieldRandomDifference(at, to, from, end, 1.0f / 0.6f, 4.0f); fx += CalculateFieldRandomDifference(at, to, from, end, 1.0f / 0.42f, 3.0f); fx += CalculateFieldRandomDifference(at, to, from, end, 1.0f / 0.42f, 2.0f); fx += CalculateFieldRandomDifference(at, to, from, end, 1.0f / 0.42f, 1.5f); }
            { const float at = (t + py) * rate, to = moveRate + (at + stepRate), from = py * rate, end = from + moveRate;
              fy = CalculateFieldRandomDifference(at, to, from, end, 1.0f / 0.6f, 4.0f); fy += CalculateFieldRandomDifference(at, to, from, end, 1.0f / 0.42f, 3.0f); fy += CalculateFieldRandomDifference(at, to, from, end, 1.0f / 0.42f, 2.0f); fy += CalculateFieldRandomDifference(at, to, from, end, 1.0f / 0.42f, 1.5f); }
            { const float at = (t + pz) * rate, to = moveRate + (at + stepRate), from = pz * rate, end = from + moveRate;
              fz = CalculateFieldRandomDifference(at, to, from, end, 1.0f / 0.6f, 4.0f); fz += CalculateFieldRandomDifference(at, to, from, end, 1.0f / 0.42f, 3.0f); fz += CalculateFieldRandomDifference(at, to, from, end, 1.0f / 0.42f, 2.0f); fz += CalculateFieldRandomDifference(at, to, from, end, 1.0f / 0.42f, 1.5f); }
        }
    } else {
        const util::Float4& random = particles.random[index];
        const float px = random.x * period, py = random.y * period, pz = random.z * period, rate = s_FullCircle / static_cast<float>(field->period);
        if (field->detail) {
            { const float at = t + px; fx = CalculateFieldRandomWave(*field, step + at, rate) - CalculateFieldRandomWave(*field, at, rate); }
            { const float at = t + py; fy = CalculateFieldRandomWave(*field, step + at, rate) - CalculateFieldRandomWave(*field, at, rate); }
            { const float at = t + pz; fz = CalculateFieldRandomWave(*field, step + at, rate) - CalculateFieldRandomWave(*field, at, rate); }
        } else {
            const float stepRate = step * rate;
            { const float at = (t + px) * rate; fx = CalculateFieldRandomNoise(at, at + stepRate); }
            { const float at = (t + py) * rate; fy = CalculateFieldRandomNoise(at, at + stepRate); }
            { const float at = (t + pz) * rate; fz = CalculateFieldRandomNoise(at, at + stepRate); }
        }
    }
    util::VectorSetX(out, util::VectorGetX(*out) + fx * util::VectorGetX(power));
    util::VectorSetY(out, util::VectorGetY(*out) + fy * util::VectorGetY(power));
    util::VectorSetZ(out, util::VectorGetZ(*out) + fz * util::VectorGetZ(power));
}

// OPEN 0x1198130 _ZN2nn3vfx6detail24CalculateFieldRandomWaveERKNS1_14ResFieldRandomEff: 22 words, registers of two constants
float CalculateFieldRandomWave(const ResFieldRandom& field, float position, float rate) {
    const float at = position * rate;
    const float amplitude2 = field.amplitude[2]; const float p0 = at / field.length[0]; const float amplitude1 = field.amplitude[1]; const float amplitude0 = field.amplitude[0]; const float amplitude3 = field.amplitude[3]; const float p1 = at / field.length[1]; const float p2 = at / field.length[2]; const float p3 = at / field.length[3]; return amplitude0 * util::SinEst(p0) + amplitude1 * util::SinEst(p1) + amplitude2 * util::SinEst(p2) + amplitude3 * util::SinEst(p3);
}

// 0x11983e0 _ZN2nn3vfx6detail30CalculateFieldRandomDifferenceEffffff
float CalculateFieldRandomDifference(float a, float b, float c, float d, float frequency, float amplitude) {
    return (-util::SinEst(a * frequency) + util::SinEst(b * frequency) + util::SinEst(c * frequency) - util::SinEst(d * frequency)) * amplitude;
}

// 0x1198670 _ZN2nn3vfx6detail25CalculateFieldRandomNoiseEff
float CalculateFieldRandomNoise(float a, float b) {
    return (-util::SinEst(a * (1.0f / 0.6f)) + util::SinEst(b * (1.0f / 0.6f))) * 4.0f + (-util::SinEst(a * (1.0f / 0.42f)) + util::SinEst(b * (1.0f / 0.42f))) * 3.0f
         + (-util::SinEst(a * (1.0f / 0.23f)) + util::SinEst(b * (1.0f / 0.23f))) * 2.0f + (-util::SinEst(a * (1.0f / 0.15f)) + util::SinEst(b * (1.0f / 0.15f))) * 1.5f;
}
} } }
