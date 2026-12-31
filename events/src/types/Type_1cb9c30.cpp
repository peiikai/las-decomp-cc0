// 0x0cbfa90 _ZNK12Type_1cb9c306isTypeEPK8TypeInfo
// 0x0cbfc20 _ZNK12Type_1cb9c308typeInfoEv
// 0x0cbfc80 _ZN12Type_1cb9c3012registerSelfEv
// 0x0cc10c0 _Z6lockAsI12Type_1cb9c3011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb9c30 : Type_1cab510 {
    Type_1cb9c30();
    TYPE_INFO(Type_1cb9c30, Type_1cab510);
    REGISTER_SELF(Type_1cb9c30, NoList)
};

Type_1cb9c30::Type_1cb9c30() {}
