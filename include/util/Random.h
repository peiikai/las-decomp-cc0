#pragma once
#include <stdint.h>

// Marsaglia's xorshift128, started from its published seeds.
struct Random {
    uint32_t next() {
        uint32_t t = x ^ (x << 11);
        x = y;
        y = z;
        z = w;
        return w = (t ^ (t >> 8)) ^ w ^ (w >> 19);
    }
    float nextFloat() { return next() * 2.3283064365386963e-10f; }  // 2^-32

    uint32_t x, y, z, w;
};
extern Random gRandom;  // 0x1c341f8
