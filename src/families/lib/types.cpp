// The type objects of the shared base classes (include/lib/actor.h). In the game each is probably in the file of its class.
#include "lib/actor.h"

template <> const Type& TypeOf<Placed>::get() { static const TypeOf type; return type; }
template <> const Type& TypeOf<Moving>::get() { static const TypeOf type; return type; }
template <> const Type& TypeOf<Living>::get() { static const TypeOf type; return type; }
template <> const Type& TypeOf<Enemy>::get() { static const TypeOf type; return type; }
template <> const Type& TypeOf<Drawn>::get() { static const TypeOf type; return type; }
template <> const Type& TypeOf<Entity>::get() { static const TypeOf type; return type; }
template <> const Type& TypeOf<FieldEntity>::get() { static const TypeOf type; return type; }
template <> const Type& TypeOf<Actor>::get() { static const TypeOf type; return type; }
template <> const Type& TypeOf<Listed>::get() { static const TypeOf type; return type; }
template <> const Type& TypeOf<Scenery>::get() { static const TypeOf type; return type; }
template <> const Type& TypeOf<Person>::get() { static const TypeOf type; return type; }
template <> const Type& TypeOf<Speaker>::get() { static const TypeOf type; return type; }
template <> const Type& TypeOf<Villager>::get() { static const TypeOf type; return type; }

// The destructor of the parameters of an event action (linked.cpp).
struct Values { const void* mData; ~Values(); };
Values::~Values() {}
