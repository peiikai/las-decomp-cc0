// 0x0074b20 _ZNK12Type_1cab7006isTypeEPK8TypeInfo
// 0x0074cb0 _ZNK12Type_1cab7008typeInfoEv
// 0x0074d10 _ZN12Type_1cab70012registerSelfEv
// 0x0074f80 _Z6lockAsI12Type_1cab70011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab700 : Type_1cab3e8 {
    Type_1cab700();
    TYPE_INFO(Type_1cab700, Type_1cab3e8);
    REGISTER_SELF(Type_1cab700, NoList)
};

Type_1cab700::Type_1cab700() {}
