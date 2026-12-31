// 0x0fdb890 _ZN12Type_1cc6f2014staticTypeInfoEv
// 0x100d710 _ZNK12Type_1cc6f206isTypeEPK8TypeInfo
// 0x100d760 _ZNK12Type_1cc6f208typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1cc6f20 : Type_1cc3150 {
    Type_1cc6f20();
    TYPE_INFO(Type_1cc6f20, Type_1cc3150);
};

Type_1cc6f20::Type_1cc6f20() {}
