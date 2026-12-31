// 0x0aa9630 _ZNK12Type_1cb8b206isTypeEPK8TypeInfo
// 0x0aa97c0 _ZNK12Type_1cb8b208typeInfoEv
// 0x0aa9820 _ZN12Type_1cb8b2012registerSelfEv
// 0x0aa9ca0 _Z6lockAsI12Type_1cb8b2011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb8b20 : Type_1cab3e8 {
    Type_1cb8b20();
    TYPE_INFO(Type_1cb8b20, Type_1cab3e8);
    REGISTER_SELF(Type_1cb8b20, NoList)
};

Type_1cb8b20::Type_1cb8b20() {}
