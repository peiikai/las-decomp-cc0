// 0x007eb60 _ZNK12Type_1cab7806isTypeEPK8TypeInfo
// 0x007ecf0 _ZNK12Type_1cab7808typeInfoEv
// 0x007ed50 _ZN12Type_1cab78012registerSelfEv
// 0x007efc0 _Z6lockAsI12Type_1cab78011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab780 : Type_1cab3e8 {
    Type_1cab780();
    TYPE_INFO(Type_1cab780, Type_1cab3e8);
    REGISTER_SELF(Type_1cab780, NoList)
};

Type_1cab780::Type_1cab780() {}
