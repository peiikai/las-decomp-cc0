// nn::util: vectors and matrices as the libraries keep them in the registers of NEON.
#pragma once
#include <arm_neon.h>
namespace nn { namespace util {
struct Vector3fType { float32x4_t v; };                                    // the fourth part is kept at zero
struct Matrix4x3fType { float32x4_t v[4]; };                                // three axes and a position
} }
