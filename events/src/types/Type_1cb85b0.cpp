// 0x0a0b190 _ZNK12Type_1cb85b06isTypeEPK8TypeInfo
// 0x0a0b320 _ZNK12Type_1cb85b08typeInfoEv
// 0x0a0b380 _ZN12Type_1cb85b012registerSelfEv
// 0x0a0bb40 _Z6lockAsI12Type_1cb85b011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb85b0 : Type_1cab510 {
    Type_1cb85b0();
    TYPE_INFO(Type_1cb85b0, Type_1cab510);
    REGISTER_SELF(Type_1cb85b0, NoList)
};

Type_1cb85b0::Type_1cb85b0() {}
