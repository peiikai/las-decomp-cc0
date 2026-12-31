// 0x00e36a0 _ZNK12Type_1cab3986isTypeEPK8TypeInfo
// 0x00e38f0 _ZNK12Type_1cab3988typeInfoEv
// 0x00e3950 _ZN12Type_1cab39812registerSelfEv
// 0x00e3c70 _Z6lockAsI12Type_1cab39811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cab3b8 : Type_1cab348 {
    Type_1cab3b8() {}
    TYPE_INFO(Type_1cab3b8, Type_1cab348);
};

struct Type_1cab3a8 : Type_1cab3b8 {
    Type_1cab3a8();
    TYPE_INFO(Type_1cab3a8, Type_1cab3b8);
};

struct Type_1cab398 : Type_1cab3a8 {
    Type_1cab398();
    TYPE_INFO(Type_1cab398, Type_1cab3a8);
    REGISTER_SELF(Type_1cab398, NoList)
};

Type_1cab398::Type_1cab398() {}
