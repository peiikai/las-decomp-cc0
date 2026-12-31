// 0x09fd920 _ZNK12Type_1cb85706isTypeEPK8TypeInfo
// 0x09fdab0 _ZNK12Type_1cb85708typeInfoEv
// 0x09fdb10 _ZN12Type_1cb857012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8570 : Type_1cab510 {
    Type_1cb8570();
    TYPE_INFO(Type_1cb8570, Type_1cab510);
    REGISTER_SELF(Type_1cb8570, NoList)
};

Type_1cb8570::Type_1cb8570() {}
