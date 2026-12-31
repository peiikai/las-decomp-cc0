// 0x10413b0 _ZNK12Type_1cc8e806isTypeEPK8TypeInfo
// 0x1041490 _ZNK12Type_1cc8e808typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cc6ec0 {
    Type_1cc6ec0();
    TYPE_INFO_ROOT(Type_1cc6ec0);
};

struct Type_1cc8e80 : Type_1cc6ec0 {
    Type_1cc8e80();
    TYPE_INFO(Type_1cc8e80, Type_1cc6ec0);
};

Type_1cc8e80::Type_1cc8e80() {}
