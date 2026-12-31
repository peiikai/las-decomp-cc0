// 0x088b7a0 _ZNK15DerivedTypeInfoI12Type_1cb28a8E9isDerivedEPK8TypeInfo
// 0x088f840 _ZNK12Type_1cb28a86isTypeEPK8TypeInfo
// 0x088fa30 _ZNK12Type_1cb28a88typeInfoEv
// 0x088fa90 _ZN12Type_1cb28a812registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb28b8 : Type_1cab3e8 {
    Type_1cb28b8();
    TYPE_INFO(Type_1cb28b8, Type_1cab3e8);
};

struct Type_1cb28a8 : Type_1cb28b8 {
    Type_1cb28a8();
    TYPE_INFO(Type_1cb28a8, Type_1cb28b8);
    REGISTER_SELF(Type_1cb28a8, NoList)
};

Type_1cb28a8::Type_1cb28a8() {}
