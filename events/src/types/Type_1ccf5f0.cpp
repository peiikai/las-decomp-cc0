// 0x0ad8ba0 _ZNSt3__110shared_ptrI12Type_1ccf5f0ED2Ev
// 0x10b3020 _ZNK12Type_1ccf5f06isTypeEPK8TypeInfo
// 0x10b31f0 _ZNK12Type_1ccf5f08typeInfoEv
// 0x10b3210 _ZN12Type_1ccf5f012registerSelfEv
// 0x10b3300 _Z6lockAsI12Type_1ccf5f011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x10b3430 _ZN12Type_1ccf5f014staticTypeInfoEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cab3b8 : Type_1cab348 {
    Type_1cab3b8() {}
    TYPE_INFO(Type_1cab3b8, Type_1cab348);
};

struct Type_1cab3a8 : Type_1cab3b8 {
    Type_1cab3a8();
    TYPE_INFO(Type_1cab3a8, Type_1cab3b8);
};

struct Type_1ccf5f0 : Type_1cab3a8 {
    Type_1ccf5f0();
    TYPE_INFO(Type_1ccf5f0, Type_1cab3a8);
    REGISTER_SELF(Type_1ccf5f0, NoList)
};

Type_1ccf5f0::Type_1ccf5f0() {}
