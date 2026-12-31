// 0x0c6e2d0 _ZNK12Type_1cb99b06isTypeEPK8TypeInfo
// 0x0c6e460 _ZNK12Type_1cb99b08typeInfoEv
// 0x0c6e4c0 _ZN12Type_1cb99b012registerSelfEv
// 0x0c6ed50 _Z6lockAsI12Type_1cb99b011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb99b0 : Type_1cab510 {
    Type_1cb99b0();
    TYPE_INFO(Type_1cb99b0, Type_1cab510);
    REGISTER_SELF(Type_1cb99b0, NoList)
};

Type_1cb99b0::Type_1cb99b0() {}
