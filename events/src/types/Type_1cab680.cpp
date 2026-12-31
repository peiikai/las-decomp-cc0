// 0x0064440 _ZNK15DerivedTypeInfoI12Type_1cab680E9isDerivedEPK8TypeInfo
// 0x08fd950 _ZNK12Type_1cab6806isTypeEPK8TypeInfo
// 0x08fdae0 _ZNK12Type_1cab6808typeInfoEv
// 0x08fdb40 _ZN12Type_1cab68012registerSelfEv
// 0x08ffa50 _Z6lockAsI12Type_1cab68011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab680 : Type_1cab3e8 {
    Type_1cab680();
    TYPE_INFO(Type_1cab680, Type_1cab3e8);
    REGISTER_SELF(Type_1cab680, NoList)
};

Type_1cab680::Type_1cab680() {}
