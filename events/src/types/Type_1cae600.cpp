// 0x01e2ec0 _ZNSt3__110shared_ptrI12Type_1cae600ED2Ev
// 0x01e6ae0 _ZNK12Type_1cae6006isTypeEPK8TypeInfo
// 0x01e6b30 _ZNK12Type_1cae6008typeInfoEv
// 0x01e6b50 _ZN12Type_1cae60012registerSelfEv
// 0x01e7090 _Z6lockAsI12Type_1cae60011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x01e71c0 _ZN12Type_1cae60014staticTypeInfoEv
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

struct Type_1cae600 : Type_1cae060 {
    Type_1cae600();
    TYPE_INFO(Type_1cae600, Type_1cae060);
    REGISTER_SELF(Type_1cae600, NoList)
};

Type_1cae600::Type_1cae600() {}
