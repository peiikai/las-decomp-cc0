// 0x06f84d0 _ZNK15DerivedTypeInfoI12Type_1cb1280E9isDerivedEPK8TypeInfo
// 0x06f8560 _ZN12Type_1cb12809checkTypeEPK8TypeInfo
// 0x06fb0b0 _ZNK12Type_1cb12806isTypeEPK8TypeInfo
// 0x06fb0c0 _ZNK12Type_1cb12808typeInfoEv
// 0x06fb120 _ZN12Type_1cb128012registerSelfEv
// 0x06fb1d0 _Z6lockAsI12Type_1cb128011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x06fb330 _ZNSt3__110shared_ptrI12Type_1cb1280ED2Ev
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

struct Type_1cb1280 : Type_1cab400 {
    Type_1cb1280();
    TYPE_INFO(Type_1cb1280, Type_1cab400);
    REGISTER_SELF(Type_1cb1280, NoList)
};

Type_1cb1280::Type_1cb1280() {}
