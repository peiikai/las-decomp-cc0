// Lambdas stored in std::function: the compiler writes the same seven functions for each one in the game.
#include <functional>
#include <memory>

namespace per {
struct Owner { void run(); };                       // stands for whatever class each copy captures
void body(const std::weak_ptr<Owner>&);
struct WeakCall { std::weak_ptr<Owner> owner; void operator()() const { body(owner); } };
struct SharedCall { std::shared_ptr<Owner> owner; void operator()() const { owner->run(); } };
struct ThisCall { Owner* owner; void operator()() const { owner->run(); } };
}

std::function<void()> makeWeak(const std::weak_ptr<per::Owner>& p) { return per::WeakCall{p}; }
std::function<void()> makeShared(const std::shared_ptr<per::Owner>& p) { return per::SharedCall{p}; }
std::function<void()> makeThis(per::Owner* p) { return per::ThisCall{p}; }


// Matched against the game (one address of each family):
// family 0x0065d70 _ZNKSt3__110__function6__funcIN3per8WeakCallENS_9allocatorIS3_EEFvvEE7__cloneEv
// family 0x0fd38f0 _ZNSt3__110__function6__funcIN3per10SharedCallENS_9allocatorIS3_EEFvvEE18destroy_deallocateEv
