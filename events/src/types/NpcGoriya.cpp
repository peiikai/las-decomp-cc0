// 0x09c3070 _Z11createActorIL9ActorKind384E9NpcGoriyaENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x09c31b0 _ZN12ActorFactory6createI9NpcGoriyaEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x09c35e0 _ZNSt3__110shared_ptrI9NpcGoriyaED2Ev
// 0x09c3640 _Z9makeActorI9NpcGoriyaENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x09c3d40 _ZNK9NpcGoriya6isTypeEPK8TypeInfo
// 0x09c3e70 _ZNK9NpcGoriya8typeInfoEv
// 0x09c3e90 _ZN9NpcGoriya12registerSelfEv
// 0x09c3f60 _Z6lockAsI9NpcGoriya11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x09c4090 _ZN9NpcGoriya14staticTypeInfoEv
// 0x09c6200 _ZNSt3__120__shared_ptr_emplaceI9NpcGoriyaNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x09c6210 _ZNSt3__120__shared_ptr_emplaceI9NpcGoriyaNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct NpcGoriya : Type_1cab3e8 {
    NpcGoriya();
    explicit NpcGoriya(const ActorInit& init);
    TYPE_INFO(NpcGoriya, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~NpcGoriya() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::NpcGoriya, NpcGoriya>(const std::shared_ptr<Scene>&, const ActorParam*);

NpcGoriya::NpcGoriya() {}
DEFINE_REGISTER_SELF(NpcGoriya)
