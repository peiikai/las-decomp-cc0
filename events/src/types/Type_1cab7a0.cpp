// 0x0082380 _ZNK12Type_1cab7a06isTypeEPK8TypeInfo
// 0x0082510 _ZNK12Type_1cab7a08typeInfoEv
// 0x0082570 _ZN12Type_1cab7a012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab7a0 : Type_1cab3e8 {
    Type_1cab7a0();
    TYPE_INFO(Type_1cab7a0, Type_1cab3e8);
    REGISTER_SELF(Type_1cab7a0, NoList)
};

Type_1cab7a0::Type_1cab7a0() {}
