// 0x10063e0 _ZNK12Type_1cc8c886isTypeEPK8TypeInfo
// 0x1006480 _ZNK12Type_1cc8c888typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1cc8c88 : Type_1cc3150 {
    Type_1cc8c88();
    TYPE_INFO(Type_1cc8c88, Type_1cc3150);
};

Type_1cc8c88::Type_1cc8c88() {}
