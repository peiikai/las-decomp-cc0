// 0x10851c0 _ZNK12Type_1ccefa06isTypeEPK8TypeInfo
// 0x1085210 _ZNK12Type_1ccefa08typeInfoEv
// 0x10856a0 _ZN12Type_1ccefa014staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1ccefa0 : Type_1cc3150 {
    Type_1ccefa0();
    TYPE_INFO(Type_1ccefa0, Type_1cc3150);
};

Type_1ccefa0::Type_1ccefa0() {}
