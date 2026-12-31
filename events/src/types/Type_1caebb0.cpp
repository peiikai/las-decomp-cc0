// 0x027aa50 _ZNK12Type_1caebb06isTypeEPK8TypeInfo
// 0x027abd0 _ZNK12Type_1caebb08typeInfoEv
// 0x027abf0 _ZN12Type_1caebb012registerSelfEv
// 0x027b590 _Z6lockAsI12Type_1caebb011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x027b6c0 _ZNSt3__110shared_ptrI12Type_1caebb0ED2Ev
// 0x027b720 _ZN12Type_1caebb014staticTypeInfoEv
// 0x027fd10 _ZNK15DerivedTypeInfoI12Type_1caebb0E9isDerivedEPK8TypeInfo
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

struct Type_1caebb0 : Type_1cab400 {
    Type_1caebb0();
    TYPE_INFO(Type_1caebb0, Type_1cab400);
    REGISTER_SELF(Type_1caebb0, NoList)
};

Type_1caebb0::Type_1caebb0() {}
