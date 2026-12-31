// 0x0c33180 _Z11createActorIL9ActorKind429E15ObjPurpleQuartzENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0c332c0 _ZN12ActorFactory6createI15ObjPurpleQuartzEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0c336f0 _ZNSt3__110shared_ptrI15ObjPurpleQuartzED2Ev
// 0x0c33750 _Z9makeActorI15ObjPurpleQuartzENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0c33f00 _ZNK15ObjPurpleQuartz6isTypeEPK8TypeInfo
// 0x0c34030 _ZNK15ObjPurpleQuartz8typeInfoEv
// 0x0c34050 _ZN15ObjPurpleQuartz12registerSelfEv
// 0x0c34470 _Z6lockAsI15ObjPurpleQuartz11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0c345a0 _ZN15ObjPurpleQuartz14staticTypeInfoEv
// 0x0c36c60 _ZNSt3__120__shared_ptr_emplaceI15ObjPurpleQuartzNS_9allocatorIS1_EEED2Ev
// 0x0c36c90 _ZNSt3__120__shared_ptr_emplaceI15ObjPurpleQuartzNS_9allocatorIS1_EEED0Ev
// 0x0c36cd0 _ZNSt3__120__shared_ptr_emplaceI15ObjPurpleQuartzNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0c36ce0 _ZNSt3__120__shared_ptr_emplaceI15ObjPurpleQuartzNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjPurpleQuartz : Type_1cab3e8 {
    ObjPurpleQuartz();
    explicit ObjPurpleQuartz(const ActorInit& init);
    TYPE_INFO(ObjPurpleQuartz, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjPurpleQuartz() override;
    char _b0[0x230];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjPurpleQuartz, ObjPurpleQuartz>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjPurpleQuartz::ObjPurpleQuartz() {}
DEFINE_REGISTER_SELF(ObjPurpleQuartz)
