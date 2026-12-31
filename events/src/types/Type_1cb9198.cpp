// 0x0b86cc0 _ZNK12Type_1cb91986isTypeEPK8TypeInfo
// 0x0b86e50 _ZNK12Type_1cb91988typeInfoEv
// 0x0b86eb0 _ZN12Type_1cb919812registerSelfEv
// 0x0b87620 _Z6lockAsI12Type_1cb919811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb9198 : Type_1cab3e8 {
    Type_1cb9198();
    TYPE_INFO(Type_1cb9198, Type_1cab3e8);
    REGISTER_SELF(Type_1cb9198, NoList)
};

Type_1cb9198::Type_1cb9198() {}
