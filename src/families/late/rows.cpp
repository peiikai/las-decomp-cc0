// build: lto layer_pointers.cpp
// Small functions that take a row of a data sheet and start it.
#include "ui/Rows.h"
#define USED __attribute__((used))
namespace flashes {
USED void s9() { flash(Flashes::instance().row(9), 0); }
USED void s12() { flash(Flashes::instance().row(12), 0); }
USED void s7() { flash(Flashes::instance().row(7), 0); }
USED void s8() { flash(Flashes::instance().row(8), 2); }
}
// family 0x0f0c1f0 _ZN7flashes2s8Ev
// family 0x0809e80 _Z9lockLayerI10FlashLayerE6LockedIT_ER7Screensi
// family 0x0f8c020 _Z5flashRK6RowRefI5Row24Ei
// family 0x080a1a0 _ZN6LockedI10FlashLayerED2Ev
// family 0x0838840 _ZN7flashes3s12Ev
// family 0x0f220f0 _ZN7flashes2s9Ev
// family 0x0f2dd40 _ZN7flashes2s7Ev
