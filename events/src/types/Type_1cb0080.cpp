// 0x0554130 _ZNK12Type_1cb00806isTypeEPK8TypeInfo
// 0x0554220 _ZNK12Type_1cb00808typeInfoEv
// 0x0554280 _ZN12Type_1cb008012registerSelfEv
// 0x0554ba0 _Z6lockAsI12Type_1cb008011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0555300 _ZNK15DerivedTypeInfoI12Type_1cb0090E9isDerivedEPK8TypeInfo
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab400 : Type_1cab3e8 {
    Type_1cab400() {}
    TYPE_INFO(Type_1cab400, Type_1cab3e8);
};

struct Type_1cb0070 : Type_1cab400 {
    Type_1cb0070();
    TYPE_INFO(Type_1cb0070, Type_1cab400);
};

struct Type_1cb0090 : Type_1cb0070 {
    Type_1cb0090() {}
    TYPE_INFO(Type_1cb0090, Type_1cb0070);
};

struct Type_1cb0080 : Type_1cb0090 {
    Type_1cb0080();
    TYPE_INFO(Type_1cb0080, Type_1cb0090);
    REGISTER_SELF(Type_1cb0080, NoList)
};

Type_1cb0080::Type_1cb0080() {}
