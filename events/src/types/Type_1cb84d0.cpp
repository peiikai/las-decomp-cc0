// 0x09dbd40 _ZNK12Type_1cb84d06isTypeEPK8TypeInfo
// 0x09dbed0 _ZNK12Type_1cb84d08typeInfoEv
// 0x09dbf30 _ZN12Type_1cb84d012registerSelfEv
// 0x09dc030 _Z6lockAsI12Type_1cb84d011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb84d0 : Type_1cab3e8 {
    Type_1cb84d0();
    TYPE_INFO(Type_1cb84d0, Type_1cab3e8);
    REGISTER_SELF(Type_1cb84d0, NoList)
};

Type_1cb84d0::Type_1cb84d0() {}
