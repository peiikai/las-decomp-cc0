// 0x0c04d80 _ZNSt3__110shared_ptrI12Type_1cb9548ED2Ev
// 0x0c05890 _ZNK12Type_1cb95486isTypeEPK8TypeInfo
// 0x0c059c0 _ZNK12Type_1cb95488typeInfoEv
// 0x0c059e0 _ZN12Type_1cb954812registerSelfEv
// 0x0c076f0 _Z6lockAsI12Type_1cb954811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c07820 _ZN12Type_1cb954814staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb9548 : Type_1cab510 {
    Type_1cb9548();
    TYPE_INFO(Type_1cb9548, Type_1cab510);
    REGISTER_SELF(Type_1cb9548, NoList)
};

Type_1cb9548::Type_1cb9548() {}
