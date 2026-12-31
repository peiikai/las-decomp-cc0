// nn::util::Vector3f and Quaternion copied as a whole, for lifted functions. Only a type with a SIMD member gives the order of the game (ldp x9, x10, [x9]).
#pragma once
#include "lib/vec.h"

struct Wide { V4F v; };
inline __attribute__((always_inline)) void put16(Wide& to, const Wide& from) { to = from; }
