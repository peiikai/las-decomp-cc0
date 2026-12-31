// 0x0e12050 _ZNK15DerivedTypeInfoI12Type_1cc1a50E9isDerivedEPK8TypeInfo
// 0x0e228e0 _ZNK12Type_1cc1a506isTypeEPK8TypeInfo
// 0x0e22a70 _ZNK12Type_1cc1a508typeInfoEv
// 0x0e22ad0 _ZN12Type_1cc1a5012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cc1a50 : Type_1cab3e8 {
    Type_1cc1a50();
    TYPE_INFO(Type_1cc1a50, Type_1cab3e8);
    REGISTER_SELF(Type_1cc1a50, NoList)
};

Type_1cc1a50::Type_1cc1a50() {}
