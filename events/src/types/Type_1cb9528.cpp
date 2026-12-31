// 0x0c00490 _ZNSt3__110shared_ptrI12Type_1cb9528ED2Ev
// 0x0c010f0 _ZNK12Type_1cb95286isTypeEPK8TypeInfo
// 0x0c01220 _ZNK12Type_1cb95288typeInfoEv
// 0x0c01240 _ZN12Type_1cb952812registerSelfEv
// 0x0c02cd0 _Z6lockAsI12Type_1cb952811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c030e0 _ZN12Type_1cb952814staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb9528 : Type_1cab510 {
    Type_1cb9528();
    TYPE_INFO(Type_1cb9528, Type_1cab510);
    REGISTER_SELF(Type_1cb9528, NoList)
};

Type_1cb9528::Type_1cb9528() {}
