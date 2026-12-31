// 0x0960430 _ZNK12Type_1cacd186isTypeEPK8TypeInfo
// 0x09605c0 _ZNK12Type_1cacd188typeInfoEv
// 0x0960620 _ZN12Type_1cacd1812registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cacd18 : Type_1cab348 {
    Type_1cacd18();
    TYPE_INFO(Type_1cacd18, Type_1cab348);
    REGISTER_SELF(Type_1cacd18, NoList)
};

Type_1cacd18::Type_1cacd18() {}
