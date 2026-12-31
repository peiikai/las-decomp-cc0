// 0x0264eb0 _ZNK12Type_1cae9906isTypeEPK8TypeInfo
// 0x0265030 _ZNK12Type_1cae9908typeInfoEv
// 0x0265050 _ZN12Type_1cae99012registerSelfEv
// 0x02659f0 _Z6lockAsI12Type_1cae99011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0265b20 _ZNSt3__110shared_ptrI12Type_1cae990ED2Ev
// 0x0265b80 _ZN12Type_1cae99014staticTypeInfoEv
// 0x026cfe0 _ZNK15DerivedTypeInfoI12Type_1cae990E9isDerivedEPK8TypeInfo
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

struct Type_1cae990 : Type_1cab400 {
    Type_1cae990();
    TYPE_INFO(Type_1cae990, Type_1cab400);
    REGISTER_SELF(Type_1cae990, NoList)
};

Type_1cae990::Type_1cae990() {}
