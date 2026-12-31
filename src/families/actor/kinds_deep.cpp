// build: lto ../lib/types.cpp
// The type check of a class two levels below FieldEntity: all six type objects are set up in one function. Names are guesses.
#include "lib/actor.h"

namespace per {
template <int N> struct Device : Kind<Device<N>, FieldEntity> {};
template <int N> struct Machine : Kind<Machine<N>, Device<N>> {};
__attribute__((used)) void make(void* p) { new (p) Machine<1>; }
}
// family 0x00d4b10 _ZNK4KindIN3per7MachineILi1EEENS0_6DeviceILi1EEEE8isKindOfERK4Type
