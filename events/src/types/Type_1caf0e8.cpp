// 0x0358220 _ZNK12Type_1caf0e86isTypeEPK8TypeInfo
// 0x03583a0 _ZNK12Type_1caf0e88typeInfoEv
// 0x03583c0 _ZN12Type_1caf0e812registerSelfEv
// 0x0358d60 _Z6lockAsI12Type_1caf0e811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0358e90 _ZNSt3__110shared_ptrI12Type_1caf0e8ED2Ev
// 0x0358ef0 _ZN12Type_1caf0e814staticTypeInfoEv
// 0x035a050 _ZNK15DerivedTypeInfoI12Type_1caf0e8E9isDerivedEPK8TypeInfo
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

struct Type_1caf0e8 : Type_1cab400 {
    Type_1caf0e8();
    TYPE_INFO(Type_1caf0e8, Type_1cab400);
    REGISTER_SELF(Type_1caf0e8, NoList)
};

Type_1caf0e8::Type_1caf0e8() {}
