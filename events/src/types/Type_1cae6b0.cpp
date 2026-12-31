// 0x020a780 _ZNK12Type_1cae6b06isTypeEPK8TypeInfo
// 0x020a910 _ZNK12Type_1cae6b08typeInfoEv
// 0x020a970 _ZN12Type_1cae6b012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cacb50 : Type_1cab328 {
    Type_1cacb50();
    TYPE_INFO(Type_1cacb50, Type_1cab328);
};

struct Type_1cae6b0 : Type_1cacb50 {
    Type_1cae6b0();
    TYPE_INFO(Type_1cae6b0, Type_1cacb50);
    REGISTER_SELF(Type_1cae6b0, NoList)
};

Type_1cae6b0::Type_1cae6b0() {}
