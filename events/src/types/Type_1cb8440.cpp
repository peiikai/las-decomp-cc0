// 0x09c02a0 _ZNSt3__110shared_ptrI12Type_1cb8440ED2Ev
// 0x09c0ac0 _ZNK12Type_1cb84406isTypeEPK8TypeInfo
// 0x09c0bf0 _ZNK12Type_1cb84408typeInfoEv
// 0x09c0c10 _ZN12Type_1cb844012registerSelfEv
// 0x09c2da0 _Z6lockAsI12Type_1cb844011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x09c2ed0 _ZN12Type_1cb844014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8440 : Type_1cab510 {
    Type_1cb8440();
    TYPE_INFO(Type_1cb8440, Type_1cab510);
    REGISTER_SELF(Type_1cb8440, NoList)
};

Type_1cb8440::Type_1cb8440() {}
