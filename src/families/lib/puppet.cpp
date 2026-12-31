// build: lto manager.cpp base_object.cpp
// flags: -g
// The constructor of the models that are moved by the names of their motions (lib/puppet.h). Names are guesses.
// The constructor does NOT match yet (0xf3f20 has 3696 bytes, this 3700): the block that copies the stage for the third closure works out an address
// on the stack once more. It has no line of its own for that reason; the makers in makers_puppets.cpp need its body in their link.
#include "lib/puppet.h"

namespace per {
struct Pose { ~Pose(); void* _0; };
struct Bones { ~Bones(); void* _0; };
template <class U> Pose play(const std::shared_ptr<Stage>& stage, const std::shared_ptr<U>& user, NameRef name, float speed);                       // 0xf61b0
template <class U> void blend(const std::shared_ptr<Stage>& stage, const std::shared_ptr<U>& user, NameRef name, float speed, bool loops, float time);  // 0xf5990
Bones find(const std::shared_ptr<Stage>& stage, NameRef name);
inline bool isAlive(std::shared_ptr<Being> p) { return p && !(p->mFlags & BaseObject::cDead); }

template <class U> Puppet::Puppet(const Place& place, const NameRef& model, const NameRef& motion, const std::shared_ptr<Stage>& stage, const std::shared_ptr<U>& user)
    : Behavior(place), mModel(model), mMotion(motion) {
    if (!stage || !isAlive(user)) return;
    mPlay = [stage, user](NameRef name, float speed) { return play(stage, user, name, speed); };
    mBlend = [stage, user](NameRef name, float speed, bool loops, float time) { blend(stage, user, name, speed, loops, time); };
    mFind = [stage](NameRef name) { return find(stage, name); };
}
template Puppet::Puppet(const Place&, const NameRef&, const NameRef&, const std::shared_ptr<Stage>&, const std::shared_ptr<User>&);
template Puppet::Puppet(const Place&, const NameRef&, const NameRef&, const std::shared_ptr<Stage>&, const std::shared_ptr<Visitor>&);
#define KEEP __attribute__((used))
// Some callers, so that the parts stay functions.
KEEP void exchange(Puppet& a, Puppet& b) { a.mPlay.swap(b.mPlay); a.mBlend.swap(b.mBlend); a.mFind.swap(b.mFind); }
KEEP void exchangeAgain(Puppet& a, Puppet& b) { b.mPlay.swap(a.mPlay); b.mBlend.swap(a.mBlend); b.mFind.swap(a.mFind); }
template <class U> KEEP void construct(void* p, const Behavior::Place& place, const NameRef& name, const std::shared_ptr<Stage>& stage, const std::shared_ptr<U>& user) { new (p) Puppet(place, name, name, stage, user); }
template void construct(void*, const Behavior::Place&, const NameRef&, const std::shared_ptr<Stage>&, const std::shared_ptr<User>&);
template <class U> KEEP void constructBare(void* p, const Behavior::Place& place, const NameRef& name, const std::shared_ptr<Stage>& stage) { new (p) Puppet(place, name, name, stage, std::shared_ptr<U>()); new (p) Behavior(place); }
template void constructBare<User>(void*, const Behavior::Place&, const NameRef&, const std::shared_ptr<Stage>&);
template void constructBare<Visitor>(void*, const Behavior::Place&, const NameRef&, const std::shared_ptr<Stage>&);
}
