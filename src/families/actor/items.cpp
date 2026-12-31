// Creates one kind of item and adds it to a world: factory.cpp with three more arguments.
// build: lto
#include "actor/ItemKind.h"
#include "actor/World.h"

namespace per {
enum class ItemUse { a, b };
struct View { const char* mData; size_t mLength; View(const char* s) : mData(s), mLength(__builtin_strlen(s)) {} };
struct PlacedArg {                              // what World.h calls CreateArg
    NodeArg<World> mNode;                       // 0x000
    alignas(16) Settings mSettings;             // 0x030
    ~PlacedArg();                               // 0x00319f0
};
bool isKnown(const char* part);                 // 0x08b6710, asks something about the settings from 0x180 on
struct ItemState;
ItemState* findState(ItemKind kind, bool known);                                                               // 0x08d2b80
struct alignas(16) Item : Object {
    // 0x08b6880. The game's compiler saw that it does not keep the address of the name; noescape says so.
    Item(const PlacedArg& arg, __attribute__((noescape)) const View& name, ItemKind kind, ItemUse use, ItemState* state);
    Item(const PlacedArg& arg, const View& name, ItemKind kind, ItemUse use)
        : Item(arg, name, kind, use, findState(kind, isKnown(arg.mSettings._0 + 0x180))) {}
    virtual ~Item();
    char _48[0x320 - 0x50];
};
template <class T, class... A> std::shared_ptr<T> makeWith(const Param* param, const NodeArg<World>& node, A&&... more) {
    PlacedArg arg{node, Settings(param)};
    return std::make_shared<T>(arg, more...);
}
}

// family 0x08bb530 _ZN3per8makeWithINS_4ItemEJRA11_KcR8ItemKindRNS_7ItemUseEEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpOT0_
// family 0x08bb5f0 _ZNSt3__110shared_ptrIN3per4ItemEE11make_sharedIJRNS1_9PlacedArgERA11_KcR8ItemKindRNS1_7ItemUseEEEES3_DpOT_
// One version for each length of the name.
// family 0x08c0a40 _ZN7FactoryIN3per4ItemEE10createWithIJRA10_Kc8ItemKindNS0_7ItemUseEEEENSt3__110shared_ptrIS1_EERKPKNS0_5ParamERKNSA_I5WorldEERK4NameDpOT_
// family 0x08bb060 _ZN7FactoryIN3per4ItemEE10createWithIJRA11_Kc8ItemKindNS0_7ItemUseEEEENSt3__110shared_ptrIS1_EERKPKNS0_5ParamERKNSA_I5WorldEERK4NameDpOT_
// family 0x08be970 _ZN7FactoryIN3per4ItemEE10createWithIJRA12_Kc8ItemKindNS0_7ItemUseEEEENSt3__110shared_ptrIS1_EERKPKNS0_5ParamERKNSA_I5WorldEERK4NameDpOT_
// family 0x08b5ff0 _ZN7FactoryIN3per4ItemEE10createWithIJRA13_Kc8ItemKindNS0_7ItemUseEEEENSt3__110shared_ptrIS1_EERKPKNS0_5ParamERKNSA_I5WorldEERK4NameDpOT_
// family 0x08bcae0 _ZN7FactoryIN3per4ItemEE10createWithIJRA14_Kc8ItemKindNS0_7ItemUseEEEENSt3__110shared_ptrIS1_EERKPKNS0_5ParamERKNSA_I5WorldEERK4NameDpOT_
// family 0x08bf330 _ZN7FactoryIN3per4ItemEE10createWithIJRA15_Kc8ItemKindNS0_7ItemUseEEEENSt3__110shared_ptrIS1_EERKPKNS0_5ParamERKNSA_I5WorldEERK4NameDpOT_
// family 0x08bd5f0 _ZN7FactoryIN3per4ItemEE10createWithIJRA16_Kc8ItemKindNS0_7ItemUseEEEENSt3__110shared_ptrIS1_EERKPKNS0_5ParamERKNSA_I5WorldEERK4NameDpOT_
// family 0x08bb8d0 _ZN7FactoryIN3per4ItemEE10createWithIJRA17_Kc8ItemKindNS0_7ItemUseEEEENSt3__110shared_ptrIS1_EERKPKNS0_5ParamERKNSA_I5WorldEERK4NameDpOT_
// family 0x08bfc90 _ZN7FactoryIN3per4ItemEE10createWithIJRA19_Kc8ItemKindNS0_7ItemUseEEEENSt3__110shared_ptrIS1_EERKPKNS0_5ParamERKNSA_I5WorldEERK4NameDpOT_
// family 0x08bde60 _ZN7FactoryIN3per4ItemEE10createWithIJRA21_Kc8ItemKindNS0_7ItemUseEEEENSt3__110shared_ptrIS1_EERKPKNS0_5ParamERKNSA_I5WorldEERK4NameDpOT_
// family 0x08c3400 _ZN7FactoryIN3per4ItemEE10createWithIJRA25_Kc8ItemKindNS0_7ItemUseEEEENSt3__110shared_ptrIS1_EERKPKNS0_5ParamERKNSA_I5WorldEERK4NameDpOT_
#define ITEM(Name_) \
    __attribute__((used)) std::shared_ptr<Object> create##Name_(const std::shared_ptr<World>& world, const per::Param* param) { \
        auto& factory = Factory<per::Item>::instance(); \
        return factory.createWith(param, world, Name(per::nameOf(param).name), "Item" #Name_, ItemKind::Name_, per::ItemUse::b); \
    }

// family 0x8baf10 _Z12createShieldRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(Shield)
// family 0x8bb780 _Z18createMirrorShieldRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(MirrorShield)
// family 0x8bc840 _Z14createHookShotRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(HookShot)
// family 0x8bc990 _Z15createBoomerangRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(Boomerang)
// family 0x8bd200 _Z14createMagicRodRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(MagicRod)
// family 0x8bd350 _Z12createShovelRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(Shovel)
// family 0x8bd4a0 _Z17createRocsFeatherRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(RocsFeather)
// family 0x8bdd10 _Z22createPowerBraceletLv1RKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(PowerBraceletLv1)
// family 0x8be580 _Z22createPowerBraceletLv2RKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(PowerBraceletLv2)
// family 0x8be6d0 _Z18createPegasusBootsRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(PegasusBoots)
// family 0x8be820 _Z13createOcarinaRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(Ocarina)
// family 0x8bf090 _Z18createClothesGreenRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(ClothesGreen)
// family 0x8bf1e0 _Z16createClothesRedRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(ClothesRed)
// family 0x8bf8a0 _Z17createClothesBlueRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(ClothesBlue)
// family 0x8bf9f0 _Z14createFlippersRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(Flippers)
// family 0x8bfb40 _Z20createSecretMedicineRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(SecretMedicine)
// family 0x8c03b0 _Z15createYoshiDollRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(YoshiDoll)
// family 0x8c0500 _Z12createRibbonRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(Ribbon)
// family 0x8c0650 _Z13createDogFoodRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(DogFood)
// family 0x8c07a0 _Z13createBananasRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(Bananas)
// family 0x8c08f0 _Z11createStickRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(Stick)
// family 0x8c0fb0 _Z15createPineappleRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(Pineapple)
// family 0x8c1100 _Z14createHibiscusRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(Hibiscus)
// family 0x8c1250 _Z12createLetterRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(Letter)
// family 0x8c13a0 _Z11createBroomRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(Broom)
// family 0x8c14f0 _Z17createFishingHookRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(FishingHook)
// family 0x8c1640 _Z13createPinkBraRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(PinkBra)
// family 0x8c1fe0 _Z20createMagnifyingLensRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(MagnifyingLens)
// family 0x8c2130 _Z13createCompassRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(Compass)
// family 0x8c2280 _Z16createDungeonMapRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(DungeonMap)
// family 0x8c23d0 _Z15createStoneBeakRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(StoneBeak)
// family 0x8c2520 _Z18createNightmareKeyRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(NightmareKey)
// family 0x8c2670 _Z16createHeartPieceRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(HeartPiece)
// family 0x8c27c0 _Z20createHeartContainerRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(HeartContainer)
// family 0x8c2910 _Z12createBottleRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(Bottle)
// family 0x8c32b0 _Z26createPanelDungeonPieceSetRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(PanelDungeonPieceSet)
// family 0x8c3c70 _Z16createShellRaderRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(ShellRader)
// family 0x8c3b20 _Z26createPanelDungeonPlusChipRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(PanelDungeonPlusChip)
// family 0x8c3dc0 _Z17createBottleFairyRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(BottleFairy)
