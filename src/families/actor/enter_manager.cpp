// flags: -g
// Hands a new object to the manager (actor/Factory.h). In a file of its own: the files that call it are not built with debug info here. Names are guesses.
#include "actor/std.h"
#include "actor/Factory.h"

__attribute__((used)) void enterNew(const std::shared_ptr<Object>& o) { enter(ObjectManager::instance(), o); }

// Matched against the game (one address of each family):
// family 0x0fae3a0 _Z5enterR13ObjectManagerRKNSt3__110shared_ptrI6ObjectEE
