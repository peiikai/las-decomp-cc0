// 0x05b2bd0 _ZNK12Type_1cb03206isTypeEPK8TypeInfo
// 0x05b2be0 _ZNK12Type_1cb03208typeInfoEv
// 0x05b2c40 _ZN12Type_1cb032012registerSelfEv
// 0x05b35e0 _Z6lockAsI12Type_1cb032011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x05b3740 _ZNSt3__110shared_ptrI12Type_1cb0320ED2Ev
// 0x05b37a0 _ZN12Type_1cb03209checkTypeEPK8TypeInfo
// 0x05b8dd0 _ZNK15DerivedTypeInfoI12Type_1cb0320E9isDerivedEPK8TypeInfo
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

struct Type_1cb0320 : Type_1cab400 {
    Type_1cb0320();
    TYPE_INFO(Type_1cb0320, Type_1cab400);
    REGISTER_SELF(Type_1cb0320, NoList)
};

Type_1cb0320::Type_1cb0320() {}
