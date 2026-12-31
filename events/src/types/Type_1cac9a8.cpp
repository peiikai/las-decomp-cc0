// 0x00aa150 _ZNK12Type_1cac9a86isTypeEPK8TypeInfo
// 0x00aa2e0 _ZNK12Type_1cac9a88typeInfoEv
// 0x00aa340 _ZN12Type_1cac9a812registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cac9a8 : Type_1cab348 {
    Type_1cac9a8();
    TYPE_INFO(Type_1cac9a8, Type_1cab348);
    REGISTER_SELF(Type_1cac9a8, NoList)
};

Type_1cac9a8::Type_1cac9a8() {}
