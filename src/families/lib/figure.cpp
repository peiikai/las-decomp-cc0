// build: lto manager.cpp
// flags: -g
// The constructor of the figures (lib/figure.h). Names are guesses.
#define BaseObject FigureObject   // the common base class, under another name: its counts are not those of the other behaviors
#include "lib/figure.h"
#include "base_object.cpp"

namespace per {
template <class T> std::shared_ptr<T> castTo(std::shared_ptr<BaseObject> p) {              // dynamicPointerCast of lib/actor.h, for the parent
    Named* o = static_cast<Named*>(p.get());
    const Type& type = TypeOf<T>::get();
    if (o && o->isKindOf(type)) return std::shared_ptr<T>(p, static_cast<T*>(o));
    return std::shared_ptr<T>();
}

Portrait::Portrait(const Place& place, const NameRef& name, const std::shared_ptr<Looks>& looks)
    : Behavior(place), mHost(castTo<Host>(place.parent)), mLooks(looks) {
    if (mHost) mRow = Figures::instance().row(name);
}
#define KEEP __attribute__((used))
// Some callers, so that the parts stay functions.
KEEP void construct(void* p, const Behavior::Place& place, const NameRef& name, const std::shared_ptr<Looks>& looks) { new (p) Portrait(place, name, looks); new (p) Behavior(place); }
KEEP void constructBare(void* p, const Behavior::Place& place, const NameRef& name) { new (p) Portrait(place, name, nullptr); }
}
// family 0x0943e90 _ZN3per8PortraitC2ERKN8Behavior5PlaceERK7NameRefRKNSt3__110shared_ptrINS_5LooksEEE
