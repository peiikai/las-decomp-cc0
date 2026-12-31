// 0x0e3ca80 _ZNK15DerivedTypeInfoI12Type_1cab358E9isDerivedEPK8TypeInfo
// 0x1058430 _ZNK12Type_1cab3586isTypeEPK8TypeInfo
// 0x1058570 _ZNK12Type_1cab3588typeInfoEv
// 0x10585d0 _ZN12Type_1cab35812registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab358 : Type_1cab328 {
    Type_1cab358();
    TYPE_INFO(Type_1cab358, Type_1cab328);
    REGISTER_SELF(Type_1cab358, NoList)
};

Type_1cab358::Type_1cab358() {}
