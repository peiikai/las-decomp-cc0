// 0x0374070 _ZNSt3__110shared_ptrI12Type_1caf238ED2Ev
// 0x0374ac0 _ZNK12Type_1caf2386isTypeEPK8TypeInfo
// 0x0374b10 _ZNK12Type_1caf2388typeInfoEv
// 0x0374b30 _ZN12Type_1caf23812registerSelfEv
// 0x0375070 _Z6lockAsI12Type_1caf23811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x03751a0 _ZN12Type_1caf23814staticTypeInfoEv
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

struct Type_1caf238 : Type_1cae060 {
    Type_1caf238();
    TYPE_INFO(Type_1caf238, Type_1cae060);
    REGISTER_SELF(Type_1caf238, NoList)
};

Type_1caf238::Type_1caf238() {}
