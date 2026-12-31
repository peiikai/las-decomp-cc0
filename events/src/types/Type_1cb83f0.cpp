// 0x09b1040 _ZNK12Type_1cb83f06isTypeEPK8TypeInfo
// 0x09b1230 _ZNK12Type_1cb83f08typeInfoEv
// 0x09b1290 _ZN12Type_1cb83f012registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab3f8 : Type_1cab328 {
    Type_1cab3f8();
    TYPE_INFO(Type_1cab3f8, Type_1cab328);
};

struct Type_1caccc8 : Type_1cab3f8 {
    Type_1caccc8();
    TYPE_INFO(Type_1caccc8, Type_1cab3f8);
};

struct Type_1cb83f0 : Type_1caccc8 {
    Type_1cb83f0();
    TYPE_INFO(Type_1cb83f0, Type_1caccc8);
    REGISTER_SELF(Type_1cb83f0, NoList)
};

Type_1cb83f0::Type_1cb83f0() {}
