// 0x0350420 _ZNK12Type_1caf0506isTypeEPK8TypeInfo
// 0x0350510 _ZNK12Type_1caf0508typeInfoEv
// 0x0350570 _ZN12Type_1caf05012registerSelfEv
// 0x03509d0 _Z6lockAsI12Type_1caf05011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0351bb0 _ZNK15DerivedTypeInfoI12Type_1caf060E9isDerivedEPK8TypeInfo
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

struct Type_1caf030 : Type_1cab400 {
    Type_1caf030();
    TYPE_INFO(Type_1caf030, Type_1cab400);
};

struct Type_1caf060 : Type_1caf030 {
    Type_1caf060() {}
    TYPE_INFO(Type_1caf060, Type_1caf030);
};

struct Type_1caf050 : Type_1caf060 {
    Type_1caf050();
    TYPE_INFO(Type_1caf050, Type_1caf060);
    REGISTER_SELF(Type_1caf050, NoList)
};

Type_1caf050::Type_1caf050() {}
