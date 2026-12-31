// 0x059d5a0 _ZNK12Type_1cb02d06isTypeEPK8TypeInfo
// 0x059d5b0 _ZNK12Type_1cb02d08typeInfoEv
// 0x059d610 _ZN12Type_1cb02d012registerSelfEv
// 0x059dfb0 _Z6lockAsI12Type_1cb02d011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x059e110 _ZNSt3__110shared_ptrI12Type_1cb02d0ED2Ev
// 0x059e170 _ZN12Type_1cb02d09checkTypeEPK8TypeInfo
// 0x05a5a50 _ZNK15DerivedTypeInfoI12Type_1cb02d0E9isDerivedEPK8TypeInfo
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

struct Type_1cb02d0 : Type_1cab400 {
    Type_1cb02d0();
    TYPE_INFO(Type_1cb02d0, Type_1cab400);
    REGISTER_SELF(Type_1cb02d0, NoList)
};

Type_1cb02d0::Type_1cb02d0() {}
