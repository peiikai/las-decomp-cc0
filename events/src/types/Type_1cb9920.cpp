// 0x0c564d0 _ZNSt3__110shared_ptrI12Type_1cb9920ED2Ev
// 0x0c571e0 _ZNK12Type_1cb99206isTypeEPK8TypeInfo
// 0x0c57310 _ZNK12Type_1cb99208typeInfoEv
// 0x0c57330 _ZN12Type_1cb992012registerSelfEv
// 0x0c58120 _Z6lockAsI12Type_1cb992011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c58250 _ZN12Type_1cb992014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb9920 : Type_1cab510 {
    Type_1cb9920();
    TYPE_INFO(Type_1cb9920, Type_1cab510);
    REGISTER_SELF(Type_1cb9920, NoList)
};

Type_1cb9920::Type_1cb9920() {}
