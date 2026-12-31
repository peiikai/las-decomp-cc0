// 0x06f56c0 _ZNK12Type_1cb12606isTypeEPK8TypeInfo
// 0x06f57b0 _ZNK12Type_1cb12608typeInfoEv
// 0x06f5810 _ZN12Type_1cb126012registerSelfEv
// 0x06f69a0 _Z6lockAsI12Type_1cb126011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x06f8440 _ZNK15DerivedTypeInfoI12Type_1cb1270E9isDerivedEPK8TypeInfo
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
};

struct Type_1cb1270 : Type_1cb1280 {
    Type_1cb1270() {}
    TYPE_INFO(Type_1cb1270, Type_1cb1280);
};

struct Type_1cb1260 : Type_1cb1270 {
    Type_1cb1260();
    TYPE_INFO(Type_1cb1260, Type_1cb1270);
    REGISTER_SELF(Type_1cb1260, NoList)
};

Type_1cb1260::Type_1cb1260() {}
