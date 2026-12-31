// 0x0c807f0 _ZNK12Type_1cb9a886isTypeEPK8TypeInfo
// 0x0c80980 _ZNK12Type_1cb9a888typeInfoEv
// 0x0c809e0 _ZN12Type_1cb9a8812registerSelfEv
// 0x0c820d0 _Z6lockAsI12Type_1cb9a8811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb9a88 : Type_1cab510 {
    Type_1cb9a88();
    TYPE_INFO(Type_1cb9a88, Type_1cab510);
    REGISTER_SELF(Type_1cb9a88, NoList)
};

Type_1cb9a88::Type_1cb9a88() {}
