// 0x0a27150 _ZNK12Type_1cb86606isTypeEPK8TypeInfo
// 0x0a272e0 _ZNK12Type_1cb86608typeInfoEv
// 0x0a27340 _ZN12Type_1cb866012registerSelfEv
// 0x0a27d90 _Z6lockAsI12Type_1cb866011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8660 : Type_1cab510 {
    Type_1cb8660();
    TYPE_INFO(Type_1cb8660, Type_1cab510);
    REGISTER_SELF(Type_1cb8660, NoList)
};

Type_1cb8660::Type_1cb8660() {}
