// 0x0c6a6f0 _ZNK12Type_1cb99706isTypeEPK8TypeInfo
// 0x0c6a8e0 _ZNK12Type_1cb99708typeInfoEv
// 0x0c6a940 _ZN12Type_1cb997012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cacc98 : Type_1cab348 {
    Type_1cacc98();
    TYPE_INFO(Type_1cacc98, Type_1cab348);
};

struct Type_1cb9970 : Type_1cacc98 {
    Type_1cb9970();
    TYPE_INFO(Type_1cb9970, Type_1cacc98);
    REGISTER_SELF(Type_1cb9970, NoList)
};

Type_1cb9970::Type_1cb9970() {}
