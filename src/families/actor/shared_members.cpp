// build: lto
// A class with 64 shared pointers. The name is a guess.
#include "lib/captures.h"

namespace per {
struct Bank { std::shared_ptr<Type<118>> mEntries[64]; ~Bank(); };
KEEP Bank::~Bank() {}
}
// family 0x0e72ce0 _ZN3per4BankD2Ev
