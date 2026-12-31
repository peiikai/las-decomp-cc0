// 0x0a9cf20 _ZNSt3__110shared_ptrI12Type_1cb8a70ED2Ev
// 0x0a9dc80 _ZNK12Type_1cb8a706isTypeEPK8TypeInfo
// 0x0a9ddb0 _ZNK12Type_1cb8a708typeInfoEv
// 0x0a9ddd0 _ZN12Type_1cb8a7012registerSelfEv
// 0x0a9e530 _Z6lockAsI12Type_1cb8a7011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0a9e660 _ZN12Type_1cb8a7014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab510 : Type_1cab328 {
    Type_1cab510();
    TYPE_INFO(Type_1cab510, Type_1cab328);
};

struct Type_1cb8a70 : Type_1cab510 {
    Type_1cb8a70();
    TYPE_INFO(Type_1cb8a70, Type_1cab510);
    REGISTER_SELF(Type_1cb8a70, NoList)
};

Type_1cb8a70::Type_1cb8a70() {}
