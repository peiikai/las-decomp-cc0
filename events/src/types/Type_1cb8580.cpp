// 0x0a070f0 _ZNK12Type_1cb85806isTypeEPK8TypeInfo
// 0x0a07280 _ZNK12Type_1cb85808typeInfoEv
// 0x0a072e0 _ZN12Type_1cb858012registerSelfEv
// 0x0a073e0 _Z6lockAsI12Type_1cb858011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb8580 : Type_1cab3e8 {
    Type_1cb8580();
    TYPE_INFO(Type_1cb8580, Type_1cab3e8);
    REGISTER_SELF(Type_1cb8580, NoList)
};

Type_1cb8580::Type_1cb8580() {}
