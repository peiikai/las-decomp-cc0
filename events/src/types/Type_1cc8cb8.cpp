// 0x1051e90 _ZNK12Type_1cc8ed06isTypeEPK8TypeInfo
// 0x1051ea0 _ZNK12Type_1cc8ed08typeInfoEv
// 0x1052a50 _ZN12Type_1cc8ed014staticTypeInfoEv
// 0x1052aa0 _ZNK15DerivedTypeInfoI12Type_1cc8cb8E9isDerivedEPK8TypeInfo
// 0x1052b30 _ZN12Type_1cc8ed09checkTypeEPK8TypeInfo
#include "util/TypeInfo.h"

struct Type_1cab218 {
    Type_1cab218();
    TYPE_INFO_ROOT(Type_1cab218);
};

struct Type_1cc8cb8 : Type_1cab218 {
    Type_1cc8cb8() {}
    TYPE_INFO(Type_1cc8cb8, Type_1cab218);
};

struct Type_1cc8ed0 : Type_1cc8cb8 {
    Type_1cc8ed0();
    TYPE_INFO(Type_1cc8ed0, Type_1cc8cb8);
};

Type_1cc8ed0::Type_1cc8ed0() {}
