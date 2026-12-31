// 0x0357d90 _ZNSt3__110shared_ptrI12Type_1caf128ED2Ev
// 0x0360400 _ZNK12Type_1caf1286isTypeEPK8TypeInfo
// 0x0360450 _ZNK12Type_1caf1288typeInfoEv
// 0x0360470 _ZN12Type_1caf12812registerSelfEv
// 0x03609b0 _Z6lockAsI12Type_1caf12811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0360ae0 _ZN12Type_1caf12814staticTypeInfoEv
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

struct Type_1caf128 : Type_1cae060 {
    Type_1caf128();
    TYPE_INFO(Type_1caf128, Type_1cae060);
    REGISTER_SELF(Type_1caf128, NoList)
};

Type_1caf128::Type_1caf128() {}
