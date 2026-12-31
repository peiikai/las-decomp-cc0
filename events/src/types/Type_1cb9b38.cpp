// 0x0c99d30 _ZNSt3__110shared_ptrI12Type_1cb9b38ED2Ev
// 0x0c9cca0 _ZNK12Type_1cb9b386isTypeEPK8TypeInfo
// 0x0c9cdd0 _ZNK12Type_1cb9b388typeInfoEv
// 0x0c9cdf0 _ZN12Type_1cb9b3812registerSelfEv
// 0x0c9e480 _Z6lockAsI12Type_1cb9b3811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c9e5b0 _ZN12Type_1cb9b3814staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb9b38 : Type_1cab510 {
    Type_1cb9b38();
    TYPE_INFO(Type_1cb9b38, Type_1cab510);
    REGISTER_SELF(Type_1cb9b38, NoList)
};

Type_1cb9b38::Type_1cb9b38() {}
