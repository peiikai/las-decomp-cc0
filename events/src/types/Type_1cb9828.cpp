// 0x0c3dc20 _ZNK12Type_1cb98286isTypeEPK8TypeInfo
// 0x0c3ded0 _ZNK12Type_1cb98288typeInfoEv
// 0x0c3df30 _ZN12Type_1cb982812registerSelfEv
// 0x0c3e100 _Z6lockAsI12Type_1cb982811SceneObjectENSt3__110shared_ptrIT_EERT0_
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

struct Type_1cace70 : Type_1cab3a8 {
    Type_1cace70();
    TYPE_INFO(Type_1cace70, Type_1cab3a8);
};

struct Type_1cb9828 : Type_1cace70 {
    Type_1cb9828();
    TYPE_INFO(Type_1cb9828, Type_1cace70);
    REGISTER_SELF(Type_1cb9828, NoList)
};

Type_1cb9828::Type_1cb9828() {}
