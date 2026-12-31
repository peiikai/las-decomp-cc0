// 0x00f2930 _ZNK12Type_1caccf86isTypeEPK8TypeInfo
// 0x00f2a70 _ZNK12Type_1caccf88typeInfoEv
// 0x00f2ad0 _ZN12Type_1caccf812registerSelfEv
// 0x00f2d50 _Z6lockAsI12Type_1caccf811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1caccf8 : Type_1cab328 {
    Type_1caccf8();
    TYPE_INFO(Type_1caccf8, Type_1cab328);
    REGISTER_SELF(Type_1caccf8, NoList)
};

Type_1caccf8::Type_1caccf8() {}
