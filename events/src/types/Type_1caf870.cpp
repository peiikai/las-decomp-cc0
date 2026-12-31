// 0x041fd00 _ZNSt3__110shared_ptrI12Type_1caf870ED2Ev
// 0x04262e0 _ZNK12Type_1caf8706isTypeEPK8TypeInfo
// 0x0426330 _ZNK12Type_1caf8708typeInfoEv
// 0x0426350 _ZN12Type_1caf87012registerSelfEv
// 0x0426890 _Z6lockAsI12Type_1caf87011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x04269c0 _ZN12Type_1caf87014staticTypeInfoEv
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

struct Type_1caf870 : Type_1cae060 {
    Type_1caf870();
    TYPE_INFO(Type_1caf870, Type_1cae060);
    REGISTER_SELF(Type_1caf870, NoList)
};

Type_1caf870::Type_1caf870() {}
