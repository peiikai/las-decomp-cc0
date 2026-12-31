// 0x0093290 _ZNK12Type_1cab8b86isTypeEPK8TypeInfo
// 0x0093320 _ZNK12Type_1cab8b88typeInfoEv
// 0x0093380 _ZN12Type_1cab8b812registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab690 : Type_1cab3e8 {
    Type_1cab690();
    TYPE_INFO(Type_1cab690, Type_1cab3e8);
};

struct Type_1cab8c8 : Type_1cab690 {
    Type_1cab8c8();
    TYPE_INFO(Type_1cab8c8, Type_1cab690);
};

struct Type_1cab8b8 : Type_1cab8c8 {
    Type_1cab8b8();
    TYPE_INFO(Type_1cab8b8, Type_1cab8c8);
    REGISTER_SELF(Type_1cab8b8, NoList)
};

Type_1cab8b8::Type_1cab8b8() {}
