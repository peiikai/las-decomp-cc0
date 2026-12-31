// 0x09c7a00 _ZNK12Type_1cb84806isTypeEPK8TypeInfo
// 0x09c7b90 _ZNK12Type_1cb84808typeInfoEv
// 0x09c7bf0 _ZN12Type_1cb848012registerSelfEv
// 0x09c81d0 _Z6lockAsI12Type_1cb848011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8480 : Type_1cab510 {
    Type_1cb8480();
    TYPE_INFO(Type_1cb8480, Type_1cab510);
    REGISTER_SELF(Type_1cb8480, NoList)
};

Type_1cb8480::Type_1cb8480() {}
