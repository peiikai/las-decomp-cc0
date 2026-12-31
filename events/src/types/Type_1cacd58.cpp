// 0x0123b60 _ZNK12Type_1cacd586isTypeEPK8TypeInfo
// 0x0123ca0 _ZNK12Type_1cacd588typeInfoEv
// 0x0123d00 _ZN12Type_1cacd5812registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cacd58 : Type_1cab328 {
    Type_1cacd58();
    TYPE_INFO(Type_1cacd58, Type_1cab328);
    REGISTER_SELF(Type_1cacd58, NoList)
};

Type_1cacd58::Type_1cacd58() {}
