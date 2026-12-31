// 0x00222a0 _ZNK15DerivedTypeInfoI12Type_1cab378E9isDerivedEPK8TypeInfo
// 0x1053420 _ZNK12Type_1cab3786isTypeEPK8TypeInfo
// 0x1053560 _ZNK12Type_1cab3788typeInfoEv
// 0x10535c0 _ZN12Type_1cab37812registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab378 : Type_1cab328 {
    Type_1cab378();
    TYPE_INFO(Type_1cab378, Type_1cab328);
    REGISTER_SELF(Type_1cab378, NoList)
};

Type_1cab378::Type_1cab378() {}
