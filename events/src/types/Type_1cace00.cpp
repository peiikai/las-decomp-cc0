// 0x0135180 _ZNK12Type_1cace006isTypeEPK8TypeInfo
// 0x0135310 _ZNK12Type_1cace008typeInfoEv
// 0x0135370 _ZN12Type_1cace0012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cace00 : Type_1cab348 {
    Type_1cace00();
    TYPE_INFO(Type_1cace00, Type_1cab348);
    REGISTER_SELF(Type_1cace00, NoList)
};

Type_1cace00::Type_1cace00() {}
