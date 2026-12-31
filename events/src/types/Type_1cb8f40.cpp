// 0x0b196a0 _ZNK12Type_1cb8f406isTypeEPK8TypeInfo
// 0x0b19830 _ZNK12Type_1cb8f408typeInfoEv
// 0x0b19890 _ZN12Type_1cb8f4012registerSelfEv
// 0x0b1b6d0 _Z6lockAsI12Type_1cb8f4011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8f40 : Type_1cab510 {
    Type_1cb8f40();
    TYPE_INFO(Type_1cb8f40, Type_1cab510);
    REGISTER_SELF(Type_1cb8f40, NoList)
};

Type_1cb8f40::Type_1cb8f40() {}
