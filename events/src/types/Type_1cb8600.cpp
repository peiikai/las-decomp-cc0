// 0x0a18cd0 _ZNK12Type_1cb86006isTypeEPK8TypeInfo
// 0x0a18e60 _ZNK12Type_1cb86008typeInfoEv
// 0x0a18ec0 _ZN12Type_1cb860012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8600 : Type_1cab510 {
    Type_1cb8600();
    TYPE_INFO(Type_1cb8600, Type_1cab510);
    REGISTER_SELF(Type_1cb8600, NoList)
};

Type_1cb8600::Type_1cb8600() {}
