// 0x0b17e70 _ZNK12Type_1cb8ee06isTypeEPK8TypeInfo
// 0x0b18000 _ZNK12Type_1cb8ee08typeInfoEv
// 0x0b18060 _ZN12Type_1cb8ee012registerSelfEv
// 0x0b18660 _Z6lockAsI12Type_1cb8ee011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb8ee0 : Type_1cab3e8 {
    Type_1cb8ee0();
    TYPE_INFO(Type_1cb8ee0, Type_1cab3e8);
    REGISTER_SELF(Type_1cb8ee0, NoList)
};

Type_1cb8ee0::Type_1cb8ee0() {}
