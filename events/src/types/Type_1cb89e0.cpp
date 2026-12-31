// 0x0a92b80 _ZNK12Type_1cb89e06isTypeEPK8TypeInfo
// 0x0a92d10 _ZNK12Type_1cb89e08typeInfoEv
// 0x0a92d70 _ZN12Type_1cb89e012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb89e0 : Type_1cab510 {
    Type_1cb89e0();
    TYPE_INFO(Type_1cb89e0, Type_1cab510);
    REGISTER_SELF(Type_1cb89e0, NoList)
};

Type_1cb89e0::Type_1cb89e0() {}
