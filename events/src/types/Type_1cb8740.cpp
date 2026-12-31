// 0x0a3b3b0 _ZNSt3__110shared_ptrI12Type_1cb8740ED2Ev
// 0x0a3bea0 _ZNK12Type_1cb87406isTypeEPK8TypeInfo
// 0x0a3bfd0 _ZNK12Type_1cb87408typeInfoEv
// 0x0a3bff0 _ZN12Type_1cb874012registerSelfEv
// 0x0a3d160 _Z6lockAsI12Type_1cb874011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a3d6f0 _ZN12Type_1cb874014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8740 : Type_1cab510 {
    Type_1cb8740();
    TYPE_INFO(Type_1cb8740, Type_1cab510);
    REGISTER_SELF(Type_1cb8740, NoList)
};

Type_1cb8740::Type_1cb8740() {}
