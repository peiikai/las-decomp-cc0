// 0x0996d00 _ZNSt3__110shared_ptrI12Type_1cb83b0ED2Ev
// 0x099f5d0 _ZNK12Type_1cb83b06isTypeEPK8TypeInfo
// 0x099f700 _ZNK12Type_1cb83b08typeInfoEv
// 0x099f720 _ZN12Type_1cb83b012registerSelfEv
// 0x09a2830 _Z6lockAsI12Type_1cb83b011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x09a2960 _ZN12Type_1cb83b014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb83b0 : Type_1cab510 {
    Type_1cb83b0();
    TYPE_INFO(Type_1cb83b0, Type_1cab510);
    REGISTER_SELF(Type_1cb83b0, NoList)
};

Type_1cb83b0::Type_1cb83b0() {}
