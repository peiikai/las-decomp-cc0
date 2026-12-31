// The part of an item in the field that shows its model, like item_parts.cpp, for the classes whose functions had other run counts: each has a
// number of its own. Names are guesses.
// build: lto ../engine/signal.cpp
#include "actor/Part.h"
#include "engine/Signal.h"

namespace per {
struct Shown;
template <int N> struct alignas(16) BasePart : PartOf<N> {             // 0x300 bytes
    virtual ~BasePart();                         // 0x0944b50
    char _88[0x300 - 0x88];
};
template <int N> struct ItemPart : BasePart<N> {                  // vtable 0x1bc9d50
    using Made = ItemPart;
    ItemPart(const NodeArg<ParentOf<N>>& arg, const View& name);              // 0x08c3f10
    ~ItemPart() {}
    engine::Signal<void(Shown*)> mSignal;        // 0x300
};
struct Thing;
template <int N> struct BlinkPart : ItemPart<N> {                    // vtable 0x1bc60d0
    BlinkPart(const NodeArg<ParentOf<N>>& arg, const View& name) : ItemPart<N>(arg, name) {}
    ~BlinkPart() {}
    std::shared_ptr<Thing> _358, _368;
    int _378 = 0; float _37c = 15; int _380 = 0;
};
template <int N> struct SpinPart : BlinkPart<N> {                    // vtable 0x1bc5290
    SpinPart(const NodeArg<ParentOf<N>>& arg, const View& name) : BlinkPart<N>(arg, name) {}
    ~SpinPart() {}
    bool _384 = true;
    std::weak_ptr<Thing> _388;
};
template <int N> struct GoldenLeafPart : ItemPart<N> { GoldenLeafPart(const NodeArg<ParentOf<N>>& arg) : ItemPart<N>(arg, "ItemGoldenLeaf") {} ~GoldenLeafPart() {} };
template <int N> struct HoneycombPart : ItemPart<N> { HoneycombPart(const NodeArg<ParentOf<N>>& arg) : ItemPart<N>(arg, "ItemHoneycomb") {} ~HoneycombPart() {} };
template <int N> struct RecoveryHeartPart : BlinkPart<N> { RecoveryHeartPart(const NodeArg<ParentOf<N>>& arg) : BlinkPart<N>(arg, "ItemRecoveryHeart") {} ~RecoveryHeartPart() {} };
template <int N> struct SecretSeashellPart : ItemPart<N> {
    SecretSeashellPart(const NodeArg<ParentOf<N>>& arg) : ItemPart<N>(arg, "ItemSecretSeashell") {} ~SecretSeashellPart() {}
    std::shared_ptr<Thing> _358;
};
template <int N> struct TimedPart : BlinkPart<N> {                   // vtable 0x1bcb8d8
    TimedPart(const NodeArg<ParentOf<N>>& arg, const View& name, void* o) : BlinkPart<N>(arg, name), _3c8(o) {} ~TimedPart() {}
    std::shared_ptr<Thing> _388, _398, _3a8, _3b8;
    void* _3c8;
};

template <class T> struct FieldItem : Node {     // T: the class of the part
    char _88[0x2a8 - 0x88];
    char mModel[0x20];                           // 0x2a8, guess
    size_t mModelLength;                         // 0x2c8
    char _2d0[0x318 - 0x2d0];
    std::shared_ptr<typename T::Made> mPart;     // 0x318
    void* _328;
    std::shared_ptr<typename T::Made> makePart(const Name& name) { return appendPart<T>(this, name, View(mModel, mModelLength)); }
    std::shared_ptr<typename T::Made> makeOwnPart(const Name& name) { return appendPart<T>(this, name); }
    std::shared_ptr<typename T::Made> makeTimedPart(const Name& name) {
        mPart = appendPart<T>(this, name, View(mModel, mModelLength), _328);
        return mPart;
    }
};
// family 0x08891f0 _ZN3per9FieldItemINS_8SpinPartILi131EEEE8makePartERK4Name
template __attribute__((used)) std::shared_ptr<ItemPart<131>> FieldItem<SpinPart<131>>::makePart(const Name&);
// family 0x0890120 _ZN3per9FieldItemINS_9BlinkPartILi132EEEE8makePartERK4Name
template __attribute__((used)) std::shared_ptr<ItemPart<132>> FieldItem<BlinkPart<132>>::makePart(const Name&);
// family 0x08a6820 _ZN3per9FieldItemINS_14GoldenLeafPartILi133EEEE11makeOwnPartERK4Name
template __attribute__((used)) std::shared_ptr<ItemPart<133>> FieldItem<GoldenLeafPart<133>>::makeOwnPart(const Name&);
// family 0x08a9760 _ZN3per9FieldItemINS_13HoneycombPartILi134EEEE11makeOwnPartERK4Name
template __attribute__((used)) std::shared_ptr<ItemPart<134>> FieldItem<HoneycombPart<134>>::makeOwnPart(const Name&);
// family 0x08b1230 _ZN3per9FieldItemINS_17RecoveryHeartPartILi135EEEE11makeOwnPartERK4Name
template __attribute__((used)) std::shared_ptr<ItemPart<135>> FieldItem<RecoveryHeartPart<135>>::makeOwnPart(const Name&);
// family 0x08b3bc0 _ZN3per9FieldItemINS_18SecretSeashellPartILi136EEEE11makeOwnPartERK4Name
template __attribute__((used)) std::shared_ptr<ItemPart<136>> FieldItem<SecretSeashellPart<136>>::makeOwnPart(const Name&);
// family 0x08d6d10 _ZN3per9FieldItemINS_9TimedPartILi137EEEE13makeTimedPartERK4Name
template __attribute__((used)) std::shared_ptr<ItemPart<137>> FieldItem<TimedPart<137>>::makeTimedPart(const Name&);
// family 0x08b8420 _ZN3per9FieldItemINS_8ItemPartILi138EEEE8makePartERK4Name
template __attribute__((used)) std::shared_ptr<ItemPart<138>> FieldItem<ItemPart<138>>::makePart(const Name&);
}
