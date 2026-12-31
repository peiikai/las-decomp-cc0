// 0x02c7980 _ZNK15DerivedTypeInfoI12Type_1caedc0E9isDerivedEPK8TypeInfo
// 0x07899b0 _ZNK12Type_1caedc06isTypeEPK8TypeInfo
// 0x07899c0 _ZNK12Type_1caedc08typeInfoEv
// 0x0789a20 _ZN12Type_1caedc012registerSelfEv
// 0x078a3c0 _Z6lockAsI12Type_1caedc011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x078a520 _ZNSt3__110shared_ptrI12Type_1caedc0ED2Ev
// 0x078a580 _ZN12Type_1caedc09checkTypeEPK8TypeInfo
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

struct Type_1caedc0 : Type_1cab400 {
    Type_1caedc0();
    TYPE_INFO(Type_1caedc0, Type_1cab400);
    REGISTER_SELF(Type_1caedc0, NoList)
};

Type_1caedc0::Type_1caedc0() {}
