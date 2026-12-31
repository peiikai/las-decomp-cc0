// The first object of one class that passes a filter: find<Actor> of lib/state_end.cpp for other classes. Names are guesses.
// build: lto ../lib/state_end.cpp ../lib/types.cpp
#include "lib/actor.h"
#include "lib/states.h"

namespace per {
struct Wanted : Object {};
typedef std::function<bool(const std::shared_ptr<Wanted>&)> Filter;
void use(const std::shared_ptr<Wanted>& p);
}
// Kept as functions in the game (0xf9d70 and 0xf9ad0 for the first class).
template <> __attribute__((noinline)) std::shared_ptr<per::Wanted> dynamicPointerCast(const std::shared_ptr<Object>& p) {
    Object* o = p.get();
    const Type& type = TypeOf<per::Wanted>::get();
    if (o && o->isKindOf(type)) return std::shared_ptr<per::Wanted>(p, static_cast<per::Wanted*>(o));
    return std::shared_ptr<per::Wanted>();
}
namespace per {
__attribute__((used)) void useWanted(Context& c, const Filter& f) { use(find<Wanted>(c, f)); }
__attribute__((used)) void useWantedTwice(Context& c, const Filter* f) { use(find<Wanted>(c, f[0])); use(find<Wanted>(c, f[1])); }
}
// family 0x00f9ad0 _Z4findIN3per6WantedEENSt3__110shared_ptrIT_EER7ContextNS2_8functionIFbRKS5_EEE
