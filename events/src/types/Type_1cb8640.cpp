// 0x0a22920 _ZNSt3__110shared_ptrI12Type_1cb8640ED2Ev
// 0x0a233b0 _ZNK12Type_1cb86406isTypeEPK8TypeInfo
// 0x0a234e0 _ZNK12Type_1cb86408typeInfoEv
// 0x0a23500 _ZN12Type_1cb864012registerSelfEv
// 0x0a23870 _Z6lockAsI12Type_1cb864011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a239a0 _ZN12Type_1cb864014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8640 : Type_1cab510 {
    Type_1cb8640();
    TYPE_INFO(Type_1cb8640, Type_1cab510);
    REGISTER_SELF(Type_1cb8640, NoList)
};

Type_1cb8640::Type_1cb8640() {}
