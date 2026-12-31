// 0x03316d0 _ZNSt3__110shared_ptrI12Type_1caf020ED2Ev
// 0x0348d00 _ZNK12Type_1caf0206isTypeEPK8TypeInfo
// 0x0348d50 _ZNK12Type_1caf0208typeInfoEv
// 0x0348d70 _ZN12Type_1caf02012registerSelfEv
// 0x03492b0 _Z6lockAsI12Type_1caf02011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x03493e0 _ZN12Type_1caf02014staticTypeInfoEv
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

struct Type_1caf020 : Type_1cae060 {
    Type_1caf020();
    TYPE_INFO(Type_1caf020, Type_1cae060);
    REGISTER_SELF(Type_1caf020, NoList)
};

Type_1caf020::Type_1caf020() {}
