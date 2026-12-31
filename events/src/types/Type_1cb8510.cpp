// 0x09f0490 _ZNK12Type_1cb85106isTypeEPK8TypeInfo
// 0x09f0620 _ZNK12Type_1cb85108typeInfoEv
// 0x09f0680 _ZN12Type_1cb851012registerSelfEv
// 0x09f3070 _Z6lockAsI12Type_1cb851011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8510 : Type_1cab510 {
    Type_1cb8510();
    TYPE_INFO(Type_1cb8510, Type_1cab510);
    REGISTER_SELF(Type_1cb8510, NoList)
};

Type_1cb8510::Type_1cb8510() {}
