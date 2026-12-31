// 0x05d9980 _ZNK12Type_1cb07906isTypeEPK8TypeInfo
// 0x05d9b00 _ZNK12Type_1cb07908typeInfoEv
// 0x05d9b20 _ZN12Type_1cb079012registerSelfEv
// 0x05da4c0 _Z6lockAsI12Type_1cb079011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x05da5f0 _ZNSt3__110shared_ptrI12Type_1cb0790ED2Ev
// 0x05da650 _ZN12Type_1cb079014staticTypeInfoEv
// 0x05e0530 _ZNK15DerivedTypeInfoI12Type_1cb0790E9isDerivedEPK8TypeInfo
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

struct Type_1cb0790 : Type_1cab400 {
    Type_1cb0790();
    TYPE_INFO(Type_1cb0790, Type_1cab400);
    REGISTER_SELF(Type_1cb0790, NoList)
};

Type_1cb0790::Type_1cb0790() {}
