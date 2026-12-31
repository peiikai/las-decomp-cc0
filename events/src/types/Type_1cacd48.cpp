// 0x0122da0 _ZNK12Type_1cacd486isTypeEPK8TypeInfo
// 0x0122ee0 _ZNK12Type_1cacd488typeInfoEv
// 0x0122f40 _ZN12Type_1cacd4812registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cacd48 : Type_1cab328 {
    Type_1cacd48();
    TYPE_INFO(Type_1cacd48, Type_1cab328);
    REGISTER_SELF(Type_1cacd48, NoList)
};

Type_1cacd48::Type_1cacd48() {}
