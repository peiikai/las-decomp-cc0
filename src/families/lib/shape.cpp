// build: lto
// flags: -g
// The constructors of the shapes that the areas of the level have (lib/area.h). Names are guesses.
#include "lib/area.h"

namespace per {
template <class G> ShapeOf<G>::ShapeOf(const G& own, bool on, const Layer& layer) : Shape(G::cType), mOwn(own) { mGeometry = &mOwn; mOn = on; mLayer = layer.value; }
template ShapeOf<Sphere>::ShapeOf(const Sphere&, bool, const Layer&);
template ShapeOf<Capsule>::ShapeOf(const Capsule&, bool, const Layer&);
template ShapeOf<Box>::ShapeOf(const Box&, bool, const Layer&);
}
