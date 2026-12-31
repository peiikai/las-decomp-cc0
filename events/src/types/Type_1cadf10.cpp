// 0x09ffa60 _ZNK12Type_1cadf106isTypeEPK8TypeInfo
// 0x09ffbf0 _ZNK12Type_1cadf108typeInfoEv
// 0x09ffc50 _ZN12Type_1cadf1012registerSelfEv
// 0x0c6c1a0 _ZNK15DerivedTypeInfoI12Type_1cadf10E9isDerivedEPK8TypeInfo
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cadf10 : Type_1cab3e8 {
    Type_1cadf10();
    TYPE_INFO(Type_1cadf10, Type_1cab3e8);
    REGISTER_SELF(Type_1cadf10, NoList)
};

Type_1cadf10::Type_1cadf10() {}
