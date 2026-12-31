// 0x0b0ab90 _ZNK12Type_1cb8e506isTypeEPK8TypeInfo
// 0x0b0ad20 _ZNK12Type_1cb8e508typeInfoEv
// 0x0b0ad80 _ZN12Type_1cb8e5012registerSelfEv
// 0x0b0c530 _Z6lockAsI12Type_1cb8e5011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8e50 : Type_1cab510 {
    Type_1cb8e50();
    TYPE_INFO(Type_1cb8e50, Type_1cab510);
    REGISTER_SELF(Type_1cb8e50, NoList)
};

Type_1cb8e50::Type_1cb8e50() {}
