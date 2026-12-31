// 0x0a6acb0 _ZNK12Type_1cb88986isTypeEPK8TypeInfo
// 0x0a6ae40 _ZNK12Type_1cb88988typeInfoEv
// 0x0a6aea0 _ZN12Type_1cb889812registerSelfEv
// 0x0a6be30 _Z6lockAsI12Type_1cb889811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8898 : Type_1cab510 {
    Type_1cb8898();
    TYPE_INFO(Type_1cb8898, Type_1cab510);
    REGISTER_SELF(Type_1cb8898, NoList)
};

Type_1cb8898::Type_1cb8898() {}
