// 0x0a17f10 _ZNK12Type_1cb85f06isTypeEPK8TypeInfo
// 0x0a180a0 _ZNK12Type_1cb85f08typeInfoEv
// 0x0a18100 _ZN12Type_1cb85f012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb85f0 : Type_1cab3e8 {
    Type_1cb85f0();
    TYPE_INFO(Type_1cb85f0, Type_1cab3e8);
    REGISTER_SELF(Type_1cb85f0, NoList)
};

Type_1cb85f0::Type_1cb85f0() {}
