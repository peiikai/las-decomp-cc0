// 0x0aa3e70 _ZNSt3__110shared_ptrI12Type_1cb8b10ED2Ev
// 0x0aa4d80 _ZNK12Type_1cb8b106isTypeEPK8TypeInfo
// 0x0aa4eb0 _ZNK12Type_1cb8b108typeInfoEv
// 0x0aa4ed0 _ZN12Type_1cb8b1012registerSelfEv
// 0x0aa73e0 _Z6lockAsI12Type_1cb8b1011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0aa7850 _ZN12Type_1cb8b1014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8b10 : Type_1cab510 {
    Type_1cb8b10();
    TYPE_INFO(Type_1cb8b10, Type_1cab510);
    REGISTER_SELF(Type_1cb8b10, NoList)
};

Type_1cb8b10::Type_1cb8b10() {}
