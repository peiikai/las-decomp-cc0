#pragma once
#include "game/SceneObject.h"
#include "nn/Vector3f.h"
#include <cstdint>
#include <functional>
#include <memory>

// What touches what. The physics library asks the functions here for every pair. Names are guesses.

// The four words that the library keeps for every shape.
struct CollisionFilter {
    enum : unsigned { NOTHING = 1 };  // mKind: touches nothing

    CollisionFilter() {}
    bool touches(const CollisionFilter& other) const { return (1u << mLayer) & other.mMask; }

    void addMask(unsigned mask) { mLayers |= mask << 5; }
    void setLayer(unsigned layer) { mLayers = (mLayers & ~0x1f) | layer; }
    void removeMask(unsigned mask) { mLayers &= ~(mask << 5); }
    void limitMask(unsigned mask) { mLayers &= mask << 5 | 0x1f; }

    union {
        struct {
            unsigned mLayer : 5;
            unsigned mMask : 27;  // the layers that this one touches
        };
        unsigned mLayers;
    };
    unsigned mGroup;      // shapes of one group do not touch each other
    unsigned mUser;
    unsigned mKind : 31;
    unsigned mFlag : 1;
};

// The same four words as a search in the world uses them.
struct QueryWords {
    explicit QueryWords(unsigned layers) : mLayers(layers), _4(0), _8(0), _c(0) {}
    unsigned mLayers, _4, _8, _c;
};
unsigned queryMask(unsigned kind);                                // 0x0829c60
void setQueryMask(const struct ShapeRef& shape, unsigned kind);    // 0x0829df0

// The part of the library's shape that is needed here.
struct PhysicsShape {
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48(); virtual void v50(); virtual void v58();
    virtual void v60(); virtual void v68(); virtual void v70(); virtual void v78(); virtual void v80(); virtual void v88();
    virtual void setQueryFilter(const QueryWords& filter);  // 0x90
    virtual void v98(); virtual void va0(); virtual void va8(); virtual void vb0();
    virtual CollisionFilter getFilter() const;  // 0xb8
};

// What the library shall do with a pair, and what it shall report.
struct FilterFlags {
    FilterFlags(int value) : mBits(value) {}
    FilterFlags(const FilterFlags& other) : mBits(other.mBits) {}
    uint16_t mBits;
};
struct PairFlags {
    PairFlags& operator=(int value) {
        mBits = value;
        return *this;
    }
    uint16_t mBits;
};

// A pointer to a shape that is given on by reference.
struct ShapeRef {
    PhysicsShape* mShape;
};

struct BodyShape {
    struct Data {
        char _00[0x18];
        PhysicsShape* mShape;  // 0x18
    };
    unsigned layer() const { return mData->mShape->getFilter().mLayer; }
    CollisionFilter filter() const { return mData->mShape->getFilter(); }
    unsigned mask() const { return mData->mShape->getFilter().mMask; }
    Data* mData;
};

// Called when something touches a body. The argument is not known, only that the type is not void().
struct Touch;
typedef std::function<void(const Touch&)> TouchFunction;

// Something that takes part in the physics.
class Body : public SceneObject {
public:
    virtual void v80(); virtual void v88(); virtual void v90();
    virtual void setFilter(int index, const CollisionFilter& filter) noexcept;  // 0x98
    virtual void va0();
    virtual void setActive(bool active);    // 0xa8
    virtual bool isActive();                // 0xb0
    virtual unsigned countShapes() noexcept;              // 0xb8
    virtual BodyShape* getShape(int index);  // 0xc0

    CollisionFilter filter(int index) noexcept { return getShape(index)->filter(); }
};

// The body of a character.
class CharacterBody : public Body {
public:
    // The functions that are called when something touches the body.
    struct Listeners {
        virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18();
        virtual int add(const TouchFunction& function);  // 0x20
        virtual void remove(int listener);               // 0x28
    };
    void allow(bool value) { _1c4 = value; }

    char _00b0[0x100];
    nn::util::Vector3f mSpeed;  // 0x1b0
    char _01c0[4];
    bool _1c4;
    char _01c5[0xeec3];
    Listeners* mListeners;  // 0xf088
};

// The bit of the body's layer.
unsigned layerBit(std::shared_ptr<CharacterBody> body) noexcept;  // 0x07d4500

// The layers that a body touches.
struct LayerMask {
    LayerMask() {}
    LayerMask(unsigned mask) : mMask(mask) {}
    LayerMask(const LayerMask& other) : mMask(other.mMask) {}
    unsigned mMask;
};
LayerMask touchedMask(std::shared_ptr<Body> body) noexcept;  // 0x07cb4b0

void setLayer(std::shared_ptr<Body> body, unsigned bit) noexcept;  // 0x07d4f90
void setDefeatedLayer(std::shared_ptr<Body> body) noexcept;        // 0x07d0d90
void addLayers(std::shared_ptr<CharacterBody> body, unsigned layers) noexcept;  // 0x0757e40
void addToMask(std::shared_ptr<Body> body, LayerMask mask) noexcept;  // 0x07cbcf0

// A body that is switched off for a while.
struct SwitchedOffBody {
    SwitchedOffBody(const std::shared_ptr<CharacterBody>& body, TouchFunction onTouch);  // 0x07d40f0
    void switchOn();  // 0x07d0c70, in a layer of its own
    void restore();   // 0x07d4e40

    std::shared_ptr<CharacterBody> mBody;  // 0x00
    unsigned mLayerBit;           // 0x10
    int mListener;                // 0x14
};

// Two moving characters.
struct Controller {
    char _00[0x38];
    struct Shape {
        char _00[0x28];
        BodyShape::Data* mData;  // 0x28
    };
    Shape* mBody;  // 0x38
};
class ControllerFilter {
public:
    virtual ~ControllerFilter() {}
    virtual bool filter(const Controller& a, const Controller& b);  // 0x0829b00
};

// For rays.
class QueryFilter {
public:
    virtual int preFilter(const CollisionFilter& filter, const PhysicsShape* shape, const void* actor, unsigned short& flags);  // 0x0829a60
};
