// build: lto
// The class Signal of the engine, once per type of argument (include/engine/Signal.h). The large functions of a signal
// depend on how often its game used it, so nearly every signal has its own version of them.
#include <memory>
#include "engine/Signal.h"

namespace per {
// What is passed to the functions. The real types are not known. Quiet stands for all signals that are hardly ever used,
// the others are named after the one function they belong to.
struct Emit103caf0;
enum class Emit1288f0 : int;
enum class Emit12cc70 : int;
enum class Emitfa0790 : int;
struct Emitfaedd0;
struct Emitfcf570;
}

// family 0x103caf0 _ZN6engine6SignalIFvRN3per11Emit103caf0EEE4emitES3_
template __attribute__((used)) void engine::Signal<void(per::Emit103caf0&)>::emit(per::Emit103caf0&);
// family 0x01288f0 _ZN6engine6SignalIFvN3per10Emit1288f0EEE4emitES2_
template __attribute__((used)) void engine::Signal<void(per::Emit1288f0)>::emit(per::Emit1288f0);
// family 0x012cc70 _ZN6engine6SignalIFvN3per10Emit12cc70EEE4emitES2_
template __attribute__((used)) void engine::Signal<void(per::Emit12cc70)>::emit(per::Emit12cc70);
// family 0x0fa0790 _ZN6engine6SignalIFvN3per10Emitfa0790EEE4emitES2_
template __attribute__((used)) void engine::Signal<void(per::Emitfa0790)>::emit(per::Emitfa0790);
// family 0x0faedd0 _ZN6engine6SignalIFvRN3per10Emitfaedd0EEE4emitES3_
template __attribute__((used)) void engine::Signal<void(per::Emitfaedd0&)>::emit(per::Emitfaedd0&);
// family 0x0fcf570 _ZN6engine6SignalIFvRN3per10Emitfcf570EEE4emitES3_
template __attribute__((used)) void engine::Signal<void(per::Emitfcf570&)>::emit(per::Emitfcf570&);
