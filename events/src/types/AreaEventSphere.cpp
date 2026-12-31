// 0x006add0 _Z11createActorIL9ActorKind402E15AreaEventSphereENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x006af10 _ZN12ActorFactory6createI15AreaEventSphereEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x006b340 _ZNSt3__110shared_ptrI15AreaEventSphereED2Ev
// 0x006b3a0 _Z9makeActorI15AreaEventSphereENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x006bad0 _ZNK15AreaEventSphere6isTypeEPK8TypeInfo
// 0x006bc50 _ZNK15AreaEventSphere8typeInfoEv
// 0x006bc70 _ZN15AreaEventSphere12registerSelfEv
// 0x006bd40 _Z6lockAsI15AreaEventSphere11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x006c150 _ZN15AreaEventSphere14staticTypeInfoEv
// 0x006cce0 _ZNSt3__120__shared_ptr_emplaceI15AreaEventSphereNS_9allocatorIS1_EEED2Ev
// 0x006cd10 _ZNSt3__120__shared_ptr_emplaceI15AreaEventSphereNS_9allocatorIS1_EEED0Ev
// 0x006cd50 _ZNSt3__120__shared_ptr_emplaceI15AreaEventSphereNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x006cd60 _ZNSt3__120__shared_ptr_emplaceI15AreaEventSphereNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct Type_1cab640 : Type_1cab3e8 {
    Type_1cab640();
    TYPE_INFO(Type_1cab640, Type_1cab3e8);
};

struct AreaEventSphere : Type_1cab640 {
    AreaEventSphere();
    explicit AreaEventSphere(const ActorInit& init);
    TYPE_INFO(AreaEventSphere, Type_1cab640);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~AreaEventSphere() override;
    char _b0[0x2c0];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::AreaEventSphere, AreaEventSphere>(const std::shared_ptr<Scene>&, const ActorParam*);

AreaEventSphere::AreaEventSphere() {}
DEFINE_REGISTER_SELF(AreaEventSphere)
