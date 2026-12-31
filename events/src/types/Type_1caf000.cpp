// 0x0338fd0 _ZNK15DerivedTypeInfoI12Type_1caf000E9isDerivedEPK8TypeInfo
// 0x0339020 _ZN12Type_1caf00014staticTypeInfoEv
// 0x06b8530 _ZNK12Type_1caf0006isTypeEPK8TypeInfo
// 0x06b86b0 _ZNK12Type_1caf0008typeInfoEv
// 0x06b86d0 _ZN12Type_1caf00012registerSelfEv
// 0x06b9070 _Z6lockAsI12Type_1caf00011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x06b91a0 _ZNSt3__110shared_ptrI12Type_1caf000ED2Ev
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

struct Type_1caf000 : Type_1cab400 {
    Type_1caf000();
    TYPE_INFO(Type_1caf000, Type_1cab400);
    REGISTER_SELF(Type_1caf000, NoList)
};

Type_1caf000::Type_1caf000() {}
