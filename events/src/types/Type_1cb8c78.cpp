// 0x0ac7be0 _ZNK12Type_1cb8c786isTypeEPK8TypeInfo
// 0x0ac7d70 _ZNK12Type_1cb8c788typeInfoEv
// 0x0ac7dd0 _ZN12Type_1cb8c7812registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8c78 : Type_1cab510 {
    Type_1cb8c78();
    TYPE_INFO(Type_1cb8c78, Type_1cab510);
    REGISTER_SELF(Type_1cb8c78, NoList)
};

Type_1cb8c78::Type_1cb8c78() {}
