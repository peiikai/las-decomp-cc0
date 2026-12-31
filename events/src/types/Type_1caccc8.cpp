// 0x00ebcc0 _ZNK12Type_1caccc86isTypeEPK8TypeInfo
// 0x00ebe50 _ZNK12Type_1caccc88typeInfoEv
// 0x00ebeb0 _ZN12Type_1caccc812registerSelfEv
// 0x097b760 _ZNK15DerivedTypeInfoI12Type_1caccc8E9isDerivedEPK8TypeInfo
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
    REGISTER_SELF(Type_1caccc8, NoList)
};

Type_1caccc8::Type_1caccc8() {}
