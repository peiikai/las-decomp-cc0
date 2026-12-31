// 0x0683350 _ZNK15DerivedTypeInfoI12Type_1cb0de0E9isDerivedEPK8TypeInfo
// 0x06833a0 _ZN12Type_1cb0de014staticTypeInfoEv
// 0x068b270 _ZNK12Type_1cb0de06isTypeEPK8TypeInfo
// 0x068b3f0 _ZNK12Type_1cb0de08typeInfoEv
// 0x068b410 _ZN12Type_1cb0de012registerSelfEv
// 0x068b6e0 _Z6lockAsI12Type_1cb0de011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x068b810 _ZNSt3__110shared_ptrI12Type_1cb0de0ED2Ev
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

struct Type_1cb0de0 : Type_1cab400 {
    Type_1cb0de0();
    TYPE_INFO(Type_1cb0de0, Type_1cab400);
    REGISTER_SELF(Type_1cb0de0, NoList)
};

Type_1cb0de0::Type_1cb0de0() {}
