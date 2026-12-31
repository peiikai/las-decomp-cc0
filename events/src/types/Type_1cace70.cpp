// 0x0c3e260 _ZNK15DerivedTypeInfoI12Type_1cace70E9isDerivedEPK8TypeInfo
// 0x10b3820 _ZNK12Type_1cace706isTypeEPK8TypeInfo
// 0x10b3a70 _ZNK12Type_1cace708typeInfoEv
// 0x10b3ad0 _ZN12Type_1cace7012registerSelfEv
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

struct Type_1cace70 : Type_1cab3a8 {
    Type_1cace70();
    TYPE_INFO(Type_1cace70, Type_1cab3a8);
    REGISTER_SELF(Type_1cace70, NoList)
};

Type_1cace70::Type_1cace70() {}
