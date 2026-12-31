// 0x10be980 _ZNK12Type_1ccf6106isTypeEPK8TypeInfo
// 0x10bebd0 _ZNK12Type_1ccf6108typeInfoEv
// 0x10bec30 _ZN12Type_1ccf61012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cab3b8 : Type_1cab348 {
    Type_1cab3b8() {}
    TYPE_INFO(Type_1cab3b8, Type_1cab348);
};

struct Type_1cab3a8 : Type_1cab3b8 {
    Type_1cab3a8();
    TYPE_INFO(Type_1cab3a8, Type_1cab3b8);
};

struct Type_1ccf610 : Type_1cab3a8 {
    Type_1ccf610();
    TYPE_INFO(Type_1ccf610, Type_1cab3a8);
    REGISTER_SELF(Type_1ccf610, NoList)
};

Type_1ccf610::Type_1ccf610() {}
