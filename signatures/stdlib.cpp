// Instantiations of common libc++ templates. `./run scan` looks for their machine code in the game.
// These identify library boilerplate; they are not decompiled source and do not count as matched.
#include <functional>
#include <memory>
#include <string>
#include <vector>
struct Actor { virtual void f(int); virtual ~Actor(); };
struct Big { long a[4]; };
extern void sink(int);

struct Lambdas {
    Actor* mActor;
    std::function<void()> f0; std::function<void(int)> f1; std::function<bool(void*)> f2; std::function<void(void*, void*)> f3;
    void capture_none(); void capture_this(); void capture_two(int); void capture_shared(std::shared_ptr<Actor>); void capture_weak(std::weak_ptr<Actor>);
    void capture_function(std::function<void()>);
};
void Lambdas::capture_none() { f0 = [] { sink(1); }; }
void Lambdas::capture_this() { f0 = [this] { mActor->f(1); }; }
void Lambdas::capture_two(int x) { f0 = [this, x] { mActor->f(x); }; }
void Lambdas::capture_shared(std::shared_ptr<Actor> p) { f0 = [p] { p->f(1); }; }
void Lambdas::capture_weak(std::weak_ptr<Actor> p) { f0 = [p] { if (auto q = p.lock()) q->f(1); }; }
void Lambdas::capture_function(std::function<void()> g) { f0 = [g] { g(); }; }

template class std::function<void()>;
template class std::shared_ptr<Actor>;
template class std::weak_ptr<Actor>;
template class std::unique_ptr<Actor>;
template class std::vector<int>;
template class std::vector<char>;
template class std::vector<void*>;
template class std::vector<Big>;
template class std::vector<std::shared_ptr<Actor>>;
template class std::vector<std::weak_ptr<Actor>>;
template class std::vector<std::function<void()>>;
template class std::vector<std::string>;
std::shared_ptr<Actor> makeActor() { return std::make_shared<Actor>(); }
std::shared_ptr<Big> makeBig() { return std::make_shared<Big>(); }
std::shared_ptr<Actor> adopt(Actor* a) { return std::shared_ptr<Actor>(a); }
