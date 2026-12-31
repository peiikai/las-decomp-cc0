// 0x097ae60 _ZNK12Type_1cb82586isTypeEPK8TypeInfo
// 0x097b050 _ZNK12Type_1cb82588typeInfoEv
// 0x097b0b0 _ZN12Type_1cb825812registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab3f8 : Type_1cab328 {
    Type_1cab3f8();
    TYPE_INFO(Type_1cab3f8, Type_1cab328);
};

struct Type_1caccc8 : Type_1cab3f8 {
    Type_1caccc8();
    TYPE_INFO(Type_1caccc8, Type_1cab3f8);
};

struct Type_1cb8258 : Type_1caccc8 {
    Type_1cb8258();
    TYPE_INFO(Type_1cb8258, Type_1caccc8);
    REGISTER_SELF(Type_1cb8258, NoList)
};

Type_1cb8258::Type_1cb8258() {}
