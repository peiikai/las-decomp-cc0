// 0x0c91b30 _ZNSt3__110shared_ptrI12Type_1cb9b18ED2Ev
// 0x0c925c0 _ZNK12Type_1cb9b186isTypeEPK8TypeInfo
// 0x0c926f0 _ZNK12Type_1cb9b188typeInfoEv
// 0x0c92710 _ZN12Type_1cb9b1812registerSelfEv
// 0x0c92be0 _Z6lockAsI12Type_1cb9b1811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c944c0 _ZN12Type_1cb9b1814staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb9b18 : Type_1cab510 {
    Type_1cb9b18();
    TYPE_INFO(Type_1cb9b18, Type_1cab510);
    REGISTER_SELF(Type_1cb9b18, NoList)
};

Type_1cb9b18::Type_1cb9b18() {}
