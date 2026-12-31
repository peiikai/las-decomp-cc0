// 0x00f0920 _ZNSt3__110shared_ptrI16TagShadowManagerED2Ev
// 0x0e2f770 _Z11createActorIL9ActorKind595E16TagShadowManagerENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0e2f8b0 _ZN12ActorFactory6createI16TagShadowManagerEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0e2fce0 _Z9makeActorI16TagShadowManagerENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0e30910 _ZNK16TagShadowManager6isTypeEPK8TypeInfo
// 0x0e30a40 _ZNK16TagShadowManager8typeInfoEv
// 0x0e30a60 _ZN16TagShadowManager12registerSelfEv
// 0x0e30ca0 _Z6lockAsI16TagShadowManager11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0e30dd0 _ZN16TagShadowManager14staticTypeInfoEv
// 0x0e31580 _ZNSt3__120__shared_ptr_emplaceI16TagShadowManagerNS_9allocatorIS1_EEED2Ev
// 0x0e315b0 _ZNSt3__120__shared_ptr_emplaceI16TagShadowManagerNS_9allocatorIS1_EEED0Ev
// 0x0e315f0 _ZNSt3__120__shared_ptr_emplaceI16TagShadowManagerNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0e31600 _ZNSt3__120__shared_ptr_emplaceI16TagShadowManagerNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct TagShadowManager final : Type_1cab3e8 {
    TagShadowManager();
    explicit TagShadowManager(const ActorInit& init);
    TYPE_INFO(TagShadowManager, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~TagShadowManager() override;
    char _b0[0x270];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::TagShadowManager, TagShadowManager>(const std::shared_ptr<Scene>&, const ActorParam*);

TagShadowManager::TagShadowManager() {}
DEFINE_REGISTER_SELF(TagShadowManager)
