// 0x0383330 _ZNK12Type_1caf2f06isTypeEPK8TypeInfo
// 0x03834b0 _ZNK12Type_1caf2f08typeInfoEv
// 0x03834d0 _ZN12Type_1caf2f012registerSelfEv
// 0x0383e70 _Z6lockAsI12Type_1caf2f011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0383fa0 _ZNSt3__110shared_ptrI12Type_1caf2f0ED2Ev
// 0x0384000 _ZN12Type_1caf2f014staticTypeInfoEv
// 0x038dae0 _ZNK15DerivedTypeInfoI12Type_1caf2f0E9isDerivedEPK8TypeInfo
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

struct Type_1caf2f0 : Type_1cab400 {
    Type_1caf2f0();
    TYPE_INFO(Type_1caf2f0, Type_1cab400);
    REGISTER_SELF(Type_1caf2f0, NoList)
};

Type_1caf2f0::Type_1caf2f0() {}
