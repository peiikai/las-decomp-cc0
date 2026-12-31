// 0x0a430b0 _ZNK12Type_1cb87706isTypeEPK8TypeInfo
// 0x0a43240 _ZNK12Type_1cb87708typeInfoEv
// 0x0a432a0 _ZN12Type_1cb877012registerSelfEv
// 0x0a43a60 _Z6lockAsI12Type_1cb877011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cb8770 : Type_1cab3e8 {
    Type_1cb8770();
    TYPE_INFO(Type_1cb8770, Type_1cab3e8);
    REGISTER_SELF(Type_1cb8770, NoList)
};

Type_1cb8770::Type_1cb8770() {}
