// vSet and vDup of lib/vec.h without `?:` and without using an argument twice: clang counts every `?:` as a place with a number of its own in the profile, and the lifter cannot know those. For new texts; the solved ones keep the old names.
#pragma once
#include "lib/vec.h"
#define vPut(v, k, f) __builtin_shufflevector(v, vOne(f), 4 * ((k) == 0), 1 + 3 * ((k) == 1), 2 + 2 * ((k) == 2), 3 + ((k) == 3))
#define vFour(v, k) __extension__({ V4F v_ = (v); __builtin_shufflevector(v_, v_, k, k, k, k); })
