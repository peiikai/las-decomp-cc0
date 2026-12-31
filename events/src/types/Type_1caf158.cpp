// 0x0368860 _ZNK15DerivedTypeInfoI12Type_1caf158E9isDerivedEPK8TypeInfo
// 0x0c7d370 _ZNK12Type_1caf1586isTypeEPK8TypeInfo
// 0x0c7d500 _ZNK12Type_1caf1588typeInfoEv
// 0x0c7d560 _ZN12Type_1caf15812registerSelfEv
// 0x0c7e5f0 _Z6lockAsI12Type_1caf15811SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1caf158 : Type_1cab3e8 {
    Type_1caf158();
    TYPE_INFO(Type_1caf158, Type_1cab3e8);
    REGISTER_SELF(Type_1caf158, NoList)
};

Type_1caf158::Type_1caf158() {}
