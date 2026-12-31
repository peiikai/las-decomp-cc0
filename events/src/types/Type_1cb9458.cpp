// 0x0bf3a60 _ZNK15DerivedTypeInfoI12Type_1cb9458E9isDerivedEPK8TypeInfo
// 0x104a6a0 _ZNK12Type_1cb94586isTypeEPK8TypeInfo
// 0x104a830 _ZNK12Type_1cb94588typeInfoEv
// 0x104a890 _ZN12Type_1cb945812registerSelfEv
// 0x104a940 _Z6lockAsI12Type_1cb945811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x104aaa0 _ZNSt3__110shared_ptrI12Type_1cb9458ED2Ev
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cacb50 : Type_1cab328 {
    Type_1cacb50();
    TYPE_INFO(Type_1cacb50, Type_1cab328);
};

struct Type_1cb9458 : Type_1cacb50 {
    Type_1cb9458();
    TYPE_INFO(Type_1cb9458, Type_1cacb50);
    REGISTER_SELF(Type_1cb9458, NoList)
};

Type_1cb9458::Type_1cb9458() {}
