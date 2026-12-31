// 0x05d2ca0 _ZNSt3__110shared_ptrI12Type_1cb0748ED2Ev
// 0x05d6810 _ZNK12Type_1cb07486isTypeEPK8TypeInfo
// 0x05d6860 _ZNK12Type_1cb07488typeInfoEv
// 0x05d6880 _ZN12Type_1cb074812registerSelfEv
// 0x05d6dc0 _Z6lockAsI12Type_1cb074811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x05d6ef0 _ZN12Type_1cb074814staticTypeInfoEv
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

struct Type_1cb0748 : Type_1cae060 {
    Type_1cb0748();
    TYPE_INFO(Type_1cb0748, Type_1cae060);
    REGISTER_SELF(Type_1cb0748, NoList)
};

Type_1cb0748::Type_1cb0748() {}
