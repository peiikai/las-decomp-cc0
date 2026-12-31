// 0x09d69a0 _ZNK12Type_1cb84c06isTypeEPK8TypeInfo
// 0x09d6b30 _ZNK12Type_1cb84c08typeInfoEv
// 0x09d6b90 _ZN12Type_1cb84c012registerSelfEv
// 0x09d84a0 _Z6lockAsI12Type_1cb84c011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb84c0 : Type_1cab510 {
    Type_1cb84c0();
    TYPE_INFO(Type_1cb84c0, Type_1cab510);
    REGISTER_SELF(Type_1cb84c0, NoList)
};

Type_1cb84c0::Type_1cb84c0() {}
