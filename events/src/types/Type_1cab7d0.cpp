// 0x0089c00 _ZNK12Type_1cab7d06isTypeEPK8TypeInfo
// 0x0089d90 _ZNK12Type_1cab7d08typeInfoEv
// 0x0089df0 _ZN12Type_1cab7d012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab7d0 : Type_1cab3e8 {
    Type_1cab7d0();
    TYPE_INFO(Type_1cab7d0, Type_1cab3e8);
    REGISTER_SELF(Type_1cab7d0, NoList)
};

Type_1cab7d0::Type_1cab7d0() {}
