// 0x0232300 _ZNK12Type_1cae7d06isTypeEPK8TypeInfo
// 0x0232310 _ZNK12Type_1cae7d08typeInfoEv
// 0x0232370 _ZN12Type_1cae7d012registerSelfEv
// 0x0232d10 _Z6lockAsI12Type_1cae7d011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0232e70 _ZNSt3__110shared_ptrI12Type_1cae7d0ED2Ev
// 0x0232ed0 _ZN12Type_1cae7d09checkTypeEPK8TypeInfo
// 0x0239300 _ZNK15DerivedTypeInfoI12Type_1cae7d0E9isDerivedEPK8TypeInfo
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

struct Type_1cae7d0 : Type_1cab400 {
    Type_1cae7d0();
    TYPE_INFO(Type_1cae7d0, Type_1cab400);
    REGISTER_SELF(Type_1cae7d0, NoList)
};

Type_1cae7d0::Type_1cae7d0() {}
