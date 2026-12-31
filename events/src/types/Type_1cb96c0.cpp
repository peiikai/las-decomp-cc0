// 0x0c345f0 _ZNSt3__110shared_ptrI12Type_1cb96c0ED2Ev
// 0x0c35100 _ZNK12Type_1cb96c06isTypeEPK8TypeInfo
// 0x0c35230 _ZNK12Type_1cb96c08typeInfoEv
// 0x0c35250 _ZN12Type_1cb96c012registerSelfEv
// 0x0c36ae0 _Z6lockAsI12Type_1cb96c011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c36c10 _ZN12Type_1cb96c014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb96c0 : Type_1cab510 {
    Type_1cb96c0();
    TYPE_INFO(Type_1cb96c0, Type_1cab510);
    REGISTER_SELF(Type_1cb96c0, NoList)
};

Type_1cb96c0::Type_1cb96c0() {}
