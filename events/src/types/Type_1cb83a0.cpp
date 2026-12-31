// 0x09930d0 _ZNK12Type_1cb83a06isTypeEPK8TypeInfo
// 0x0993260 _ZNK12Type_1cb83a08typeInfoEv
// 0x09932c0 _ZN12Type_1cb83a012registerSelfEv
// 0x0993770 _Z6lockAsI12Type_1cb83a011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb83a0 : Type_1cab510 {
    Type_1cb83a0();
    TYPE_INFO(Type_1cb83a0, Type_1cab510);
    REGISTER_SELF(Type_1cb83a0, NoList)
};

Type_1cb83a0::Type_1cb83a0() {}
