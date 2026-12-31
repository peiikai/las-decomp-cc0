// The solid parts of a boss, some of them held by a bone of its model. `#define ENEMY name` first, as in EnemySetUp.h. Names are guesses.
#pragma once
#include "actor/EnemySetUp.h"

namespace per { namespace ENEMY {
struct HoldFlags { HoldFlags(unsigned char bits) : mBits(bits) {} HoldFlags(const HoldFlags& o) : mBits(o.mBits) {} unsigned char mBits; };        // what a part takes from the bone: 1 place, 2 and 4 the rest (a guess)
struct LayerSet { LayerSet(unsigned bits) : mBits(bits) {} unsigned mBits; };          // set up when the function runs first
struct SolidPart : Solid {
    void addLayer(int layer) noexcept;                              // 0x10bd660
    void setMode(int mode) noexcept;                                // 0x10bd500
    MAKER void hold(const std::shared_ptr<Joint>& joint, int index, HoldFlags flags) { beforeClip(); holdOf(joint.get(), index, flags); }          // 0x0fb83f0
    void holdOf(Joint* joint, int index, NOESCAPE const HoldFlags& flags);
};
inline void send(std::shared_ptr<SolidPart> part, const LayerSet& layers, unsigned sender) { if (part) part->receive(Message(layers.mBits, sender, nullptr)); }
void insertSolidPartInto(NOESCAPE std::shared_ptr<SolidPart>* out, Node* parent, NOESCAPE const Name& name, Before* before, const Scene& scene, const Shape& shape, NOESCAPE const bool& on);
MAKER std::shared_ptr<SolidPart> insertSolidPart(Node* parent, const Name& name, const std::shared_ptr<Before>& before, const Scene& scene, const Shape& shape, const bool& on) {        // 0x01a0590
    std::shared_ptr<SolidPart> made; beforeClip(); insertSolidPartInto(&made, parent, name, before.get(), scene, shape, on); return made;
}
__attribute__((used)) inline void otherSolidPart(std::shared_ptr<SolidPart>* out, Node* e, const Name& name, const std::shared_ptr<Before>& before, const Scene& scene, const Shape& shape, const bool& on) { *out = insertSolidPart(e, name, before, scene, shape, on); }
__attribute__((used)) inline void otherHold(SolidPart* part, const std::shared_ptr<Joint>& joint, int index, const HoldFlags& flags) { part->hold(joint, index, flags); }
}}
