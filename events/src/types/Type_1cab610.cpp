// 0x09e31f0 _ZNK12Type_1cab6106isTypeEPK8TypeInfo
// 0x09e3380 _ZNK12Type_1cab6108typeInfoEv
// 0x09e33e0 _ZN12Type_1cab61012registerSelfEv
// 0x09e54b0 _Z6lockAsI12Type_1cab61011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab610 : Type_1cab3e8 {
    Type_1cab610();
    TYPE_INFO(Type_1cab610, Type_1cab3e8);
    REGISTER_SELF(Type_1cab610, NoList)
};

Type_1cab610::Type_1cab610() {}
