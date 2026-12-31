// 0x10004e0 _ZNK12Type_1cc6ea06isTypeEPK8TypeInfo
// 0x1000570 _ZNK12Type_1cc6ea08typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1cc6ea0 : Type_1cc3150 {
    Type_1cc6ea0();
    TYPE_INFO(Type_1cc6ea0, Type_1cc3150);
};

Type_1cc6ea0::Type_1cc6ea0() {}
