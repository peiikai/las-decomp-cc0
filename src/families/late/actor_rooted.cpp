// Set-up of an object whose model hangs on a "Root" part. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/SetUp.h"
#define USED __attribute__((used))

KEPT_POINTER(field::Self<18>)
KEPT_POINTER(field::Part<18>)
// ---- one number for each function
namespace field {
struct Thing18 : Object {};                                         // the class of the pointers that are tested
struct Root18 : Thing18 {};
struct Before18;
void rootInto18(NOESCAPE std::shared_ptr<Root18>* out, Node* parent, NOESCAPE const Name& name, std::shared_ptr<Before18> before);
MAKER std::shared_ptr<Root18> addRoot18(Node* parent, const Name& name, const std::shared_ptr<Before18>& before) {              // 0x0020d10, a stand-in
    std::shared_ptr<Root18> made;
    if (!parent->hasChildNamed(name)) rootInto18(&made, parent, name, before);
    return made;
}
void partInto18(NOESCAPE std::shared_ptr<Part<18>>* out, Node* parent, NOESCAPE const Name& name, const std::shared_ptr<Root18>& root);
MAKER std::shared_ptr<Part<18>> addTo18(Node* parent, const Name& name, const std::shared_ptr<Root18>& root) { std::shared_ptr<Part<18>> made; partInto18(&made, parent, name, root); return made; }       // 0x0c918f0
inline bool isThere18(std::shared_ptr<Thing18> p) { return p && !(p->mFlags & ObjectFlags::cDead); }
struct Rooted18 : Self<18> {
    std::shared_ptr<PartBase<18>> mPart;                            // 0x2a8
    void setUp();
};
// family 0x0c90bc0 _ZN5field8Rooted185setUpEv
USED void Rooted18::setUp() {
    std::shared_ptr<Root18> root = addRoot18(this, Name("Root", 4), nullptr);
    if (!isThere18(root)) {
        destroy(this);
        return;
    }
    std::shared_ptr<Self<18>> self = selfOf<Self<18>>(weak_from());
    std::shared_ptr<Init<18>> init = addDeferredInit<18>(this, Name("DeferredInit", 12));
    mPart = addTo18(this, Name("Npc", 3), root);
    if (!mPart) {
        destroy(this);
        return;
    }
    After<Loaded<18>>::end(mPart->mLoading, Begin<18>{self, init});
}
}
