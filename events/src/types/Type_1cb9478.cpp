// 0x0bf8dd0 _ZNSt3__110shared_ptrI12Type_1cb9478ED2Ev
// 0x0bf9c50 _ZNK12Type_1cb94786isTypeEPK8TypeInfo
// 0x0bf9d80 _ZNK12Type_1cb94788typeInfoEv
// 0x0bf9da0 _ZN12Type_1cb947812registerSelfEv
// 0x0bfa780 _Z6lockAsI12Type_1cb947811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0bfa8b0 _ZN12Type_1cb947814staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb9478 : Type_1cab510 {
    Type_1cb9478();
    TYPE_INFO(Type_1cb9478, Type_1cab510);
    REGISTER_SELF(Type_1cb9478, NoList)
};

Type_1cb9478::Type_1cb9478() {}
