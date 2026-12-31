// 0x03fd9e0 _ZNK15DerivedTypeInfoI12Type_1caf720E9isDerivedEPK8TypeInfo
// 0x03fda30 _ZN12Type_1caf72014staticTypeInfoEv
// 0x041da80 _ZNK12Type_1caf7206isTypeEPK8TypeInfo
// 0x041dc00 _ZNK12Type_1caf7208typeInfoEv
// 0x041dc20 _ZN12Type_1caf72012registerSelfEv
// 0x041dcd0 _Z6lockAsI12Type_1caf72011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x041de00 _ZNSt3__110shared_ptrI12Type_1caf720ED2Ev
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab400 : Type_1cab3e8 {
    Type_1cab400() {}
    TYPE_INFO(Type_1cab400, Type_1cab3e8);
};

struct Type_1caf720 : Type_1cab400 {
    Type_1caf720();
    TYPE_INFO(Type_1caf720, Type_1cab400);
    REGISTER_SELF(Type_1caf720, NoList)
};

Type_1caf720::Type_1caf720() {}
