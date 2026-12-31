// 0x0090b80 _ZNK12Type_1cab8786isTypeEPK8TypeInfo
// 0x0090c10 _ZNK12Type_1cab8788typeInfoEv
// 0x0090c70 _ZN12Type_1cab87812registerSelfEv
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

struct Type_1cab800 : Type_1cab690 {
    Type_1cab800();
    TYPE_INFO(Type_1cab800, Type_1cab690);
};

struct Type_1cab878 : Type_1cab800 {
    Type_1cab878();
    TYPE_INFO(Type_1cab878, Type_1cab800);
    REGISTER_SELF(Type_1cab878, NoList)
};

Type_1cab878::Type_1cab878() {}
