// 0x0455db0 _ZNSt3__110shared_ptrI12Type_1cafb28ED2Ev
// 0x0461720 _ZNK12Type_1cafb286isTypeEPK8TypeInfo
// 0x0461730 _ZNK12Type_1cafb288typeInfoEv
// 0x0461750 _ZN12Type_1cafb2812registerSelfEv
// 0x0461d80 _Z6lockAsI12Type_1cafb2811SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0461eb0 _ZN12Type_1cafb2814staticTypeInfoEv
// 0x0461f00 _ZN12Type_1cafb289checkTypeEPK8TypeInfo
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cab348 : Type_1cab328 {
    Type_1cab348();
    TYPE_INFO(Type_1cab348, Type_1cab328);
};

struct Type_1cab3b8 : Type_1cab348 {
    Type_1cab3b8() {}
    TYPE_INFO(Type_1cab3b8, Type_1cab348);
};

struct Type_1cab4a0 : Type_1cab3b8 {
    Type_1cab4a0();
    TYPE_INFO(Type_1cab4a0, Type_1cab3b8);
};

struct Type_1cae780 : Type_1cab4a0 {
    Type_1cae780();
    TYPE_INFO(Type_1cae780, Type_1cab4a0);
};

struct Type_1cafb28 : Type_1cae780 {
    Type_1cafb28();
    TYPE_INFO(Type_1cafb28, Type_1cae780);
    REGISTER_SELF(Type_1cafb28, NoList)
};

Type_1cafb28::Type_1cafb28() {}
