#pragma once
// The base of the objects that do something for an actor or the level as long as they are there. Names are guesses; offsets from the game.
#include "lib/behavior.h"

namespace per {
typedef const BaseObject::Place& Where;

struct alignas(16) Phase : BaseObject {                                  // vtable 0x1c31a68, constructor 0xfb5670, destructor 0xa9270
    Phase(Where place);
    void v1() override; ~Phase() override;
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    char _48[0x148 - 0x48];
};
}
