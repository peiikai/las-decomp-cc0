// 0x01a44f0 _ZNK12Type_1cae2a06isTypeEPK8TypeInfo
// 0x01a4500 _ZNK12Type_1cae2a08typeInfoEv
// 0x01a4560 _ZN12Type_1cae2a012registerSelfEv
// 0x01a4f00 _Z6lockAsI12Type_1cae2a011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x01a5060 _ZNSt3__110shared_ptrI12Type_1cae2a0ED2Ev
// 0x01a50c0 _ZN12Type_1cae2a09checkTypeEPK8TypeInfo
// 0x01ab1a0 _ZNK15DerivedTypeInfoI12Type_1cae2a0E9isDerivedEPK8TypeInfo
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

struct Type_1cae2a0 : Type_1cab400 {
    Type_1cae2a0();
    TYPE_INFO(Type_1cae2a0, Type_1cab400);
    REGISTER_SELF(Type_1cae2a0, NoList)
};

Type_1cae2a0::Type_1cae2a0() {}
