// Items without a class of their own, as in items.cpp of the actor families: the three whose name has a length of its own.
// build: lto
#include "actor/ItemKind.h"
#include "actor/Thing.h"

namespace per {
bool isKnown(const char* part);                 // 0x08b6710, asks something about the settings from 0x180 on
struct ItemState;
ItemState* findState(ItemKind kind, bool known);                                                               // 0x08d2b80
struct alignas(16) PlainItem : Object {
    // 0x08b6880. The game's compiler saw that it does not keep the address of the name; noescape says so.
    PlainItem(const PlacedArg& arg, __attribute__((noescape)) const View& name, ItemKind kind, int count, ItemState* state);
    PlainItem(const PlacedArg& arg, const char* name, ItemKind kind, int count)
        : PlainItem(arg, View(name), kind, count, findState(kind, isKnown(arg.mSettings._0 + 0x180))) {}
    virtual ~PlainItem();
    char _44[0x320 - 0x50];
};
}

#define ITEM(Name_) \
    __attribute__((used)) std::shared_ptr<Object> create##Name_(const std::shared_ptr<World>& world, const per::Param* param) { \
        auto& factory = ThingFactory::instance(); \
        return factory.create<per::PlainItem>(param, world, Name(per::nameOf(param).name), "Item" #Name_, ItemKind::Name_, 1); \
    }

// family 0x08bbff0 _Z9createBowRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x08bc140 _ZN12ThingFactory6createIN3per9PlainItemEJA8_c8ItemKindiEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS6_I5WorldEERK4NameDpRKT0_
// family 0x08bc610 _ZN3per5buildINS_9PlainItemEJA8_c8ItemKindiEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x08bc6c0 _ZN3per11buildSharedINS_9PlainItemEJA8_c8ItemKindiEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
ITEM(Bow)
// family 0x08c1790 _Z19createMermaidsScaleRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x08c18e0 _ZN12ThingFactory6createIN3per9PlainItemEJA18_c8ItemKindiEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS6_I5WorldEERK4NameDpRKT0_
// family 0x08c1db0 _ZN3per5buildINS_9PlainItemEJA18_c8ItemKindiEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x08c1e60 _ZN3per11buildSharedINS_9PlainItemEJA18_c8ItemKindiEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
ITEM(MermaidsScale)
// family 0x08c2a60 _Z23createPanelDungeonPieceRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x08c2bb0 _ZN12ThingFactory6createIN3per9PlainItemEJA22_c8ItemKindiEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS6_I5WorldEERK4NameDpRKT0_
// family 0x08c3080 _ZN3per5buildINS_9PlainItemEJA22_c8ItemKindiEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x08c3130 _ZN3per11buildSharedINS_9PlainItemEJA22_c8ItemKindiEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
ITEM(PanelDungeonPiece)
