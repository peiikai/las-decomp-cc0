// Sets up the part that dresses the player ("<Enemy>:TailorPlayerComp") and hands it to the enemy's model. Names are guesses.
// build: lto
#include "actor/Factory.h"

struct TailorTarget {};                       // at 0x180 the list of callbacks that a Tailor adds itself to
struct TailorModel : TailorTarget {};
struct Tailor {
    void setAnimator(std::shared_ptr<TailorTarget> animator);        // 0xe3d4f0, a stand-in
    char _0[0x58];
    void* m58;
    void setUp(void* setup);                                     // 0xe3de50
};
// A stand-in: the game's function (0xe24ae0) makes a Tailor as a child of owner. Its body here is not decompiled.
__attribute__((noinline)) std::shared_ptr<Tailor> newTailor(void* owner, const Name& name, void* player) {
    extern void* newTailorPart(void*, const Name&, void*);
    return std::shared_ptr<Tailor>(static_cast<Tailor*>(newTailorPart(owner, name, player)), [](Tailor*) {});
}

// A stand-in as well.
__attribute__((noinline)) void Tailor::setAnimator(std::shared_ptr<TailorTarget> animator) {
    extern void prepare(), watch(Tailor*, TailorTarget*);
    if (!m58 || !animator) return;
    prepare();
    watch(this, animator.get());
}

// 0x0e3ea00 _Z10makeTailorPvS_NSt3__110shared_ptrI11TailorModelEES_RK4Name
__attribute__((noinline)) std::shared_ptr<Tailor> makeTailor(void* owner, void* player, std::shared_ptr<TailorModel> animator, void* setup, const Name& name) {
    std::shared_ptr<Tailor> tailor = newTailor(owner, name, player);
    tailor->setAnimator(animator);
    tailor->setUp(setup);
    return tailor;
}

namespace per {
struct Model {
    char _0[0xd0];
    std::shared_ptr<Tailor> mTailor;             // 0xd0
    void setTailor(std::shared_ptr<Tailor> tailor) { mTailor = tailor; }
};
// An enemy that can swallow the player or carry him; the parameters are the offsets of its members.
template <int AnimatorAt, int ModelAt, int SetupAt, int TailorAt> struct Dresser {
    char _0[0x1b0];
    char mPlayer[AnimatorAt - 0x1b0];            // 0x1b0
    std::shared_ptr<TailorModel> mAnimator;
    char _a[ModelAt - AnimatorAt - 0x10];
    Model* mModel;
    char _b[SetupAt - ModelAt - 8];
    char mSetup[TailorAt - SetupAt];
    std::shared_ptr<Tailor> mTailor;

    void addTailor(const char* name, size_t length) {
        mTailor = ::makeTailor(this, mPlayer, mAnimator, mSetup, Name(name, length));
        mModel->setTailor(mTailor);
    }
};

// The names of the classes are those in the strings.

struct Albatoss : Dresser<0x1030, 0x1150, 0x11a0, 0x14b8> { __attribute__((used)) void makeTailor() noexcept; };
// family 0x0166df0 _ZN3per8Albatoss10makeTailorEv
void Albatoss::makeTailor() noexcept { addTailor("Albatoss:TailorPlayerComp", 25); }

struct Angler : Dresser<0x1020, 0x10f0, 0x1150, 0x1540> { __attribute__((used)) void makeTailor() noexcept; };
// family 0x0192b30 _ZN3per6Angler10makeTailorEv
void Angler::makeTailor() noexcept { addTailor("Angler:TailorPlayerComp", 23); }

struct Dodongo : Dresser<0x1058, 0x1138, 0x1170, 0x14c8> { __attribute__((used)) void makeTailor() noexcept; };
// family 0x031daf0 _ZN3per7Dodongo10makeTailorEv
void Dodongo::makeTailor() noexcept { addTailor("Dodongo:TailorPlayerComp", 24); }

struct Gesso : Dresser<0x1010, 0x1050, 0x1090, 0x13d0> { __attribute__((used)) void makeTailor() noexcept; };
// family 0x035bc30 _ZN3per5Gesso10makeTailorEv
void Gesso::makeTailor() noexcept { addTailor("Gesso:TailorPlayerComp", 22); }

struct Minigler : Dresser<0x1010, 0x1050, 0x1090, 0x14a0> { __attribute__((used)) void makeTailor() noexcept; };
// family 0x050b660 _ZN3per8Minigler10makeTailorEv
void Minigler::makeTailor() noexcept { addTailor("Minigler:TailorPlayerComp", 25); }

struct Pakkun : Dresser<0x1060, 0x10c0, 0x10f0, 0x1618> { __attribute__((used)) void makeTailor() noexcept; };
// family 0x0561080 _ZN3per6Pakkun10makeTailorEv
void Pakkun::makeTailor() noexcept { addTailor("Pakkun:TailorPlayerComp", 23); }

struct DemonPot : Dresser<0x1010, 0x1100, 0x1150, 0x1578> { __attribute__((used)) void makeTailor() noexcept; };
// family 0x0601420 _ZN3per8DemonPot10makeTailorEv
void DemonPot::makeTailor() noexcept { addTailor("DemonPot:TailorPlayerComp", 25); }

struct PukuPuku : Dresser<0x1018, 0x10b8, 0x1100, 0x1590> { __attribute__((used)) void makeTailor() noexcept; };
// family 0x0611590 _ZN3per8PukuPuku10makeTailorEv
void PukuPuku::makeTailor() noexcept { addTailor("PukuPuku:TailorPlayerComp", 25); }

struct Teresa : Dresser<0x1010, 0x10e0, 0x1120, 0x14d0> { __attribute__((used)) void makeTailor() noexcept; };
// family 0x070cf30 _ZN3per6Teresa10makeTailorEv
void Teresa::makeTailor() noexcept { addTailor("Teresa:TailorPlayerComp", 23); }
}

// Those that live in water also need the surface of the water for the part.
__attribute__((noinline)) void addWaterSurface(void* owner, std::shared_ptr<Tailor> tailor, bool on, bool off, const Name& event, const Name& name, float a, float b) {      // 0xe3ecc0, a stand-in
    extern void addSurface(void*, std::shared_ptr<Tailor>, const Name&, const Name&, float, float), addOther(void*, bool, bool);
    addSurface(owner, tailor, event, name, a, b);
    addOther(owner, on, off);
}
__attribute__((used)) void addOthers(void* owner, std::shared_ptr<Tailor> tailor, const Name& name, bool on, bool off, float a, float b) {       // stands for the other callers
    addWaterSurface(owner, tailor, on, off, name, name, a, b);
}

namespace per {
struct Hiploop : Dresser<0x1010, 0x1070, 0x10c0, 0x1480> { __attribute__((used)) void makeTailor() noexcept; };
// family 0x03d7150 _ZN3per7Hiploop10makeTailorEv
void Hiploop::makeTailor() noexcept {
    mTailor = ::makeTailor(this, mPlayer, mAnimator, mSetup, Name("Hiploop:TailorPlayerComp", 24));
    addWaterSurface(this, mTailor, true, false, Name("WaterEvent", 10), Name("TailorWaterSurface", 18), 1.0f, 0.1f);
    mModel->setTailor(mTailor);
}

struct Kuribo : Dresser<0x1020, 0x1080, 0x10b0, 0x1470> { __attribute__((used)) void makeTailor() noexcept; };
// family 0x04689f0 _ZN3per6Kuribo10makeTailorEv
void Kuribo::makeTailor() noexcept {
    mTailor = ::makeTailor(this, mPlayer, mAnimator, mSetup, Name("Kuribo:TailorPlayerComp", 23));
    addWaterSurface(this, mTailor, true, false, Name("WaterEvent", 10), Name("TailorWaterSurface", 18), 1.0f, 0.1f);
    mModel->setTailor(mTailor);
}

struct Zombie : Dresser<0x1010, 0x1080, 0x1140, 0x14f0> { __attribute__((used)) void makeTailor() noexcept; };
// family 0x07a6b80 _ZN3per6Zombie10makeTailorEv
void Zombie::makeTailor() noexcept {
    mTailor = ::makeTailor(this, mPlayer, mAnimator, mSetup, Name("Zombie:TailorPlayerComp", 23));
    addWaterSurface(this, mTailor, true, false, Name("WaterEvent", 10), Name("TailorWaterSurface", 18), 1.0f, 0.1f);
    mModel->setTailor(mTailor);
}

// The setup lies before the animator here, and the model after the part.
struct Diver {
    char _0[0x1b0];
    char mPlayer[0x1050 - 0x1b0];                // 0x1b0
    char mSetup[0x14f0 - 0x1050];
    std::shared_ptr<TailorModel> mAnimator;      // 0x14f0
    char _a[0x1560 - 0x1500];
    std::shared_ptr<Tailor> mTailor;             // 0x1560
    Model* mModel;                               // 0x1570
    __attribute__((used)) void makeTailor() noexcept;
};
// family 0x06e8bf0 _ZN3per5Diver10makeTailorEv
void Diver::makeTailor() noexcept {
    mTailor = ::makeTailor(this, mPlayer, mAnimator, mSetup, Name("ActorTailorPlayer", 17));
    addWaterSurface(this, mTailor, true, false, Name("WaterEvent", 10), Name("TailorWaterSurface", 18), 1.0f, 0.1f);
    mModel->setTailor(mTailor);
}

struct TailorOwner {};
// Bosses keep themselves alive while the part is made.
template <int AnimatorAt, int ModelAt, int TailorAt> struct Boss {
    char _0[0x130];
    std::shared_ptr<TailorOwner> mOwner;                // 0x130
    char _a[0x1b0 - 0x140];
    char mPlayer[0xff0 - 0x1b0];                 // 0x1b0
    char mSetup[AnimatorAt - 0xff0];             // 0xff0
    std::shared_ptr<TailorModel> mAnimator;
    char _b[ModelAt - AnimatorAt - 0x10];
    Model* mModel;
    char _c[TailorAt - ModelAt - 8];
    std::shared_ptr<Tailor> mTailor;
    __attribute__((used, noinline)) void makeTailor();
};
template <int A, int M, int T> void Boss<A, M, T>::makeTailor() {
    std::shared_ptr<TailorOwner> owner = mOwner;
    mTailor = ::makeTailor(this, mPlayer, mAnimator, mSetup, Name("ActorTailorPlayer", 17));
    mModel->setTailor(mTailor);
}
// family 0x0218470 _ZN3per4BossILi5776ELi6240ELi6256EE10makeTailorEv
template struct Boss<0x1690, 0x1860, 0x1870>;
template struct Boss<0x13f0, 0x1520, 0x1530>;
template struct Boss<0x1420, 0x1460, 0x1470>;
template struct Boss<0x1410, 0x1490, 0x14a0>;
}

// Shots and other small things: the part is made and kept, nothing else.
namespace per {
template <int TailorAt> struct SmallDresser {
    char _0[0x1b0];
    char mPlayer[TailorAt - 0x1b0];              // 0x1b0
    std::shared_ptr<Tailor> mTailor;
    void addTailor(const char* name, size_t length) { void* player = mPlayer; mTailor = newTailor(this, Name(name, length), player); }
};

struct TailorAlbWind : SmallDresser<0x2a8> { __attribute__((used)) void makeTailor() noexcept; };
// family 0x0034040 _ZN3per13TailorAlbWind10makeTailorEv
void TailorAlbWind::makeTailor() noexcept { addTailor("AlbWind:TailorPlayerComp", 24); }

struct TailorAgahnimBulletP : SmallDresser<0x308> { __attribute__((used)) void makeTailor() noexcept; };
// family 0x0a5dc60 _ZN3per20TailorAgahnimBulletP10makeTailorEv
void TailorAgahnimBulletP::makeTailor() noexcept { addTailor("AgahnimBulletP:TailorPlayerComp", 31); }

struct TailorAlbFeather : SmallDresser<0x318> { __attribute__((used)) void makeTailor() noexcept; };
// family 0x0a5fc50 _ZN3per16TailorAlbFeather10makeTailorEv
void TailorAlbFeather::makeTailor() noexcept { addTailor("AlbFeather:TailorPlayerComp", 27); }

struct TailorBBES : SmallDresser<0x318> { __attribute__((used)) void makeTailor() noexcept; };
// family 0x0aa1e50 _ZN3per10TailorBBES10makeTailorEv
void TailorBBES::makeTailor() noexcept { addTailor("BBES:TailorPlayerComp", 21); }

struct TailorCrossMagic : SmallDresser<0x328> { __attribute__((used)) void makeTailor() noexcept; };
// family 0x0aeb210 _ZN3per16TailorCrossMagic10makeTailorEv
void TailorCrossMagic::makeTailor() noexcept { addTailor("CrossMagic:TailorPlayerComp", 27); }

struct TailorEyegoreShot : SmallDresser<0x318> { __attribute__((used)) void makeTailor() noexcept; };
// family 0x0b462f0 _ZN3per17TailorEyegoreShot10makeTailorEv
void TailorEyegoreShot::makeTailor() noexcept { addTailor("EyegoreShot:TailorPlayerComp", 28); }

struct TailorFaceLampFire : SmallDresser<0x318> { __attribute__((used)) void makeTailor() noexcept; };
// family 0x0b4be50 _ZN3per18TailorFaceLampFire10makeTailorEv
void TailorFaceLampFire::makeTailor() noexcept { addTailor("FaceLampFire:TailorPlayerComp", 29); }

struct TailorFireball : SmallDresser<0x318> { __attribute__((used)) void makeTailor() noexcept; };
// family 0x0b568d0 _ZN3per14TailorFireball10makeTailorEv
void TailorFireball::makeTailor() noexcept { addTailor("Fireball:TailorPlayerComp", 25); }

struct TailorPlain : SmallDresser<0x318> { __attribute__((used)) void makeTailor() noexcept; };
// family 0x0cb98c0 _ZN3per11TailorPlain10makeTailorEv
void TailorPlain::makeTailor() noexcept { addTailor("TailorPlayerComp", 16); }
}
