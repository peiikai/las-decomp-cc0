// build: lto
// The class Signal of the engine, once per type of argument (include/engine/Signal.h). The large functions of a signal
// depend on how often its game used it, so nearly every signal has its own version of them.
#include <memory>
#include "engine/Signal.h"

namespace per {
// What is passed to the functions. The real types are not known. Quiet stands for all signals that are hardly ever used,
// the others are named after the one function they belong to.
struct Disconnect103c950;
struct Disconnect10c3390;
struct Disconnect5d0a0;
struct Disconnect831bd0;
struct Disconnect834510;
struct Disconnecta97f0;
struct Disconnectd28a00;
struct Disconnectd29640;
struct Disconnectd2a560;
}

// family 0x103c950 _ZN6engine6SignalIFvPN3per17Disconnect103c950EEE10disconnectEj
template __attribute__((used)) bool engine::Signal<void(per::Disconnect103c950*)>::disconnect(unsigned);
// family 0x10c3390 _ZN6engine6SignalIFvPN3per17Disconnect10c3390EEE10disconnectEj
template __attribute__((used)) bool engine::Signal<void(per::Disconnect10c3390*)>::disconnect(unsigned);
// family 0x005d0a0 _ZN6engine6SignalIFvPN3per15Disconnect5d0a0EEE10disconnectEj
template __attribute__((used)) bool engine::Signal<void(per::Disconnect5d0a0*)>::disconnect(unsigned);
// family 0x0831bd0 _ZN6engine6SignalIFvPN3per16Disconnect831bd0EEE10disconnectEj
template __attribute__((used)) bool engine::Signal<void(per::Disconnect831bd0*)>::disconnect(unsigned);
// family 0x0834510 _ZN6engine6SignalIFvPN3per16Disconnect834510EEE10disconnectEj
template __attribute__((used)) bool engine::Signal<void(per::Disconnect834510*)>::disconnect(unsigned);
// family 0x00a97f0 _ZN6engine6SignalIFvPN3per15Disconnecta97f0EEE10disconnectEj
template __attribute__((used)) bool engine::Signal<void(per::Disconnecta97f0*)>::disconnect(unsigned);
// family 0x0d28a00 _ZN6engine6SignalIFvPN3per16Disconnectd28a00EEE10disconnectEj
template __attribute__((used)) bool engine::Signal<void(per::Disconnectd28a00*)>::disconnect(unsigned);
// family 0x0d29640 _ZN6engine6SignalIFvPN3per16Disconnectd29640EEE10disconnectEj
template __attribute__((used)) bool engine::Signal<void(per::Disconnectd29640*)>::disconnect(unsigned);
// family 0x0d2a560 _ZN6engine6SignalIFvPN3per16Disconnectd2a560EEE10disconnectEj
template __attribute__((used)) bool engine::Signal<void(per::Disconnectd2a560*)>::disconnect(unsigned);
