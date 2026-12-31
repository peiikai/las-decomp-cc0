// 0x0a91de0 _ZNK12Type_1cb89d06isTypeEPK8TypeInfo
// 0x0a91f70 _ZNK12Type_1cb89d08typeInfoEv
// 0x0a91fd0 _ZN12Type_1cb89d012registerSelfEv
// 0x0a92250 _Z6lockAsI12Type_1cb89d011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb89d0 : Type_1cab3e8 {
    Type_1cb89d0();
    TYPE_INFO(Type_1cb89d0, Type_1cab3e8);
    REGISTER_SELF(Type_1cb89d0, NoList)
};

Type_1cb89d0::Type_1cb89d0() {}
