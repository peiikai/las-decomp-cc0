// 0x0189400 _ZNK12Type_1cae1e06isTypeEPK8TypeInfo
// 0x0189580 _ZNK12Type_1cae1e08typeInfoEv
// 0x01895a0 _ZN12Type_1cae1e012registerSelfEv
// 0x0189f40 _Z6lockAsI12Type_1cae1e011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x018a070 _ZNSt3__110shared_ptrI12Type_1cae1e0ED2Ev
// 0x018a0d0 _ZN12Type_1cae1e014staticTypeInfoEv
// 0x018e870 _ZNK15DerivedTypeInfoI12Type_1cae1e0E9isDerivedEPK8TypeInfo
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

struct Type_1cae1e0 : Type_1cab400 {
    Type_1cae1e0();
    TYPE_INFO(Type_1cae1e0, Type_1cab400);
    REGISTER_SELF(Type_1cae1e0, NoList)
};

Type_1cae1e0::Type_1cae1e0() {}
