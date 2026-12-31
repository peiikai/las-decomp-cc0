// level: O3 no-exceptions
// flags: -g
// nn::ui2d: the conditions of a state machine, compared with an event. The names are guesses.
#include <string.h>
#include "sdk/base.h"
#include "sdk/ui2d.h"
namespace nn { namespace ui2d {
inline bool IsSame(const void* a, const void* b) { return strcmp(static_cast<const char*>(a), static_cast<const char*>(b)) == 0; }
// 0x115d460 _ZNK2nn4ui2d10Condition111IsSatisfiedERKNS0_15TransitionEventE
bool Condition1::IsSatisfied(const TransitionEvent& event) const { if (event.kind == 2 && IsSame(layer, event.values[0])) { return true; } return false; }
// 0x115d4d0 _ZNK2nn4ui2d10Condition211IsSatisfiedERKNS0_15TransitionEventE
bool Condition2::IsSatisfied(const TransitionEvent& event) const { if (event.kind == 3 && IsSame(layer, event.values[0])) { return true; } return false; }
// 0x115d580 _ZNK2nn4ui2d14ConditionNames11IsSatisfiedERKNS0_15TransitionEventE
bool ConditionNames::IsSatisfied(const TransitionEvent& event) const {
    switch (event.kind) {
    case 5: if (IsSame(first, event.values[0]) && IsSame(second, event.values[1])) { return true; } break;
    case 6: if (IsSame(first, event.values[0]) && IsSame(second, event.values[1]) && IsSame(resource, event.values[2])) { return true; } break;
    }
    return false;
}
// OPEN 0x115d660 _ZNK2nn4ui2d17ConditionVariable11IsSatisfiedERKNS0_15TransitionEventE: the tests are right, the exits are shared in another way
bool ConditionVariable::IsSatisfied(const TransitionEvent& event) const {
    if (event.kind != 7) { return false; } if (strcmp(event.name, name) != 0) { return false; } const Variable* variable = event.variable;
    switch (compare) {
    case 0: if (variable->kind == 0) { if (*reinterpret_cast<const u8*>(&variable->value) != 0 && *reinterpret_cast<const u8*>(&value) == 0) { return true; } return false; } if (variable->kind == 1) { if (variable->value > value) { return true; } return false; } break;
    case 5: if (variable->kind == 0) { if (*reinterpret_cast<const u8*>(&variable->value) == 0 && *reinterpret_cast<const u8*>(&value) != 0) { return true; } return false; } if (variable->kind == 1) { if (variable->value < value) { return true; } return false; } break;
    }
    return false;
}
} }  // namespace nn::ui2d
