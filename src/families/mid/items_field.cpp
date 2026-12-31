// Items that lie in the field and share a class: name and kind come as arguments, as in items.cpp of the actor families, but everything is in one function.
// The names of the items are the game's own; class names are guesses.
// build: lto
#define CREATE_INLINE
#include "actor/ItemKind.h"
#include "actor/World.h"

namespace per {
struct View { const char* mData; size_t mLength; View(const char* s) : mData(s), mLength(__builtin_strlen(s)) {} };
struct PlacedArg {                              // what World.h calls CreateArg
    NodeArg<World> mNode;                       // 0x000
    alignas(16) Settings mSettings;             // 0x030
    ~PlacedArg();                               // 0x00319f0
};
bool isKnown(const char* part);                   // 0x08b6710, asks something about the settings from 0x180 on
struct ItemState;
ItemState* findState(ItemKind kind, bool known) noexcept;                      // 0x08d2b80
struct alignas(16) BaseItem : Middle {
    // 0x08b6880. The game's compiler saw that it does not keep the address of the name; noescape says so.
    BaseItem(const PlacedArg& arg, __attribute__((noescape)) const View& name, ItemKind kind, int count, const ItemState* state);
    BaseItem(const PlacedArg& arg, const View& name, ItemKind kind, int count) : BaseItem(arg, name, kind, count, findState(kind, isKnown(arg.mSettings._0 + 0x180))) {}
    virtual ~BaseItem();
    char _44[0xa4 - 0x44];
    unsigned short mVisible : 1, : 15;          // 0x0a4, name unknown
    char _a6[0x311 - 0xa6];
    bool _311;                                  // 0x311
};
struct FieldItem : BaseItem {
    FieldItem(const PlacedArg& arg, const View& name, ItemKind kind, int count) : BaseItem(arg, name, kind, count) { _311 = false; mVisible = 0; }
    ~FieldItem() override;
};
struct AppleItem : FieldItem { using FieldItem::FieldItem; ~AppleItem() override; };                            // vtable 0x1bc50e0
struct RupeeItem : BaseItem {                   // vtable 0x1bc5f50
    RupeeItem(const PlacedArg& arg, const View& name, ItemKind kind, int count) : BaseItem(arg, name, kind, count) { _311 = false; mVisible = 0; }
    ~RupeeItem() override;
};
struct KeyItem : BaseItem { using BaseItem::BaseItem; ~KeyItem() override; };                                  // vtable 0x1bc69f8
template <class T, class... A> std::shared_ptr<T> makeWith(const Param* param, const NodeArg<World>& node, A&&... more) {
    PlacedArg arg{node, Settings(param)};
    return std::make_shared<T>(arg, more...);
}
}

#define ITEM(Class_, Name_) \
    __attribute__((used)) std::shared_ptr<Object> create##Name_(const std::shared_ptr<World>& world, const per::Param* param) { \
        return Factory<per::Class_>::instance().createWith(param, world, Name(per::nameOf(param).name), "Item" #Name_, ItemKind::Name_, 1); \
    }

// family 0x0888410 _Z11createAppleRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(AppleItem, Apple)
// family 0x088ba90 _Z16createGreenAppleRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(AppleItem, GreenApple)
// family 0x0895780 _Z16createRupeeGreenRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(RupeeItem, RupeeGreen)
// family 0x08a05c0 _Z14createSlimeKeyRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(KeyItem, SlimeKey)
