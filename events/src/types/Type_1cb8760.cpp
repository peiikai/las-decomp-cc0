// 0x0a3f4e0 _ZNSt3__110shared_ptrI12Type_1cb8760ED2Ev
// 0x0a3ff20 _ZNK12Type_1cb87606isTypeEPK8TypeInfo
// 0x0a40050 _ZNK12Type_1cb87608typeInfoEv
// 0x0a40070 _ZN12Type_1cb876012registerSelfEv
// 0x0a40a00 _Z6lockAsI12Type_1cb876011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a411b0 _ZN12Type_1cb876014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8760 : Type_1cab510 {
    Type_1cb8760();
    TYPE_INFO(Type_1cb8760, Type_1cab510);
    REGISTER_SELF(Type_1cb8760, NoList)
};

Type_1cb8760::Type_1cb8760() {}
