// 0x0b90780 _ZNSt3__110shared_ptrI12Type_1cb9270ED2Ev
// 0x0b92c60 _ZNK12Type_1cb92706isTypeEPK8TypeInfo
// 0x0b92d90 _ZNK12Type_1cb92708typeInfoEv
// 0x0b92db0 _ZN12Type_1cb927012registerSelfEv
// 0x0b94fa0 _Z6lockAsI12Type_1cb927011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0b950d0 _ZN12Type_1cb927014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb9270 : Type_1cab510 {
    Type_1cb9270();
    TYPE_INFO(Type_1cb9270, Type_1cab510);
    REGISTER_SELF(Type_1cb9270, NoList)
};

Type_1cb9270::Type_1cb9270() {}
