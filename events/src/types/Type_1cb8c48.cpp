// 0x0ac1ba0 _ZNSt3__110shared_ptrI12Type_1cb8c48ED2Ev
// 0x0ac2fe0 _ZNK12Type_1cb8c486isTypeEPK8TypeInfo
// 0x0ac3110 _ZNK12Type_1cb8c488typeInfoEv
// 0x0ac3130 _ZN12Type_1cb8c4812registerSelfEv
// 0x0ac3f10 _Z6lockAsI12Type_1cb8c4811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0ac4040 _ZN12Type_1cb8c4814staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8c48 : Type_1cab510 {
    Type_1cb8c48();
    TYPE_INFO(Type_1cb8c48, Type_1cab510);
    REGISTER_SELF(Type_1cb8c48, NoList)
};

Type_1cb8c48::Type_1cb8c48() {}
