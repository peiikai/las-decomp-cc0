// 0x09869f0 _ZNK12Type_1cb82a86isTypeEPK8TypeInfo
// 0x0986b80 _ZNK12Type_1cb82a88typeInfoEv
// 0x0986be0 _ZN12Type_1cb82a812registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb82a8 : Type_1cab510 {
    Type_1cb82a8();
    TYPE_INFO(Type_1cb82a8, Type_1cab510);
    REGISTER_SELF(Type_1cb82a8, NoList)
};

Type_1cb82a8::Type_1cb82a8() {}
