// The player's shared pointer as its manager hands it out (include/actor/held.h). In a source of its own: it is put into its users at link time.
#include "actor/held.h"
__attribute__((always_inline)) HeldPlayer heldPlayer(const void* manager) {
    void* const* player = (void* const*)((const char*)manager + 0x4b8);
    return HeldPlayer(player[0], player[1]);
}
