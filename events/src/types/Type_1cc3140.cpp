// 0x0ecd6f0 _ZN12Type_1cc314014staticTypeInfoEv
// 0x10d8850 _ZNK12Type_1cc31406isTypeEPK8TypeInfo
// 0x10d88a0 _ZNK12Type_1cc31408typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1cc3140 : Type_1cc3150 {
    Type_1cc3140();
    TYPE_INFO(Type_1cc3140, Type_1cc3150);
};

Type_1cc3140::Type_1cc3140() {}
