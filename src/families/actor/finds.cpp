// find() (lib/states.h, matched for actors in lib/state_end.cpp) for other classes. Names are guesses.
// build: lto ../lib/types.cpp
#include "lib/actor.h"
#include "lib/states.h"

namespace per {
template <int N> struct Sought : Object { bool isKindOf(const Type& t) const override; };       // what is looked for
}
std::shared_ptr<Object> Context::findFirst(std::function<bool(const std::shared_ptr<Object>&)> filter) {      // as in lib/state_end.cpp
    std::shared_ptr<Object> found;
    forEach([filter, &found](const std::shared_ptr<Object>& o) {
        if (!filter(o)) return true;
        found = o;
        return false;
    });
    return found;
}
template <int N> __attribute__((used)) void useFind(Context& c, std::shared_ptr<per::Sought<N>>& o, const std::function<bool(const std::shared_ptr<per::Sought<N>>&)>& f) {
    o = find<per::Sought<N>>(c, f);
    o = find<per::Sought<N>>(c, [](const std::shared_ptr<per::Sought<N>>&) { return true; });
}
template void useFind(Context&, std::shared_ptr<per::Sought<1>>&, const std::function<bool(const std::shared_ptr<per::Sought<1>>&)>&);
template void useFind(Context&, std::shared_ptr<per::Sought<2>>&, const std::function<bool(const std::shared_ptr<per::Sought<2>>&)>&);
// 0x003a8b0 (3 copies) is the same for another class, but one landing pad stands in another place; not matched.
// family 0x0052000 _Z4findIN3per6SoughtILi2EEEENSt3__110shared_ptrIT_EER7ContextNS3_8functionIFbRKS6_EEE
