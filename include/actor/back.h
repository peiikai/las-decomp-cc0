// The end of a vector goes back to its beginning, one element at a time; the elements have nothing to destroy (__destruct_at_end of libc++).
// The compiler turns the loop into a calculation: end + (~((end - size) - begin) & -size).
#pragma once
template <int N> struct Item_ { void* first; char _[N - 8]; };         // the first member is a pointer: with plain bytes the calculation comes out another way
template <> struct Item_<8> { void* first; };
template <> struct Item_<4> { int first; };
#define BACK(size) inline __attribute__((always_inline)) void backBy##size(void* at, void* begin) { Item_<size>*& end = *static_cast<Item_<size>**>(at); while (end != static_cast<Item_<size>*>(begin)) --end; }
BACK(4) BACK(8) BACK(16) BACK(32) BACK(64) BACK(128)
#undef BACK
