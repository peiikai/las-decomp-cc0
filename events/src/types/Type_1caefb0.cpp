// 0x0331b60 _ZNK12Type_1caefb06isTypeEPK8TypeInfo
// 0x0331ce0 _ZNK12Type_1caefb08typeInfoEv
// 0x0331d00 _ZN12Type_1caefb012registerSelfEv
// 0x03326a0 _Z6lockAsI12Type_1caefb011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x03327d0 _ZNSt3__110shared_ptrI12Type_1caefb0ED2Ev
// 0x0332830 _ZN12Type_1caefb014staticTypeInfoEv
// 0x03366d0 _ZNK15DerivedTypeInfoI12Type_1caefb0E9isDerivedEPK8TypeInfo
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

struct Type_1caefb0 : Type_1cab400 {
    Type_1caefb0();
    TYPE_INFO(Type_1caefb0, Type_1cab400);
    REGISTER_SELF(Type_1caefb0, NoList)
};

Type_1caefb0::Type_1caefb0() {}
