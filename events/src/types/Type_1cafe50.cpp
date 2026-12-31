// 0x04e3fe0 _ZNSt3__110shared_ptrI12Type_1cafe50ED2Ev
// 0x04fa340 _ZNK12Type_1cafe506isTypeEPK8TypeInfo
// 0x04fa390 _ZNK12Type_1cafe508typeInfoEv
// 0x04fa3b0 _ZN12Type_1cafe5012registerSelfEv
// 0x04fa8f0 _Z6lockAsI12Type_1cafe5011SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x04faa20 _ZN12Type_1cafe5014staticTypeInfoEv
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

struct Type_1cab4a0 : Type_1cab3b8 {
    Type_1cab4a0();
    TYPE_INFO(Type_1cab4a0, Type_1cab3b8);
};

struct Type_1caccd8 : Type_1cab4a0 {
    Type_1caccd8();
    TYPE_INFO(Type_1caccd8, Type_1cab4a0);
};

struct Type_1cae060 : Type_1caccd8 {
    Type_1cae060();
    TYPE_INFO(Type_1cae060, Type_1caccd8);
};

struct Type_1cafe50 : Type_1cae060 {
    Type_1cafe50();
    TYPE_INFO(Type_1cafe50, Type_1cae060);
    REGISTER_SELF(Type_1cafe50, NoList)
};

Type_1cafe50::Type_1cafe50() {}
