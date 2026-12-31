// 0x00951e0 _ZNK12Type_1cab8d86isTypeEPK8TypeInfo
// 0x0095270 _ZNK12Type_1cab8d88typeInfoEv
// 0x00953c0 _ZN12Type_1cab8d814staticTypeInfoEv
#include "util/TypeInfo.h"

struct Type_1cab4d0 {
    Type_1cab4d0();
    TYPE_INFO_ROOT(Type_1cab4d0);
};

struct Type_1cab8d8 : Type_1cab4d0 {
    Type_1cab8d8();
    TYPE_INFO(Type_1cab8d8, Type_1cab4d0);
};

Type_1cab8d8::Type_1cab8d8() {}
