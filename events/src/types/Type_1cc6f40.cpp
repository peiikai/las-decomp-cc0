// 0x0fdb7f0 _ZN12Type_1cc6f4014staticTypeInfoEv
// 0x1009da0 _ZNK12Type_1cc6f406isTypeEPK8TypeInfo
// 0x1009df0 _ZNK12Type_1cc6f408typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1cc6f40 : Type_1cc3150 {
    Type_1cc6f40();
    TYPE_INFO(Type_1cc6f40, Type_1cc3150);
};

Type_1cc6f40::Type_1cc6f40() {}
