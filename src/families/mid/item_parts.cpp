// The part of an item in the field that shows its model: a virtual function of each item class makes it. Names are guesses.
// build: lto ../engine/signal.cpp
#include "actor/Part.h"
#include "engine/Signal.h"

namespace per {
struct Shown;
struct alignas(16) BasePart : Part {             // 0x300 bytes
    virtual ~BasePart();                         // 0x0944b50
    char _88[0x300 - 0x88];
};
struct ItemPart : BasePart {                     // vtable 0x1bc9d50
    ItemPart(const NodeArg<Parent>& arg, const View& name);              // 0x08c3f10
    ~ItemPart() {}
    engine::Signal<void(Shown*)> mSignal;        // 0x300
};
struct Thing;
struct BlinkPart : ItemPart {                    // vtable 0x1bc60d0
    BlinkPart(const NodeArg<Parent>& arg, const View& name) : ItemPart(arg, name) {}
    ~BlinkPart() {}
    std::shared_ptr<Thing> _358, _368;
    int _378 = 0; float _37c = 15; int _380 = 0;
};
struct SpinPart : BlinkPart {                    // vtable 0x1bc5290
    SpinPart(const NodeArg<Parent>& arg, const View& name) : BlinkPart(arg, name) {}
    ~SpinPart() {}
    bool _384 = true;
    std::weak_ptr<Thing> _388;
};
struct PlainPart : ItemPart { PlainPart(const NodeArg<Parent>& arg, const View& name) : ItemPart(arg, name) {} ~PlainPart() {} };          // vtable 0x1bc6b78
struct GoldenLeafPart : ItemPart { GoldenLeafPart(const NodeArg<Parent>& arg) : ItemPart(arg, "ItemGoldenLeaf") {} ~GoldenLeafPart() {} };
struct HoneycombPart : ItemPart { HoneycombPart(const NodeArg<Parent>& arg) : ItemPart(arg, "ItemHoneycomb") {} ~HoneycombPart() {} };
struct SleepyMushroomPart : ItemPart { SleepyMushroomPart(const NodeArg<Parent>& arg) : ItemPart(arg, "ItemSleepyMushroom") {} ~SleepyMushroomPart() {} };
struct RecoveryHeartPart : BlinkPart { RecoveryHeartPart(const NodeArg<Parent>& arg) : BlinkPart(arg, "ItemRecoveryHeart") {} ~RecoveryHeartPart() {} };
struct SecretSeashellPart : ItemPart {
    SecretSeashellPart(const NodeArg<Parent>& arg) : ItemPart(arg, "ItemSecretSeashell") {} ~SecretSeashellPart() {}
    std::shared_ptr<Thing> _358;
};
struct TimedPart : BlinkPart {                   // vtable 0x1bcb8d8
    TimedPart(const NodeArg<Parent>& arg, const View& name, void* o) : BlinkPart(arg, name), _3c8(o) {} ~TimedPart() {}
    std::shared_ptr<Thing> _388, _398, _3a8, _3b8;
    void* _3c8;
};

template <class T> struct FieldItem : Node {     // T: the class of the part
    char _88[0x2a8 - 0x88];
    char mModel[0x20];                           // 0x2a8, guess
    size_t mModelLength;                         // 0x2c8
    char _2d0[0x328 - 0x2d0];
    void* _328;
    std::shared_ptr<ItemPart> makePart(const Name& name) { return appendPart<T>(this, name, View(mModel, mModelLength)); }
    std::shared_ptr<ItemPart> makeOwnPart(const Name& name) { return appendPart<T>(this, name); }
    std::shared_ptr<ItemPart> makeTimedPart(const Name& name) { return appendPart<T>(this, name, View(mModel, mModelLength), _328); }
};
// OPEN: 0x08891f0 _ZN3per9FieldItemINS_8SpinPartEE8makePartERK4Name
template __attribute__((used)) std::shared_ptr<ItemPart> FieldItem<SpinPart>::makePart(const Name&);
// OPEN: 0x0890120 _ZN3per9FieldItemINS_9BlinkPartEE8makePartERK4Name
template __attribute__((used)) std::shared_ptr<ItemPart> FieldItem<BlinkPart>::makePart(const Name&);
// family 0x089e970 _ZN3per9FieldItemINS_9PlainPartEE8makePartERK4Name
template __attribute__((used)) std::shared_ptr<ItemPart> FieldItem<PlainPart>::makePart(const Name&);
// OPEN: 0x08a6820 _ZN3per9FieldItemINS_14GoldenLeafPartEE11makeOwnPartERK4Name
template __attribute__((used)) std::shared_ptr<ItemPart> FieldItem<GoldenLeafPart>::makeOwnPart(const Name&);
// OPEN: 0x08a9760 _ZN3per9FieldItemINS_13HoneycombPartEE11makeOwnPartERK4Name
template __attribute__((used)) std::shared_ptr<ItemPart> FieldItem<HoneycombPart>::makeOwnPart(const Name&);
// OPEN: 0x08b1230 _ZN3per9FieldItemINS_17RecoveryHeartPartEE11makeOwnPartERK4Name
template __attribute__((used)) std::shared_ptr<ItemPart> FieldItem<RecoveryHeartPart>::makeOwnPart(const Name&);
// OPEN: 0x08b3bc0 _ZN3per9FieldItemINS_18SecretSeashellPartEE11makeOwnPartERK4Name
template __attribute__((used)) std::shared_ptr<ItemPart> FieldItem<SecretSeashellPart>::makeOwnPart(const Name&);
// family 0x08c9880 _ZN3per9FieldItemINS_18SleepyMushroomPartEE11makeOwnPartERK4Name
template __attribute__((used)) std::shared_ptr<ItemPart> FieldItem<SleepyMushroomPart>::makeOwnPart(const Name&);
// OPEN: 0x08d6d10 _ZN3per9FieldItemINS_9TimedPartEE13makeTimedPartERK4Name
template __attribute__((used)) std::shared_ptr<ItemPart> FieldItem<TimedPart>::makeTimedPart(const Name&);
}
