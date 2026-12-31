// 0x0a951c0 _ZNSt3__110shared_ptrI12Type_1cb8a00ED2Ev
// 0x0a95cd0 _ZNK12Type_1cb8a006isTypeEPK8TypeInfo
// 0x0a95e00 _ZNK12Type_1cb8a008typeInfoEv
// 0x0a95e20 _ZN12Type_1cb8a0012registerSelfEv
// 0x0a960d0 _Z6lockAsI12Type_1cb8a0011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a97890 _ZN12Type_1cb8a0014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8a00 : Type_1cab510 {
    Type_1cb8a00();
    TYPE_INFO(Type_1cb8a00, Type_1cab510);
    REGISTER_SELF(Type_1cb8a00, NoList)
};

Type_1cb8a00::Type_1cb8a00() {}
