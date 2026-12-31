// 0x0ca1700 _ZNK12Type_1cb9b586isTypeEPK8TypeInfo
// 0x0ca1890 _ZNK12Type_1cb9b588typeInfoEv
// 0x0ca18f0 _ZN12Type_1cb9b5812registerSelfEv
// 0x0ca3b50 _Z6lockAsI12Type_1cb9b5811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb9b58 : Type_1cab510 {
    Type_1cb9b58();
    TYPE_INFO(Type_1cb9b58, Type_1cab510);
    REGISTER_SELF(Type_1cb9b58, NoList)
};

Type_1cb9b58::Type_1cb9b58() {}
