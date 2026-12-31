// 0x10846c0 _ZNK12Type_1ccef706isTypeEPK8TypeInfo
// 0x1084710 _ZNK12Type_1ccef708typeInfoEv
// 0x1084940 _ZN12Type_1ccef7014staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1ccef70 : Type_1cc3150 {
    Type_1ccef70();
    TYPE_INFO(Type_1ccef70, Type_1cc3150);
};

Type_1ccef70::Type_1ccef70() {}
