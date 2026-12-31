// 0x1086fd0 _ZNK12Type_1ccefd06isTypeEPK8TypeInfo
// 0x1087020 _ZNK12Type_1ccefd08typeInfoEv
// 0x1087140 _ZN12Type_1ccefd014staticTypeInfoEv
// 0x10873d0 _ZNK12Type_1ccefe06isTypeEPK8TypeInfo
// 0x10873e0 _ZNK12Type_1ccefe08typeInfoEv
// 0x10874e0 _ZN12Type_1ccefe014staticTypeInfoEv
// 0x1087530 _ZNK15DerivedTypeInfoI12Type_1ccefd0E9isDerivedEPK8TypeInfo
// 0x1087580 _ZN12Type_1ccefe09checkTypeEPK8TypeInfo
// 0x10876a0 _ZNK12Type_1cceff06isTypeEPK8TypeInfo
// 0x10876b0 _ZNK12Type_1cceff08typeInfoEv
// 0x10877b0 _ZN12Type_1cceff014staticTypeInfoEv
// 0x1087800 _ZN12Type_1cceff09checkTypeEPK8TypeInfo
#include "util/TypeInfo.h"

struct Type_1cc3150 {
    Type_1cc3150();
    TYPE_INFO_ROOT(Type_1cc3150);
};

struct Type_1ccefd0 : Type_1cc3150 {
    Type_1ccefd0();
    TYPE_INFO(Type_1ccefd0, Type_1cc3150);
};

struct Type_1ccefe0 : Type_1ccefd0 {
    Type_1ccefe0();
    TYPE_INFO(Type_1ccefe0, Type_1ccefd0);
};

struct Type_1cceff0 : Type_1ccefd0 {
    Type_1cceff0();
    TYPE_INFO(Type_1cceff0, Type_1ccefd0);
};

Type_1ccefd0::Type_1ccefd0() {}
Type_1ccefe0::Type_1ccefe0() {}
Type_1cceff0::Type_1cceff0() {}
