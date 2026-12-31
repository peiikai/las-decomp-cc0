// 0x00422c0 _Z11createActorIL9ActorKind301E21AreaBasementSpikeTileENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0042400 _ZN12ActorFactory6createI21AreaBasementSpikeTileEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0042830 _ZNSt3__110shared_ptrI21AreaBasementSpikeTileED2Ev
// 0x0042890 _Z9makeActorI21AreaBasementSpikeTileENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0042ea0 _ZNK21AreaBasementSpikeTile6isTypeEPK8TypeInfo
// 0x0042fd0 _ZNK21AreaBasementSpikeTile8typeInfoEv
// 0x0042ff0 _ZN21AreaBasementSpikeTile12registerSelfEv
// 0x00430a0 _Z6lockAsI21AreaBasementSpikeTile11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x00431d0 _ZN21AreaBasementSpikeTile14staticTypeInfoEv
// 0x00439d0 _ZNSt3__120__shared_ptr_emplaceI21AreaBasementSpikeTileNS_9allocatorIS1_EEED2Ev
// 0x0043a00 _ZNSt3__120__shared_ptr_emplaceI21AreaBasementSpikeTileNS_9allocatorIS1_EEED0Ev
// 0x0043a40 _ZNSt3__120__shared_ptr_emplaceI21AreaBasementSpikeTileNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0043a50 _ZNSt3__120__shared_ptr_emplaceI21AreaBasementSpikeTileNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct AreaBasementSpikeTile : Type_1cab3e8 {
    AreaBasementSpikeTile();
    explicit AreaBasementSpikeTile(const ActorInit& init);
    TYPE_INFO(AreaBasementSpikeTile, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~AreaBasementSpikeTile() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::AreaBasementSpikeTile, AreaBasementSpikeTile>(const std::shared_ptr<Scene>&, const ActorParam*);

AreaBasementSpikeTile::AreaBasementSpikeTile() {}
DEFINE_REGISTER_SELF(AreaBasementSpikeTile)
