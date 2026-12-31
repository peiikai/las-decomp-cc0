// 0x043f740 _ZNSt3__110shared_ptrI12Type_1cafaa8ED2Ev
// 0x0448ea0 _ZNK12Type_1cafaa86isTypeEPK8TypeInfo
// 0x0448ef0 _ZNK12Type_1cafaa88typeInfoEv
// 0x0448f10 _ZN12Type_1cafaa812registerSelfEv
// 0x0449450 _Z6lockAsI12Type_1cafaa811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0449580 _ZN12Type_1cafaa814staticTypeInfoEv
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

struct Type_1cafaa8 : Type_1cae060 {
    Type_1cafaa8();
    TYPE_INFO(Type_1cafaa8, Type_1cae060);
    REGISTER_SELF(Type_1cafaa8, NoList)
};

Type_1cafaa8::Type_1cafaa8() {}
