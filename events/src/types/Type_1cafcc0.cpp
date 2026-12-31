// 0x04a1380 _ZNK12Type_1cafcc06isTypeEPK8TypeInfo
// 0x04a1390 _ZNK12Type_1cafcc08typeInfoEv
// 0x04a13f0 _ZN12Type_1cafcc012registerSelfEv
// 0x04a1d90 _Z6lockAsI12Type_1cafcc011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x04a1ef0 _ZNSt3__110shared_ptrI12Type_1cafcc0ED2Ev
// 0x04a1f50 _ZN12Type_1cafcc09checkTypeEPK8TypeInfo
// 0x04a7240 _ZNK15DerivedTypeInfoI12Type_1cafcc0E9isDerivedEPK8TypeInfo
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

struct Type_1cafcc0 : Type_1cab400 {
    Type_1cafcc0();
    TYPE_INFO(Type_1cafcc0, Type_1cab400);
    REGISTER_SELF(Type_1cafcc0, NoList)
};

Type_1cafcc0::Type_1cafcc0() {}
