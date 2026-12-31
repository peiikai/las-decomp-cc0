// 0x0c717e0 _ZNSt3__110shared_ptrI12Type_1cb99d0ED2Ev
// 0x0c722f0 _ZNK12Type_1cb99d06isTypeEPK8TypeInfo
// 0x0c72420 _ZNK12Type_1cb99d08typeInfoEv
// 0x0c72440 _ZN12Type_1cb99d012registerSelfEv
// 0x0c726f0 _Z6lockAsI12Type_1cb99d011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c73060 _ZN12Type_1cb99d014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb99d0 : Type_1cab510 {
    Type_1cb99d0();
    TYPE_INFO(Type_1cb99d0, Type_1cab510);
    REGISTER_SELF(Type_1cb99d0, NoList)
};

Type_1cb99d0::Type_1cb99d0() {}
