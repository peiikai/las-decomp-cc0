// 0x0c2a1f0 _ZNSt3__110shared_ptrI12Type_1cb9678ED2Ev
// 0x0c2c6d0 _ZNK12Type_1cb96786isTypeEPK8TypeInfo
// 0x0c2c800 _ZNK12Type_1cb96788typeInfoEv
// 0x0c2c820 _ZN12Type_1cb967812registerSelfEv
// 0x0c2cbc0 _Z6lockAsI12Type_1cb967811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c2d920 _ZN12Type_1cb967814staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb9678 : Type_1cab510 {
    Type_1cb9678();
    TYPE_INFO(Type_1cb9678, Type_1cab510);
    REGISTER_SELF(Type_1cb9678, NoList)
};

Type_1cb9678::Type_1cb9678() {}
