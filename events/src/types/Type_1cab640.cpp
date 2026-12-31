// 0x005ba10 _ZNK15DerivedTypeInfoI12Type_1cab640E9isDerivedEPK8TypeInfo
// 0x0066860 _ZNK12Type_1cab6406isTypeEPK8TypeInfo
// 0x00669f0 _ZNK12Type_1cab6408typeInfoEv
// 0x0066a50 _ZN12Type_1cab64012registerSelfEv
// 0x0066ba0 _Z6lockAsI12Type_1cab64011SceneObjectENSt3__110shared_ptrIT_EERT0_
#include "game/SceneObject.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab640 : Type_1cab3e8 {
    Type_1cab640();
    TYPE_INFO(Type_1cab640, Type_1cab3e8);
    REGISTER_SELF(Type_1cab640, NoList)
};

Type_1cab640::Type_1cab640() {}
