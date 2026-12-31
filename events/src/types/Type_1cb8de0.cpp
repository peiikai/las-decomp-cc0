// 0x0b04b30 _ZNK12Type_1cb8de06isTypeEPK8TypeInfo
// 0x0b04cc0 _ZNK12Type_1cb8de08typeInfoEv
// 0x0b04d20 _ZN12Type_1cb8de012registerSelfEv
// 0x0b04fa0 _Z6lockAsI12Type_1cb8de011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb8de0 : Type_1cab3e8 {
    Type_1cb8de0();
    TYPE_INFO(Type_1cb8de0, Type_1cab3e8);
    REGISTER_SELF(Type_1cb8de0, NoList)
};

Type_1cb8de0::Type_1cb8de0() {}
