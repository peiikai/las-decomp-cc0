// 0x04646f0 _ZNK12Type_1cafb386isTypeEPK8TypeInfo
// 0x0464870 _ZNK12Type_1cafb388typeInfoEv
// 0x0464890 _ZN12Type_1cafb3812registerSelfEv
// 0x0465230 _Z6lockAsI12Type_1cafb3811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0465360 _ZNSt3__110shared_ptrI12Type_1cafb38ED2Ev
// 0x04653c0 _ZN12Type_1cafb3814staticTypeInfoEv
// 0x0466ba0 _ZNK15DerivedTypeInfoI12Type_1cafb38E9isDerivedEPK8TypeInfo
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

struct Type_1cafb38 : Type_1cab400 {
    Type_1cafb38();
    TYPE_INFO(Type_1cafb38, Type_1cab400);
    REGISTER_SELF(Type_1cafb38, NoList)
};

Type_1cafb38::Type_1cafb38() {}
