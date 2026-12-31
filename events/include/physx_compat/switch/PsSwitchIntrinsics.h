// Stand-in: the Switch platform headers are not in the public PhysX source.
// Guess: the same as the Unix ones, except the bit scans, which the game does with De Bruijn tables.
#pragma once
#undef PX_PS4
#define PX_PS4 1
#define highestSetBitUnsafe highestSetBitUnsafeUnix
#define lowestSetBitUnsafe lowestSetBitUnsafeUnix
#include "unix/PsUnixIntrinsics.h"
#undef highestSetBitUnsafe
#undef lowestSetBitUnsafe
#undef PX_PS4
#define PX_PS4 0

namespace physx { namespace shdfnd {
extern const uint32_t gLowestBitTable[32];   // names are guesses
extern const uint32_t gHighestBitTable[32];

PX_INLINE uint32_t highestSetBitUnsafe(uint32_t v)
{
	v |= v >> 1;
	v |= v >> 2;
	v |= v >> 4;
	v |= v >> 8;
	v |= v >> 16;
	return gHighestBitTable[(v * 0x07C4ACDDu) >> 27];
}

PX_INLINE int32_t lowestSetBitUnsafe(uint32_t v)
{
	return int32_t(gLowestBitTable[((v & (0 - v)) * 0x077CB531u) >> 27]);
}
} }
