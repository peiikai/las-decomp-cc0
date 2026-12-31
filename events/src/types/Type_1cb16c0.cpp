// 0x0791500 _ZNK12Type_1cb16c06isTypeEPK8TypeInfo
// 0x0791640 _ZNK12Type_1cb16c08typeInfoEv
// 0x07916a0 _ZN12Type_1cb16c012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cb16c0 : Type_1cab328 {
    Type_1cb16c0();
    TYPE_INFO(Type_1cb16c0, Type_1cab328);
    REGISTER_SELF(Type_1cb16c0, NoList)
};

Type_1cb16c0::Type_1cb16c0() {}
