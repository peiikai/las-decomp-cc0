// 0x0b71df0 _ZNSt3__110shared_ptrI12Type_1cc8ec0ED2Ev
// 0x1050fc0 _ZNK12Type_1cc8ec06isTypeEPK8TypeInfo
// 0x10510f0 _ZNK12Type_1cc8ec08typeInfoEv
// 0x1051110 _ZN12Type_1cc8ec012registerSelfEv
// 0x10511e0 _Z6lockAsI12Type_1cc8ec011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x10515d0 _ZN12Type_1cc8ec014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cc8ec0 : Type_1cab348 {
    Type_1cc8ec0();
    TYPE_INFO(Type_1cc8ec0, Type_1cab348);
    REGISTER_SELF(Type_1cc8ec0, NoList)
};

Type_1cc8ec0::Type_1cc8ec0() {}
