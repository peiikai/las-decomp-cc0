// 0x09b6eb0 _ZNSt3__110shared_ptrI12Type_1cb8430ED2Ev
// 0x09b8c80 _ZNK12Type_1cb84306isTypeEPK8TypeInfo
// 0x09b8db0 _ZNK12Type_1cb84308typeInfoEv
// 0x09b8dd0 _ZN12Type_1cb843012registerSelfEv
// 0x09bb5d0 _Z6lockAsI12Type_1cb843011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x09bbf50 _ZN12Type_1cb843014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8430 : Type_1cab510 {
    Type_1cb8430();
    TYPE_INFO(Type_1cb8430, Type_1cab510);
    REGISTER_SELF(Type_1cb8430, NoList)
};

Type_1cb8430::Type_1cb8430() {}
