// "FlowControl" event system: branches of the event scripts.
#include "event/EventArgs.h"
#include "util/Random.h"

namespace event {

// 0x0804960 _ZN5event10CompareIntERKNS_8QueryArgE
int CompareInt(const QueryArg& arg) {
    int value1 = arg.params().getInt("value1");
    int value2 = arg.params().getInt("value2");
    if (value1 == value2) return 0;
    return value1 > value2 ? 1 : -1;
}

// 0x08049f0 _ZN5event12CompareFloatERKNS_8QueryArgE
int CompareFloat(const QueryArg& arg) {
    float value1 = arg.params().getFloat("value1");
    float value2 = arg.params().getFloat("value2");
    if (__builtin_fabsf(value2 - value1) < 0.0001f) return 0;
    return value1 > value2 ? 1 : -1;
}

// 0x0804910 _ZN5event6BranchERKNS_8QueryArgE
int Branch(const QueryArg& arg) { return arg.params().getBool("value"); }

// 0x0804ba0 _ZN5event6RandomERKNS_8QueryArgE
int Random(const QueryArg& arg) {
    float threshold = arg.params().getFloat("threshold");
    return !(gRandom.nextFloat() < threshold);
}

}  // namespace event
