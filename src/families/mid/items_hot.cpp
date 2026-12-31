// The items whose creator ran in the profiling session: everything is in one function, as in families/actor/creators.cpp.
// Four more with one class for several items are in items_field.cpp.
// The names of the items are the game's own; class names are guesses.
// build: lto
#include "actor/Creator.h"
#include "actor/ItemKind.h"

namespace per {
struct View { const char* mData; size_t mLength; View(const char* s) : mData(s), mLength(__builtin_strlen(s)) {} };
bool isKnown(const char* part);                 // 0x08b6710, asks something about the settings from 0x180 on
struct ItemState { char _0[0x48]; };
extern const ItemState sGoldenLeaf[2], sHoneycomb[2], sRecoveryHeart[2], sSecretSeashell[2], sSleepyMushroom[2];
struct alignas(16) BaseItem : Middle {
    BaseItem(const LevelArg& arg, const View& name, ItemKind kind, int count, const ItemState* state);         // 0x08b6880
    // The game's findState() (0x08d2b80) is a switch over the kinds; with the kind known only the choice between two states is left.
    BaseItem(const LevelArg& arg, const char* name, ItemKind kind, const ItemState (&states)[2], int count = 1)
        : BaseItem(arg, View(name), kind, count, isKnown(arg.settings._0 + 0x180) ? &states[1] : &states[0]) {}
    virtual ~BaseItem();
    char _44[0xa4 - 0x44];
    unsigned short mVisible : 1, : 15;          // 0x0a4, name unknown
    char _a6[0x311 - 0xa6];
    bool _311;                                  // 0x311
    char _312[0x320 - 0x312];
};
struct FieldItem : BaseItem {                   // items that lie in the field
    template <class... A> FieldItem(const LevelArg& arg, A&&... more) : BaseItem(arg, more...) { _311 = false; mVisible = 0; }
    ~FieldItem();
};
struct GoldenLeaf : BaseItem { GoldenLeaf(const LevelArg& arg) : BaseItem(arg, "ItemGoldenLeaf", ItemKind::GoldenLeaf, sGoldenLeaf) {} ~GoldenLeaf(); };
struct Honeycomb : BaseItem { Honeycomb(const LevelArg& arg) : BaseItem(arg, "ItemHoneycomb", ItemKind::Honeycomb, sHoneycomb) {} ~Honeycomb(); };
struct RecoveryHeart : FieldItem { RecoveryHeart(const LevelArg& arg) : FieldItem(arg, "ItemRecoveryHeart", ItemKind::RecoveryHeart, sRecoveryHeart, 4) {} ~RecoveryHeart(); };
struct SecretSeashell : BaseItem { SecretSeashell(const LevelArg& arg) : BaseItem(arg, "ItemSecretSeashell", ItemKind::SecretSeashell, sSecretSeashell) {} ~SecretSeashell(); };
struct SleepyMushroom : BaseItem { SleepyMushroom(const LevelArg& arg) : BaseItem(arg, "ItemSleepyMushroom", ItemKind::SleepyMushroom, sSleepyMushroom) {} ~SleepyMushroom(); };
}

// family 0x08a5b10 _Z10createOnlyIN3per10GoldenLeafEENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
template std::shared_ptr<Object> createOnly<per::GoldenLeaf>(const std::shared_ptr<World>&, const per::Param*);
// family 0x08a8aa0 _Z10createOnlyIN3per9HoneycombEENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
template std::shared_ptr<Object> createOnly<per::Honeycomb>(const std::shared_ptr<World>&, const per::Param*);
// family 0x08b0500 _Z10createOnlyIN3per13RecoveryHeartEENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
template std::shared_ptr<Object> createOnly<per::RecoveryHeart>(const std::shared_ptr<World>&, const per::Param*);
// family 0x08b2f10 _Z10createOnlyIN3per14SecretSeashellEENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
template std::shared_ptr<Object> createOnly<per::SecretSeashell>(const std::shared_ptr<World>&, const per::Param*);
// family 0x08c8bd0 _Z10createOnlyIN3per14SleepyMushroomEENSt3__110shared_ptrI6ObjectEERKNS3_I5WorldEEPKNS0_5ParamE
template std::shared_ptr<Object> createOnly<per::SleepyMushroom>(const std::shared_ptr<World>&, const per::Param*);
