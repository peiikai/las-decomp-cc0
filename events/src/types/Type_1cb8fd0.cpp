// 0x0b3b600 _ZNSt3__110shared_ptrI12Type_1cb8fd0ED2Ev
// 0x0b3c110 _ZNK12Type_1cb8fd06isTypeEPK8TypeInfo
// 0x0b3c240 _ZNK12Type_1cb8fd08typeInfoEv
// 0x0b3c260 _ZN12Type_1cb8fd012registerSelfEv
// 0x0b3c510 _Z6lockAsI12Type_1cb8fd011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0b3dc70 _ZN12Type_1cb8fd014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8fd0 : Type_1cab510 {
    Type_1cb8fd0();
    TYPE_INFO(Type_1cb8fd0, Type_1cab510);
    REGISTER_SELF(Type_1cb8fd0, NoList)
};

Type_1cb8fd0::Type_1cb8fd0() {}
