// 0x104f2d0 _ZNK12Type_1cc8eb06isTypeEPK8TypeInfo
// 0x104f4c0 _ZNK12Type_1cc8eb08typeInfoEv
// 0x104f520 _ZN12Type_1cc8eb012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cab2f8 : Type_1cab348 {
    Type_1cab2f8();
    TYPE_INFO(Type_1cab2f8, Type_1cab348);
};

struct Type_1cc8eb0 : Type_1cab2f8 {
    Type_1cc8eb0();
    TYPE_INFO(Type_1cc8eb0, Type_1cab2f8);
    REGISTER_SELF(Type_1cc8eb0, NoList)
};

Type_1cc8eb0::Type_1cc8eb0() {}
