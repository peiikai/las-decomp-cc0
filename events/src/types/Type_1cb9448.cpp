// 0x0bf2d80 _ZNK12Type_1cb94486isTypeEPK8TypeInfo
// 0x0bf2f70 _ZNK12Type_1cb94488typeInfoEv
// 0x0bf2fd0 _ZN12Type_1cb944812registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cacb50 : Type_1cab328 {
    Type_1cacb50();
    TYPE_INFO(Type_1cacb50, Type_1cab328);
};

struct Type_1cb9458 : Type_1cacb50 {
    Type_1cb9458();
    TYPE_INFO(Type_1cb9458, Type_1cacb50);
};

struct Type_1cb9448 : Type_1cb9458 {
    Type_1cb9448();
    TYPE_INFO(Type_1cb9448, Type_1cb9458);
    REGISTER_SELF(Type_1cb9448, NoList)
};

Type_1cb9448::Type_1cb9448() {}
