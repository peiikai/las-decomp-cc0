// Where an actor's component stands, or the origin for an actor without one: for lifted functions, which know neither class.
// The component is Component in actor/Mover.h (its position() is what stands in the last two lines). Names are guesses.
#pragma once
namespace placed {
struct Place { __attribute__((vector_size(16))) float mV; };          // one vector, read as a whole: single floats give other code
extern const Place data_1cc6e10;                   // the origin
struct Body {
    void sub_0fb63e0();                            // works out the place again after a move
    char _0[0xb0];
    Place mPlace;                                  // 0xb0
    char _c0[0x20];
    bool mIsMoved;                                 // 0xe0
};
}
// A reference: the compiler then knows that it is never null.
inline const placed::Place& placeOf(void* body) {
    placed::Body* b = (placed::Body*)body;
    if (!b) return placed::data_1cc6e10;
    if (b->mIsMoved) [&]() __attribute__((always_inline)) noexcept { b->sub_0fb63e0(); }();
    return b->mPlace;
}
