// 0x0135f70 _ZNK12Type_1cace106isTypeEPK8TypeInfo
// 0x01360a0 _ZNK12Type_1cace108typeInfoEv
// 0x01360c0 _ZN12Type_1cace1012registerSelfEv
// 0x0136170 _Z6lockAsI12Type_1cace1011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x01362a0 _ZNSt3__110shared_ptrI12Type_1cace10ED2Ev
// 0x0136300 _ZN12Type_1cace1014staticTypeInfoEv
// 0x0137e70 _ZNK15DerivedTypeInfoI12Type_1cace10E9isDerivedEPK8TypeInfo
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cace10 : Type_1cab348 {
    Type_1cace10();
    TYPE_INFO(Type_1cace10, Type_1cab348);
    REGISTER_SELF(Type_1cace10, NoList)
};

Type_1cace10::Type_1cace10() {}
