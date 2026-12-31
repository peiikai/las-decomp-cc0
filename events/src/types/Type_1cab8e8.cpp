// 0x0095f90 _ZNK12Type_1cab8e86isTypeEPK8TypeInfo
// 0x0096020 _ZNK12Type_1cab8e88typeInfoEv
// 0x0096120 _ZN12Type_1cab8e814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab4d0 {
    Type_1cab4d0();
    TYPE_INFO_ROOT(Type_1cab4d0);
};

struct Type_1cab8e8 : Type_1cab4d0 {
    Type_1cab8e8();
    TYPE_INFO(Type_1cab8e8, Type_1cab4d0);
};

Type_1cab8e8::Type_1cab8e8() {}
