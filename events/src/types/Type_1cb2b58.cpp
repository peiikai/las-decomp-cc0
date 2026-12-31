// 0x08d9f40 _ZNK12Type_1cb2b586isTypeEPK8TypeInfo
// 0x08da0d0 _ZNK12Type_1cb2b588typeInfoEv
// 0x08da130 _ZN12Type_1cb2b5812registerSelfEv
// 0x08da280 _Z6lockAsI12Type_1cb2b5811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cacb50 : Type_1cab328 {
    Type_1cacb50();
    TYPE_INFO(Type_1cacb50, Type_1cab328);
};

struct Type_1cb2b58 : Type_1cacb50 {
    Type_1cb2b58();
    TYPE_INFO(Type_1cb2b58, Type_1cacb50);
    REGISTER_SELF(Type_1cb2b58, NoList)
};

Type_1cb2b58::Type_1cb2b58() {}
