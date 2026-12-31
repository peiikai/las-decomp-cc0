// 0x044f3d0 _ZNSt3__110shared_ptrI12Type_1cafae8ED2Ev
// 0x0453440 _ZNK12Type_1cafae86isTypeEPK8TypeInfo
// 0x0453490 _ZNK12Type_1cafae88typeInfoEv
// 0x04534b0 _ZN12Type_1cafae812registerSelfEv
// 0x04539f0 _Z6lockAsI12Type_1cafae811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0453b20 _ZN12Type_1cafae814staticTypeInfoEv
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

struct Type_1cab4a0 : Type_1cab3b8 {
    Type_1cab4a0();
    TYPE_INFO(Type_1cab4a0, Type_1cab3b8);
};

struct Type_1caccd8 : Type_1cab4a0 {
    Type_1caccd8();
    TYPE_INFO(Type_1caccd8, Type_1cab4a0);
};

struct Type_1cae060 : Type_1caccd8 {
    Type_1cae060();
    TYPE_INFO(Type_1cae060, Type_1caccd8);
};

struct Type_1cafae8 : Type_1cae060 {
    Type_1cafae8();
    TYPE_INFO(Type_1cafae8, Type_1cae060);
    REGISTER_SELF(Type_1cafae8, NoList)
};

Type_1cafae8::Type_1cafae8() {}
