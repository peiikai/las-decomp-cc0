// 0x0034de0 _ZNK12Type_1cab4706isTypeEPK8TypeInfo
// 0x0034fd0 _ZNK12Type_1cab4708typeInfoEv
// 0x0035030 _ZN12Type_1cab47012registerSelfEv
// 0x0035d70 _ZNK15DerivedTypeInfoI12Type_1cab480E9isDerivedEPK8TypeInfo
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab480 : Type_1cab3e8 {
    Type_1cab480() {}
    TYPE_INFO(Type_1cab480, Type_1cab3e8);
};

struct Type_1cab470 : Type_1cab480 {
    Type_1cab470();
    TYPE_INFO(Type_1cab470, Type_1cab480);
    REGISTER_SELF(Type_1cab470, NoList)
};

Type_1cab470::Type_1cab470() {}
