// 0x0b70cd0 _Z11createActorIL9ActorKind425E14ObjFishingLineENSt3__110shared_ptrI11SceneObjectEERKNS3_I5SceneEEPK10ActorParam
// 0x0b70e10 _ZN12ActorFactory6createI14ObjFishingLineEENSt3__110shared_ptrIT_EERKPK10ActorParamRKNS3_I5SceneEERKN3ore10StringViewE
// 0x0b71240 _ZNSt3__110shared_ptrI14ObjFishingLineED2Ev
// 0x0b712a0 _Z9makeActorI14ObjFishingLineENSt3__110shared_ptrIT_EERKPK10ActorParamRKN9ActorInit5PlaceE
// 0x0b71720 _ZNK14ObjFishingLine6isTypeEPK8TypeInfo
// 0x0b71850 _ZNK14ObjFishingLine8typeInfoEv
// 0x0b71870 _ZN14ObjFishingLine12registerSelfEv
// 0x0b71940 _Z6lockAsI14ObjFishingLine11SceneObjectENSt3__110shared_ptrIT_EERT0_
// 0x0b71a70 _ZN14ObjFishingLine14staticTypeInfoEv
// 0x0b724a0 _ZNSt3__120__shared_ptr_emplaceI14ObjFishingLineNS_9allocatorIS1_EEE16__on_zero_sharedEv
// 0x0b724b0 _ZNSt3__120__shared_ptr_emplaceI14ObjFishingLineNS_9allocatorIS1_EEE21__on_zero_shared_weakEv
#include "game/ActorFactory.h"

struct Type_1cab3c8 : SceneObject {
    Type_1cab3c8();
    TYPE_INFO(Type_1cab3c8, SceneObject);
};

struct Type_1cab3e8 : Type_1cab3c8 {
    Type_1cab3e8();
    TYPE_INFO(Type_1cab3e8, Type_1cab3c8);
};

struct ObjFishingLine : Type_1cab3e8 {
    ObjFishingLine();
    explicit ObjFishingLine(const ActorInit& init);
    TYPE_INFO(ObjFishingLine, Type_1cab3e8);
    using Lists = NoList;
    void registerSelf() override;
    void finish() override;
    ~ObjFishingLine() override;
    char _b0[0x210];
};

template std::shared_ptr<SceneObject> createActor<ActorKind::ObjFishingLine, ObjFishingLine>(const std::shared_ptr<Scene>&, const ActorParam*);

ObjFishingLine::ObjFishingLine() {}
DEFINE_REGISTER_SELF(ObjFishingLine)
