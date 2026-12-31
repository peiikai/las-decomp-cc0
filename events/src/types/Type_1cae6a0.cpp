// 0x0207eb0 _ZNK15DerivedTypeInfoI12Type_1cae6a0E9isDerivedEPK8TypeInfo
// 0x0cc83c0 _ZNK12Type_1cae6a06isTypeEPK8TypeInfo
// 0x0cc8550 _ZNK12Type_1cae6a08typeInfoEv
// 0x0cc85b0 _ZN12Type_1cae6a012registerSelfEv
// 0x0cc9250 _Z6lockAsI12Type_1cae6a011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cae6a0 : Type_1cab3e8 {
    Type_1cae6a0();
    TYPE_INFO(Type_1cae6a0, Type_1cab3e8);
    REGISTER_SELF(Type_1cae6a0, NoList)
};

Type_1cae6a0::Type_1cae6a0() {}
