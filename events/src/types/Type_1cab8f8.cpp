// 0x00968d0 _ZNK12Type_1cab8f86isTypeEPK8TypeInfo
// 0x00969b0 _ZNK12Type_1cab8f88typeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab4d0 {
    Type_1cab4d0();
    TYPE_INFO_ROOT(Type_1cab4d0);
};

struct Type_1cab8f8 : Type_1cab4d0 {
    Type_1cab8f8();
    TYPE_INFO(Type_1cab8f8, Type_1cab4d0);
};

Type_1cab8f8::Type_1cab8f8() {}
