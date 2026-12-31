// 0x09cd0d0 _ZNSt3__110shared_ptrI12Type_1cb84b0ED2Ev
// 0x09cd920 _ZNK12Type_1cb84b06isTypeEPK8TypeInfo
// 0x09cda50 _ZNK12Type_1cb84b08typeInfoEv
// 0x09cda70 _ZN12Type_1cb84b012registerSelfEv
// 0x09cdd20 _Z6lockAsI12Type_1cb84b011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x09ce290 _ZN12Type_1cb84b014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb84b0 : Type_1cab510 {
    Type_1cb84b0();
    TYPE_INFO(Type_1cb84b0, Type_1cab510);
    REGISTER_SELF(Type_1cb84b0, NoList)
};

Type_1cb84b0::Type_1cb84b0() {}
