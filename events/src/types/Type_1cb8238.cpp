// 0x0975060 _ZNK12Type_1cb82386isTypeEPK8TypeInfo
// 0x0975150 _ZNK12Type_1cb82388typeInfoEv
// 0x09751b0 _ZN12Type_1cb823812registerSelfEv
// 0x0975470 _Z6lockAsI12Type_1cb823811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0976470 _ZNK15DerivedTypeInfoI12Type_1cb8248E9isDerivedEPK8TypeInfo
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab400 : Type_1cab3e8 {
    Type_1cab400() {}
    TYPE_INFO(Type_1cab400, Type_1cab3e8);
};

struct Type_1cb8220 : Type_1cab400 {
    Type_1cb8220();
    TYPE_INFO(Type_1cb8220, Type_1cab400);
};

struct Type_1cb8248 : Type_1cb8220 {
    Type_1cb8248() {}
    TYPE_INFO(Type_1cb8248, Type_1cb8220);
};

struct Type_1cb8238 : Type_1cb8248 {
    Type_1cb8238();
    TYPE_INFO(Type_1cb8238, Type_1cb8248);
    REGISTER_SELF(Type_1cb8238, NoList)
};

Type_1cb8238::Type_1cb8238() {}
