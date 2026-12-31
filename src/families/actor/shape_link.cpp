// build: lto ../lib/manager.cpp
// flags: -g
// A behavior that knows a shape of another object and looks something up in it once. Names are guesses.
#define BaseObject LinkObject   // the common base class, under another name: its counts are not those of the other behaviors
#include "lib/behavior.h"
#include "../lib/base_object.cpp"

struct LinkedShape; struct ShapePart;
struct ShapeLink : Behavior {                                        // vtable 0x1c49b90
    ShapeLink(const Place& place, const std::shared_ptr<LinkedShape>& shape) : Behavior(place), mShape(shape) { mPart = look(); }
    ~ShapeLink() override;
    void onActiveChanged() override;
    ShapePart* look();                                               // 0x1056040
    std::weak_ptr<LinkedShape> mShape;                               // 0x58
    ShapePart* mPart = nullptr;                                      // 0x68
    bool mIsOn = false;                                              // 0x70
};
// family 0x1055e70 _ZN9ShapeLinkC2ERKN8Behavior5PlaceERKNSt3__110shared_ptrI11LinkedShapeEE
__attribute__((used)) void construct(void* p, const Behavior::Place& place, const std::shared_ptr<LinkedShape>& shape) { new (p) ShapeLink(place, shape); new (p) Behavior(place); }
__attribute__((used)) void constructBare(void* p, const Behavior::Place& place) { new (p) ShapeLink(place, nullptr); }
