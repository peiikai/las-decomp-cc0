// 0x0d07260 _ZNK12Type_1cbae386isTypeEPK8TypeInfo
// 0x0d072b0 _ZNK12Type_1cbae388typeInfoEv
// 0x0d07470 _ZN12Type_1cbae3814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cb22b8 {
    Type_1cb22b8();
    TYPE_INFO_ROOT(Type_1cb22b8);
};

struct Type_1cbae38 : Type_1cb22b8 {
    Type_1cbae38();
    TYPE_INFO(Type_1cbae38, Type_1cb22b8);
};

Type_1cbae38::Type_1cbae38() {}
