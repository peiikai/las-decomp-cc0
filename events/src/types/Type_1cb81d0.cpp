// 0x09397a0 _ZNK12Type_1cb81d06isTypeEPK8TypeInfo
// 0x0939930 _ZNK12Type_1cb81d08typeInfoEv
// 0x0939990 _ZN12Type_1cb81d012registerSelfEv
// 0x093ed30 _Z6lockAsI12Type_1cb81d011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb81d0 : Type_1cab510 {
    Type_1cb81d0();
    TYPE_INFO(Type_1cb81d0, Type_1cab510);
    REGISTER_SELF(Type_1cb81d0, NoList)
};

Type_1cb81d0::Type_1cb81d0() {}
