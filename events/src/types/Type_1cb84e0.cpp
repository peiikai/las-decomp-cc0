// 0x09dc5b0 _ZNK12Type_1cb84e06isTypeEPK8TypeInfo
// 0x09dc740 _ZNK12Type_1cb84e08typeInfoEv
// 0x09dc7a0 _ZN12Type_1cb84e012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb84e0 : Type_1cab510 {
    Type_1cb84e0();
    TYPE_INFO(Type_1cb84e0, Type_1cab510);
    REGISTER_SELF(Type_1cb84e0, NoList)
};

Type_1cb84e0::Type_1cb84e0() {}
