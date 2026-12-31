// 0x0354040 _ZNK15DerivedTypeInfoI12Type_1caf080E9isDerivedEPK8TypeInfo
// 0x0c1f660 _ZNK12Type_1caf0706isTypeEPK8TypeInfo
// 0x0c1f8b0 _ZNK12Type_1caf0708typeInfoEv
// 0x0c1f910 _ZN12Type_1caf07012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cadfb8 : Type_1cab3e8 {
    Type_1cadfb8();
    TYPE_INFO(Type_1cadfb8, Type_1cab3e8);
};

struct Type_1caf080 : Type_1cadfb8 {
    Type_1caf080();
    TYPE_INFO(Type_1caf080, Type_1cadfb8);
};

struct Type_1caf070 : Type_1caf080 {
    Type_1caf070();
    TYPE_INFO(Type_1caf070, Type_1caf080);
    REGISTER_SELF(Type_1caf070, NoList)
};

Type_1caf070::Type_1caf070() {}
