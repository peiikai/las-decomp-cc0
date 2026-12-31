// 0x0aefe10 _ZNSt3__110shared_ptrI12Type_1cb8d80ED2Ev
// 0x0af0920 _ZNK12Type_1cb8d806isTypeEPK8TypeInfo
// 0x0af0a50 _ZNK12Type_1cb8d808typeInfoEv
// 0x0af0a70 _ZN12Type_1cb8d8012registerSelfEv
// 0x0af3180 _Z6lockAsI12Type_1cb8d8011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0af32b0 _ZN12Type_1cb8d8014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8d80 : Type_1cab510 {
    Type_1cb8d80();
    TYPE_INFO(Type_1cb8d80, Type_1cab510);
    REGISTER_SELF(Type_1cb8d80, NoList)
};

Type_1cb8d80::Type_1cb8d80() {}
