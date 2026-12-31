// 0x0a70d20 _ZNSt3__110shared_ptrI12Type_1cb88c8ED2Ev
// 0x0a71bf0 _ZNK12Type_1cb88c86isTypeEPK8TypeInfo
// 0x0a71d20 _ZNK12Type_1cb88c88typeInfoEv
// 0x0a71d40 _ZN12Type_1cb88c812registerSelfEv
// 0x0a76530 _Z6lockAsI12Type_1cb88c811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a76660 _ZN12Type_1cb88c814staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb88c8 : Type_1cab510 {
    Type_1cb88c8();
    TYPE_INFO(Type_1cb88c8, Type_1cab510);
    REGISTER_SELF(Type_1cb88c8, NoList)
};

Type_1cb88c8::Type_1cb88c8() {}
