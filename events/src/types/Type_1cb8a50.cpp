// 0x0a99720 _ZNSt3__110shared_ptrI12Type_1cb8a50ED2Ev
// 0x0a9a700 _ZNK12Type_1cb8a506isTypeEPK8TypeInfo
// 0x0a9a830 _ZNK12Type_1cb8a508typeInfoEv
// 0x0a9a850 _ZN12Type_1cb8a5012registerSelfEv
// 0x0a9b4f0 _Z6lockAsI12Type_1cb8a5011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a9b620 _ZN12Type_1cb8a5014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8a50 : Type_1cab510 {
    Type_1cb8a50();
    TYPE_INFO(Type_1cb8a50, Type_1cab510);
    REGISTER_SELF(Type_1cb8a50, NoList)
};

Type_1cb8a50::Type_1cb8a50() {}
