// The destructor of a scope that does nothing in the released game. It is in a file of its own, so other files learn that only at link time.
#include "actor/Scope.h"
Scope::~Scope() {}
