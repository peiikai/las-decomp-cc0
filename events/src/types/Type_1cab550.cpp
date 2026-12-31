// 0x00458d0 _ZNK12Type_1cab5506isTypeEPK8TypeInfo
// 0x0045a60 _ZNK12Type_1cab5508typeInfoEv
// 0x0045ac0 _ZN12Type_1cab55012registerSelfEv
// 0x0045d20 _Z6lockAsI12Type_1cab55011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab550 : Type_1cab3e8 {
    Type_1cab550();
    TYPE_INFO(Type_1cab550, Type_1cab3e8);
    REGISTER_SELF(Type_1cab550, NoList)
};

Type_1cab550::Type_1cab550() {}
