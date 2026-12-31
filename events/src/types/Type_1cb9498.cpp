// 0x0bfc790 _ZNSt3__110shared_ptrI12Type_1cb9498ED2Ev
// 0x0bfd700 _ZNK12Type_1cb94986isTypeEPK8TypeInfo
// 0x0bfd830 _ZNK12Type_1cb94988typeInfoEv
// 0x0bfd850 _ZN12Type_1cb949812registerSelfEv
// 0x0bfe5a0 _Z6lockAsI12Type_1cb949811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0bfe6d0 _ZN12Type_1cb949814staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb9498 : Type_1cab510 {
    Type_1cb9498();
    TYPE_INFO(Type_1cb9498, Type_1cab510);
    REGISTER_SELF(Type_1cb9498, NoList)
};

Type_1cb9498::Type_1cb9498() {}
