// 0x011c540 _ZNK12Type_1cacd286isTypeEPK8TypeInfo
// 0x011c680 _ZNK12Type_1cacd288typeInfoEv
// 0x011c6e0 _ZN12Type_1cacd2812registerSelfEv
#include "game/SceneObject.h"

struct Type_1cab328 : SceneObject {
    Type_1cab328();
    TYPE_INFO(Type_1cab328, SceneObject);
};

struct Type_1cacd28 : Type_1cab328 {
    Type_1cacd28();
    TYPE_INFO(Type_1cacd28, Type_1cab328);
    REGISTER_SELF(Type_1cacd28, NoList)
};

Type_1cacd28::Type_1cacd28() {}
