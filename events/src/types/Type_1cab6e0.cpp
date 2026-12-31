// 0x0070990 _ZNK12Type_1cab6e06isTypeEPK8TypeInfo
// 0x0070b20 _ZNK12Type_1cab6e08typeInfoEv
// 0x0070b80 _ZN12Type_1cab6e012registerSelfEv
// 0x0070c60 _Z6lockAsI12Type_1cab6e011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab6e0 : Type_1cab3e8 {
    Type_1cab6e0();
    TYPE_INFO(Type_1cab6e0, Type_1cab3e8);
    REGISTER_SELF(Type_1cab6e0, NoList)
};

Type_1cab6e0::Type_1cab6e0() {}
