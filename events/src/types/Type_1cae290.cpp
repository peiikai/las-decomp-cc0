// 0x0188f70 _ZNSt3__110shared_ptrI12Type_1cae290ED2Ev
// 0x01a1880 _ZNK12Type_1cae2906isTypeEPK8TypeInfo
// 0x01a18d0 _ZNK12Type_1cae2908typeInfoEv
// 0x01a18f0 _ZN12Type_1cae29012registerSelfEv
// 0x01a1e30 _Z6lockAsI12Type_1cae29011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x01a1f60 _ZN12Type_1cae29014staticTypeInfoEv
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

struct Type_1cae290 : Type_1cae060 {
    Type_1cae290();
    TYPE_INFO(Type_1cae290, Type_1cae060);
    REGISTER_SELF(Type_1cae290, NoList)
};

Type_1cae290::Type_1cae290() {}
