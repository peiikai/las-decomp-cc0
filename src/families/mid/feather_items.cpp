// Items on feathers: the kind decides nothing about the class, all five are made by the same template.
// The names of the items are the game's own; class and field names are guesses.
// build: lto
#include "actor/ItemKind.h"
#include "actor/World.h"

namespace per {
struct View { const char* mData; size_t mLength; View(const char* s) : mData(s), mLength(__builtin_strlen(s)) {} };
struct PlacedArg {                              // what World.h calls CreateArg
    NodeArg<World> mNode;                       // 0x000
    alignas(16) Settings mSettings;             // 0x030
    ~PlacedArg();                               // 0x00319f0
};
struct ItemState { char _0[0x48]; };
struct alignas(16) BaseItem : Middle {
    // 0x08b6880. The game's compiler saw that it does not keep the address of the name; noescape says so.
    BaseItem(const PlacedArg& arg, __attribute__((noescape)) const View& name, ItemKind kind, int count, const ItemState* state);
    virtual ~BaseItem();
    char _44[0xa4 - 0x44];
    unsigned short mVisible : 1, : 15;          // 0x0a4, name unknown
    char _a6[0x311 - 0xa6];
    bool _311;                                  // 0x311
};
struct FieldItem : BaseItem {                   // items that lie in the field, see items_hot.cpp
    FieldItem(const PlacedArg& arg, const View& name, ItemKind kind, int count, const ItemState* state) : BaseItem(arg, name, kind, count, state) { _311 = false; mVisible = 0; }
    ~FieldItem() override;
};
struct Flight;                                  // numbers for the way the feather flies
struct FeatherItem : FieldItem {                // vtable 0x1bcb758
    void* _318 = nullptr;                       // 0x318
    void* _320 = nullptr;                       // 0x320
    const Flight* mFlight;                      // 0x328
    FeatherItem(const PlacedArg& arg, const View& name, ItemKind kind, int count, const Flight* flight, const ItemState& state)
        : FieldItem(arg, name, kind, count, &state), mFlight(flight) {}
    ~FeatherItem() override;
};
static_assert(sizeof(FeatherItem) == 0x330, "");
template <class T, class... A> std::shared_ptr<T> makeWith(const Param* param, const NodeArg<World>& node, A&&... more) {
    PlacedArg arg{node, Settings(param)};
    return std::make_shared<T>(arg, more...);
}
struct Flight { int _0; };
struct FeatherParam { Flight mFlight; ItemState mStates[2]; };
struct CountedFeatherParam { int mCount; Flight mFlight; ItemState mStates[2]; };
extern const FeatherParam sMagicPowder, sRecoveryHeart, sBomb;                                                  // 0x16fa368
extern const CountedFeatherParam sRupee, sArrow;                                                                // 0x16fa4e4, 0x16fa1e4
static const int cMagicPowderCount = 10, cRecoveryHeartCount = 3, cBombCount = 10;
}
bool isSecondQuest();                           // 0x002b3c0, name unknown

#define FEATHER(Name_, Kind_, Count_) \
    __attribute__((used)) std::shared_ptr<Object> createFeather##Name_(const std::shared_ptr<World>& world, const per::Param* param) { \
        if (!isSecondQuest()) \
            return Factory<per::FeatherItem>::instance().createWith(param, world, Name(per::nameOf(param).name), "ItemFeather" #Name_, Kind_, Count_, &per::s##Name_.mFlight, per::s##Name_.mStates[0]); \
        return Factory<per::FeatherItem>::instance().createWith(param, world, Name(per::nameOf(param).name), "ItemFeather" #Name_, Kind_, Count_, &per::s##Name_.mFlight, per::s##Name_.mStates[1]); \
    }

// family 0x08d5c50 _Z24createFeatherMagicPowderRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x08d5e70 _ZN7FactoryIN3per11FeatherItemEE10createWithIJRA23_Kc8ItemKindRKiPKNS0_6FlightERKNS0_9ItemStateEEEENSt3__110shared_ptrIS1_EERKPKNS0_5ParamERKNSH_I5WorldEERK4NameDpOT_
FEATHER(MagicPowder, ItemKind::MagicPowder, per::cMagicPowderCount)
// family 0x08db230 _Z26createFeatherRecoveryHeartRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x08db450 _ZN7FactoryIN3per11FeatherItemEE10createWithIJRA25_Kc8ItemKindRKiPKNS0_6FlightERKNS0_9ItemStateEEEENSt3__110shared_ptrIS1_EERKPKNS0_5ParamERKNSH_I5WorldEERK4NameDpOT_
FEATHER(RecoveryHeart, ItemKind::RecoveryHeart, per::cRecoveryHeartCount)
// family 0x08db9d0 _Z18createFeatherRupeeRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x08dbc20 _ZN7FactoryIN3per11FeatherItemEE10createWithIJRA17_Kc8ItemKindRKiPKNS0_6FlightERKNS0_9ItemStateEEEENSt3__110shared_ptrIS1_EERKPKNS0_5ParamERKNSH_I5WorldEERK4NameDpOT_
FEATHER(Rupee, ItemKind::RupeeRed, per::sRupee.mCount)
// family 0x08dc1d0 _Z18createFeatherArrowRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
FEATHER(Arrow, ItemKind::Arrow, per::sArrow.mCount)
// family 0x08dc420 _Z17createFeatherBombRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x08dc640 _ZN7FactoryIN3per11FeatherItemEE10createWithIJRA16_Kc8ItemKindRKiPKNS0_6FlightERKNS0_9ItemStateEEEENSt3__110shared_ptrIS1_EERKPKNS0_5ParamERKNSH_I5WorldEERK4NameDpOT_
FEATHER(Bomb, ItemKind::Bomb, per::cBombCount)
