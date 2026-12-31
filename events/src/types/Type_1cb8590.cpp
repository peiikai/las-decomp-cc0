// 0x0a07a10 _ZNK12Type_1cb85906isTypeEPK8TypeInfo
// 0x0a07ba0 _ZNK12Type_1cb85908typeInfoEv
// 0x0a07c00 _ZN12Type_1cb859012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8590 : Type_1cab510 {
    Type_1cb8590();
    TYPE_INFO(Type_1cb8590, Type_1cab510);
    REGISTER_SELF(Type_1cb8590, NoList)
};

Type_1cb8590::Type_1cb8590() {}
