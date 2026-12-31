// 0x09f8c60 _ZNSt3__110shared_ptrI12Type_1cb8550ED2Ev
// 0x09f9c60 _ZNK12Type_1cb85506isTypeEPK8TypeInfo
// 0x09f9d90 _ZNK12Type_1cb85508typeInfoEv
// 0x09f9db0 _ZN12Type_1cb855012registerSelfEv
// 0x09fa5a0 _Z6lockAsI12Type_1cb855011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x09fad50 _ZN12Type_1cb855014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8550 : Type_1cab510 {
    Type_1cb8550();
    TYPE_INFO(Type_1cb8550, Type_1cab510);
    REGISTER_SELF(Type_1cb8550, NoList)
};

Type_1cb8550::Type_1cb8550() {}
