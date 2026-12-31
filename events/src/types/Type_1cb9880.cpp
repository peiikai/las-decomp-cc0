// 0x0c41df0 _ZNK12Type_1cb98806isTypeEPK8TypeInfo
// 0x0c41f80 _ZNK12Type_1cb98808typeInfoEv
// 0x0c41fe0 _ZN12Type_1cb988012registerSelfEv
// 0x0c42ec0 _Z6lockAsI12Type_1cb988011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb9880 : Type_1cab510 {
    Type_1cb9880();
    TYPE_INFO(Type_1cb9880, Type_1cab510);
    REGISTER_SELF(Type_1cb9880, NoList)
};

Type_1cb9880::Type_1cb9880() {}
