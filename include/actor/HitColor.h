// Two more components of an actor: one that moves the materials and one that colours the actor when it is hit. Names are guesses.
#pragma once
#include "actor/SkeletonClips.h"

namespace per {
struct MaterialAnimation;
struct HitColor;
template <class M> void makeMaterialAnimationInto(NOESCAPE std::shared_ptr<MaterialAnimation>* out, Node* parent, const Name& name, const std::shared_ptr<M>& model);
template <class M> MAKER std::shared_ptr<MaterialAnimation> makeMaterialAnimation(Node* parent, const Name& name, const std::shared_ptr<M>& model) {       // 0x01769b0
    std::shared_ptr<MaterialAnimation> made; makeMaterialAnimationInto(&made, parent, name, model); return made;
}
void makeHitColorInto(NOESCAPE std::shared_ptr<HitColor>* out, Node* parent, const Name& name, const std::shared_ptr<MaterialAnimation>& materials);
MAKER std::shared_ptr<HitColor> makeHitColor(Node* parent, const Name& name, const std::shared_ptr<MaterialAnimation>& materials) {                        // 0x01771b0
    std::shared_ptr<HitColor> made; makeHitColorInto(&made, parent, name, materials); return made;
}
}
