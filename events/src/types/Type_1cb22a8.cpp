// 0x08008b0 _ZN12Type_1cb22a814staticTypeInfoEv
// 0x08f0850 _ZNK12Type_1cb22a86isTypeEPK8TypeInfo
// 0x08f08a0 _ZNK12Type_1cb22a88typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cb22b8 {
    Type_1cb22b8();
    TYPE_INFO_ROOT(Type_1cb22b8);
};

struct Type_1cb22a8 : Type_1cb22b8 {
    Type_1cb22a8();
    TYPE_INFO(Type_1cb22a8, Type_1cb22b8);
};

Type_1cb22a8::Type_1cb22a8() {}
