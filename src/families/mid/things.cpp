// Creates one kind of item or character and adds it to a world: like items.cpp and factory.cpp of the actor families, for the other classes.
// The names of items and characters are the game's own; class names are guesses.
// build: lto
#include "actor/ItemKind.h"
#include "actor/Thing.h"

namespace per {
bool isKnown(const char* part);                 // 0x08b6710, asks something about the settings from 0x180 on
struct ItemState;
ItemState* findState(ItemKind kind, bool known);                                                               // 0x08d2b80
struct alignas(16) Item : Object {
    Item(const PlacedArg& arg, const View& name, ItemKind kind, int count, ItemState* state);            // 0x08b6880
    Item(const PlacedArg& arg, const char* name, ItemKind kind, int count = 1)
        : Item(arg, View(name), kind, count, findState(kind, isKnown(arg.mSettings._0 + 0x180))) {}
    virtual ~Item();
    char _44[0xa4 - 0x44];
    unsigned short mVisible : 1, : 15;          // 0x0a4, name unknown
    char _a6[0x311 - 0xa6];
    bool _311;                                  // 0x311
    char _312[0x320 - 0x312];
};
struct Pickup : Item {                          // vtable 0x1bc5f50
    Pickup(const PlacedArg& arg, const char* name, ItemKind kind, int count = 1) : Item(arg, name, kind, count) { _311 = false; mVisible = 0; }
    virtual ~Pickup();
};
struct PowerUp : Pickup {                       // vtable 0x1bc5848
    PowerUp(const PlacedArg& arg, const char* name, ItemKind kind) : Pickup(arg, name, kind) {}
    virtual ~PowerUp();
};
struct Key : Item {                             // vtable 0x1bc69f8
    Key(const PlacedArg& arg, const char* name, ItemKind kind) : Item(arg, name, kind) {}
    virtual ~Key();
};
struct Instrument : Item {                      // vtable 0x1bc8648
    Instrument(const PlacedArg& arg, const char* name, ItemKind kind) : Item(arg, name, kind) {}
    virtual ~Instrument();
};
struct alignas(16) Figure : Object {            // characters and things without code of their own
    // The game's compiler saw this constructor's code, so it knew that the address of the name is not kept; noescape says so.
    Figure(const PlacedArg& arg, __attribute__((noescape)) const View& name);                                  // 0x09fee10
    Figure(const PlacedArg& arg, const char* name) : Figure(arg, View(name)) {}
    virtual ~Figure();
    char _48[0x2e0 - 0x48];
};
}

#define CREATE(Class_, Name_, ...) \
    __attribute__((used)) std::shared_ptr<Object> create##Name_(const std::shared_ptr<World>& world, const per::Param* param) { \
        auto& factory = ThingFactory::instance(); \
        return factory.create<per::Class_>(param, world, Name(per::nameOf(param).name), __VA_ARGS__); \
    }
// How many one of these is worth. They are constants in memory (0x16fae60, 0x16fbcb0, 0x16fbed8, 0x16fc048, 0x16fbd68): create() gets a reference.
static const int kMagicPowder = 1, kRupeeBlue = 5, kRupeeRed = 20, kRupeePurple = 50, kRupeeSilver = 100, kRupeeGold = 300;
#define COUNTED(Class_, Name_) CREATE(Class_, Name_, "Item" #Name_, ItemKind::Name_, k##Name_)
#define ITEM(Class_, Name_) CREATE(Class_, Name_, "Item" #Name_, ItemKind::Name_)
#define FIGURE(Name_) CREATE(Figure, Name_, #Name_)

// family 0x088ef50 _Z10createBombRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x088f080 _ZN12ThingFactory6createIN3per6PickupEJA9_c8ItemKindEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS6_I5WorldEERK4NameDpRKT0_
// family 0x088f540 _ZN3per5buildINS_6PickupEJA9_c8ItemKindEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x088f5f0 _ZN3per11buildSharedINS_6PickupEJA9_c8ItemKindEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
ITEM(Pickup, Bomb)
// family 0x0894f50 _Z11createArrowRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x0895080 _ZN12ThingFactory6createIN3per6PickupEJA10_c8ItemKindEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS6_I5WorldEERK4NameDpRKT0_
// family 0x0895540 _ZN3per5buildINS_6PickupEJA10_c8ItemKindEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x08955f0 _ZN3per11buildSharedINS_6PickupEJA10_c8ItemKindEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
ITEM(Pickup, Arrow)
// family 0x08946f0 _Z17createMagicPowderRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x0894830 _ZN12ThingFactory6createIN3per6PickupEJA16_c8ItemKindiEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS6_I5WorldEERK4NameDpRKT0_
// family 0x0894d00 _ZN3per5buildINS_6PickupEJA16_c8ItemKindiEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x0894dc0 _ZN3per11buildSharedINS_6PickupEJA16_c8ItemKindiEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
COUNTED(Pickup, MagicPowder)
// family 0x0896e50 _Z17createRupeePurpleRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
COUNTED(Pickup, RupeePurple)
// family 0x0896f90 _Z17createRupeeSilverRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
COUNTED(Pickup, RupeeSilver)
// family 0x0895dc0 _Z15createRupeeBlueRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x0895f00 _ZN12ThingFactory6createIN3per6PickupEJA14_c8ItemKindiEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS6_I5WorldEERK4NameDpRKT0_
// family 0x08963d0 _ZN3per5buildINS_6PickupEJA14_c8ItemKindiEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x0896490 _ZN3per11buildSharedINS_6PickupEJA14_c8ItemKindiEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
COUNTED(Pickup, RupeeBlue)
// family 0x08970d0 _Z15createRupeeGoldRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
COUNTED(Pickup, RupeeGold)
// family 0x0896620 _Z14createRupeeRedRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x0896750 _ZN12ThingFactory6createIN3per6PickupEJA13_c8ItemKindiEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS6_I5WorldEERK4NameDpRKT0_
// family 0x0896c10 _ZN3per5buildINS_6PickupEJA13_c8ItemKindiEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x0896cc0 _ZN3per11buildSharedINS_6PickupEJA13_c8ItemKindiEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
COUNTED(Pickup, RupeeRed)
// family 0x089daa0 _Z13createTailKeyRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x089dbe0 _ZN12ThingFactory6createIN3per3KeyEJA12_c8ItemKindEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS6_I5WorldEERK4NameDpRKT0_
// family 0x089e0b0 _ZN3per5buildINS_3KeyEJA12_c8ItemKindEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x089e160 _ZN3per11buildSharedINS_3KeyEJA12_c8ItemKindEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
ITEM(Key, TailKey)
// family 0x08a1400 _Z13createFaceKeyRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(Key, FaceKey)
// family 0x08a1540 _Z13createBirdKeyRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(Key, BirdKey)
// family 0x08a0be0 _Z15createAnglerKeyRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x08a0d10 _ZN12ThingFactory6createIN3per3KeyEJA14_c8ItemKindEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS6_I5WorldEERK4NameDpRKT0_
// family 0x08a11d0 _ZN3per5buildINS_3KeyEJA14_c8ItemKindEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x08a1280 _ZN3per11buildSharedINS_3KeyEJA14_c8ItemKindEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
ITEM(Key, AnglerKey)
// family 0x088c6b0 _Z16createPowerPieceRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x088c7f0 _ZN12ThingFactory6createIN3per7PowerUpEJA15_c8ItemKindEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS6_I5WorldEERK4NameDpRKT0_
// family 0x088cc80 _ZN3per5buildINS_7PowerUpEJA15_c8ItemKindEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x088cd30 _ZN3per11buildSharedINS_7PowerUpEJA15_c8ItemKindEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
ITEM(PowerUp, PowerPiece)
// family 0x088e7a0 _Z19createGuardianAcornRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x088e8e0 _ZN12ThingFactory6createIN3per7PowerUpEJA18_c8ItemKindEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS6_I5WorldEERK4NameDpRKT0_
// family 0x088ed10 _ZN3per5buildINS_7PowerUpEJA18_c8ItemKindEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x088edc0 _ZN3per11buildSharedINS_7PowerUpEJA18_c8ItemKindEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
ITEM(PowerUp, GuardianAcorn)
// family 0x08ab8a0 _Z19createFullMoonCelloRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x08ab9e0 _ZN12ThingFactory6createIN3per10InstrumentEJA18_c8ItemKindEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS6_I5WorldEERK4NameDpRKT0_
// family 0x08abe80 _ZN3per5buildINS_10InstrumentEJA18_c8ItemKindEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x08abf30 _ZN3per11buildSharedINS_10InstrumentEJA18_c8ItemKindEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
ITEM(Instrument, FullMoonCello)
// family 0x08afae0 _Z19createCoralTriangleRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(Instrument, CoralTriangle)
// family 0x08adc50 _Z15createConchHornRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x08add90 _ZN12ThingFactory6createIN3per10InstrumentEJA14_c8ItemKindEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS6_I5WorldEERK4NameDpRKT0_
// family 0x08ae1c0 _ZN3per5buildINS_10InstrumentEJA14_c8ItemKindEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x08ae270 _ZN3per11buildSharedINS_10InstrumentEJA14_c8ItemKindEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
ITEM(Instrument, ConchHorn)
// family 0x08ae3f0 _Z18createSeaLilysBellRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x08ae530 _ZN12ThingFactory6createIN3per10InstrumentEJA17_c8ItemKindEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS6_I5WorldEERK4NameDpRKT0_
// family 0x08ae960 _ZN3per5buildINS_10InstrumentEJA17_c8ItemKindEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x08aea10 _ZN3per11buildSharedINS_10InstrumentEJA17_c8ItemKindEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
ITEM(Instrument, SeaLilysBell)
// family 0x08aeb90 _Z14createSurfHarpRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x08aecd0 _ZN12ThingFactory6createIN3per10InstrumentEJA13_c8ItemKindEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS6_I5WorldEERK4NameDpRKT0_
// family 0x08af100 _ZN3per5buildINS_10InstrumentEJA13_c8ItemKindEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x08af1b0 _ZN3per11buildSharedINS_10InstrumentEJA13_c8ItemKindEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
ITEM(Instrument, SurfHarp)
// family 0x08af330 _Z17createWindMarimbaRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x08af470 _ZN12ThingFactory6createIN3per10InstrumentEJA16_c8ItemKindEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS6_I5WorldEERK4NameDpRKT0_
// family 0x08af8b0 _ZN3per5buildINS_10InstrumentEJA16_c8ItemKindEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x08af960 _ZN3per11buildSharedINS_10InstrumentEJA16_c8ItemKindEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
ITEM(Instrument, WindMarimba)
// family 0x08b03c0 _Z17createThunderDrumRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
ITEM(Instrument, ThunderDrum)
// family 0x08afc20 _Z22createEveningCalmOrganRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x08afd60 _ZN12ThingFactory6createIN3per10InstrumentEJA21_c8ItemKindEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS6_I5WorldEERK4NameDpRKT0_
// family 0x08b0190 _ZN3per5buildINS_10InstrumentEJA21_c8ItemKindEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x08b0240 _ZN3per11buildSharedINS_10InstrumentEJA21_c8ItemKindEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
ITEM(Instrument, EveningCalmOrgan)
// family 0x0a009d0 _Z18createNpcMadBatterRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x0a00b10 _ZN12ThingFactory6createIN3per6FigureEJA13_cEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS5_I5WorldEERK4NameDpRKT0_
// family 0x0a00fd0 _ZN3per5buildINS_6FigureEJA13_cEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x0a01080 _ZN3per11buildSharedINS_6FigureEJA13_cEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
FIGURE(NpcMadBatter)
// family 0x0a019f0 _Z18createNpcChristineRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
FIGURE(NpcChristine)
// family 0x0a03680 _Z18createNpcBirdGreenRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
FIGURE(NpcBirdGreen)
// family 0x0a011e0 _Z19createNpcFairyQueenRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x0a01320 _ZN12ThingFactory6createIN3per6FigureEJA14_cEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS5_I5WorldEERK4NameDpRKT0_
// family 0x0a017e0 _ZN3per5buildINS_6FigureEJA14_cEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x0a01890 _ZN3per11buildSharedINS_6FigureEJA14_cEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
FIGURE(NpcFairyQueen)
// family 0x0a02870 _Z19createNpcManbosFishRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
FIGURE(NpcManbosFish)
// family 0x0a02af0 _Z19createNpcChorusFrogRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
FIGURE(NpcChorusFrog)
// family 0x0a02c30 _Z19createNpcSecretZoraRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
FIGURE(NpcSecretZora)
// family 0x0a03540 _Z19createNpcBirdOrangeRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
FIGURE(NpcBirdOrange)
// family 0x0a04210 _Z19createObjBookSecretRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
FIGURE(ObjBookSecret)
// family 0x0a04b60 _Z19createObjDesertBoneRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
FIGURE(ObjDesertBone)
// family 0x0a029b0 _Z13createNpcMamuRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x0a021a0 _ZN12ThingFactory6createIN3per6FigureEJA8_cEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS5_I5WorldEERK4NameDpRKT0_
// family 0x0a02660 _ZN3per5buildINS_6FigureEJA8_cEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x0a02710 _ZN3per11buildSharedINS_6FigureEJA8_cEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
FIGURE(NpcMamu)
// family 0x0a03900 _Z13createNpcGullRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
FIGURE(NpcGull)
// family 0x0a04350 _Z21createObjRoosterBonesRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
// family 0x0a04490 _ZN12ThingFactory6createIN3per6FigureEJA16_cEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS5_I5WorldEERK4NameDpRKT0_
// family 0x0a04950 _ZN3per5buildINS_6FigureEJA16_cEEENSt3__110shared_ptrIT_EEPKNS_5ParamERK7NodeArgI5WorldEDpRKT0_
// family 0x0a04a00 _ZN3per11buildSharedINS_6FigureEJA16_cEEENSt3__110shared_ptrIT_EERKNS_9PlacedArgEDpRKT0_
FIGURE(ObjRoosterBones)
// family 0x0a05450 _Z21createObjTableBananasRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
FIGURE(ObjTableBananas)
// not matching yet: _ZN12ThingFactory6createIN3per6FigureEJA9_cEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS5_I5WorldEERK4NameDpRKT0_ (the two functions below it are inlined there), 0x0a01c70
// family 0x0a01b30 _Z14createNpcMooshRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
FIGURE(NpcMoosh)
// family 0x0a037c0 _Z14createNpcMouseRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
FIGURE(NpcMouse)
// family 0x0a04ca0 _Z14createObjChestRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
FIGURE(ObjChest)
// not matching yet: _ZN12ThingFactory6createIN3per6FigureEJA15_cEEENSt3__110shared_ptrIT_EERKPKNS1_5ParamERKNS5_I5WorldEERK4NameDpRKT0_ (the two functions below it are inlined there), 0x0a04f20
// family 0x0a04de0 _Z20createObjGhostsGraveRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
FIGURE(ObjGhostsGrave)
// family 0x0a05d60 _Z20createObjMarinLetterRKNSt3__110shared_ptrI5WorldEEPKN3per5ParamE
FIGURE(ObjMarinLetter)
