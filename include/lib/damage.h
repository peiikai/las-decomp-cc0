// The collision component through which an actor is hurt. The strings call it "DamageColComp"; the other names are guesses.
// Include "actor/std.h" first; the source must be built with LTO.
#pragma once
#include "actor/Factory.h"
#include <vector>

// A collision shape as the game hands it around: a kind and a pointer to the shape's own data behind it.
struct Shape {
    enum Kind : unsigned char { cSphere, cPlane, cCapsule, cBox };
    Shape(Kind kind) : mKind(kind) {}
    virtual ~Shape() {}
    Kind mKind;                                  // 0x8
    void* mData;                                 // 0x10
};
struct SphereShape : Shape {                     // vtable 0x1c50b98
    SphereShape(float radius) : Shape(cSphere), mSphere() { mData = &mSphere; mSphere.radius = radius; }
    struct Sphere { int kind; float radius; } mSphere;            // 0x18, like PxSphereGeometry
};

struct Body : Node {};                          // the part of the actor that moves; its class is not known
struct ColliderSettings;                         // a table in the actor's own source file: flags and scale factors
struct ShapeEntry { char _0[0xa0]; };

struct ColliderParams {                          // vtable 0x1b5b828
    ColliderParams(std::shared_ptr<Node> owner, const ColliderSettings* settings, std::shared_ptr<Body> node)
        : mSettings(settings), mNode(node), mOwner(owner), mIsTrigger(false) {}
    virtual ~ColliderParams() {}
    void addShape(const Shape& shape, const char* bone) noexcept;                // 0x00e0860
    void addShape(const Shape& shape) noexcept;                                  // 0x00df820: not at a bone

    const ColliderSettings* mSettings;           // 0x8
    std::weak_ptr<Node> mNode;                 // 0x10
    std::weak_ptr<Node> mOwner;                // 0x20
    std::vector<ShapeEntry> mShapes;             // 0x30
    bool mIsTrigger;                             // 0x48
};

// The same for a component with which an actor hurts others ("AtkColComp").
struct AttackSettings;
struct AttackParams {                            // vtable 0x1b5adc8
    AttackParams(std::shared_ptr<Node> owner, const AttackSettings* settings, std::shared_ptr<Body> node)
        : mSettings(settings), mNode(node), mOwner(owner) {}
    virtual ~AttackParams() {}
    void addShape(const Shape& shape, const char* bone) noexcept;         // 0x00cdae0

    const AttackSettings* mSettings;             // 0x8
    std::weak_ptr<Node> mNode;                   // 0x10
    std::weak_ptr<Node> mOwner;                  // 0x20
    std::vector<ShapeEntry> mShapes;             // 0x30
};

// Something that others can listen to.
template <class F> struct Event {
    virtual ~Event();
    virtual void v2(); virtual void v3();
    virtual void listen(const std::function<F>& call);                    // 0x20
};
