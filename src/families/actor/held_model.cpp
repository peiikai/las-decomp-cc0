// A model that is made as soon as its file is loaded. Names are guesses; the texts are from the game.
// build: lto ../mid/movers_inserted.cpp
#include "actor/ModelParts.h"
#include <cstring>
#include <stdexcept>
#define USED __attribute__((used))

struct PlayerManager {
    PlayerManager();                                                // 0x0007370
    static void destroy(PlayerManager* p);                          // 0x001bcf0
    static PlayerManager& instance() {
        if (!sInstance) {
            sInstance.reset(new PlayerManager);
            sInstance.get_deleter() = destroy;
        }
        return *sInstance;
    }
    char _0[0x540];
    std::weak_ptr<Object> mWorld;                                   // 0x540: guess
    char _550[0x6c0 - 0x550];
    static std::unique_ptr<PlayerManager, void (*)(PlayerManager*)> sInstance;       // 0x1c97188
};
namespace per {
template <int N> struct Flagged {
#define V(n) virtual void v##n();
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9)
#undef V
    virtual void activeChanged();                                   // 0x050
    bool isActive() const { return (mFlags & ObjectFlags::cActiveMask) == ObjectFlags::cActive; }
    void setShown(bool on) noexcept { bool was = isActive(); if (on) mFlags |= 1; else mFlags &= ~1u; bool now = isActive(); if (was != now) activeChanged(); }
    char _8[0x38]; unsigned mFlags;
};
typedef Mover<121> Skeleton; typedef std::shared_ptr<BeforeOf<121>> First;
struct Place { nn::util::Vector3f mOffset; nn::util::Quaternion mRotation; nn::util::Vector3f mScale; };
struct Angled { float mValues[9]; static const Angled standard; };  // 0x16ed4dc: offset, angles, scale
Place placeOf(const Angled& angled) noexcept;                                // 0x0148e90
struct PlacedCalls : ModelCalls { void place(const Place& p) { mOffset = p.mOffset; *(nn::util::Quaternion*)&_90 = p.mRotation; mScale = p.mScale; moved(); } };
struct ShapeOf;
void setGroupShown(ShapeOf* shape, long group, bool isOn) noexcept;          // 0x00231b0
struct ModelName { const char* mData; size_t mLength; ModelName() : mData(nullptr), mLength(0) {} ModelName(const ModelName&); ModelName& operator=(const ModelName&); };
struct Held : Node {                                                // guess: what somebody holds in the hand
    ModelName modelName() const;
    First& first() { return *(First*)&mFirstChild; }                // 0x080
    char _88[0x250 - 0x88];
    ShapeOf* mShape;                                                // 0x250
    char _258[0x2b8 - 0x258];
    std::shared_ptr<Skeleton> mModel;                                  // 0x2b8
    Archive* mArchive; void* _2d0; Flagged<1>* mShadow; void* _2e0; // 0x2c8
    unsigned char mKind;                                            // 0x2e8
    void makeModel();
};
struct Row { int _0; Angled mPlace; };
extern const Row* const rows[21];                                   // 0x1b5feb0
inline const Angled& placeOf(const Row* row) { if (row) return row->mPlace; return Angled::standard; }
inline const Row* rowOf(unsigned char kind) { if (kind >= 21) return nullptr; return rows[kind]; }
void nameInto(NOESCAPE ModelName* out, const Held* held);                // 0x0c29f10
MAKER ModelName Held::modelName() const { ModelName made; nameInto(&made, this); return made; }
// family 0x0c2b160 _ZN3per4Held9makeModelEv
USED void Held::makeModel() {
    if (mModel || !mArchive) return;
    const std::weak_ptr<Object>& world = PlayerManager::instance().mWorld;
    ModelSource source = findModel(mArchive, modelName().mData);
    mModel = insertPart<Skeleton>(this, Name("SkeletalModelComp", 17), First(first()), source, world);
    const Angled& where = placeOf(rowOf(mKind));
    ((PlacedCalls*)mModel.get())->place(placeOf(where));
    if (mShadow) mShadow->setShown(true);
    setGroupShown(mShape, 0, true);
}

// Not in the game: keeps the makers from knowing their arguments.
USED void otherUses(ModelSource* source, const Archive* archive, const char* name, ModelName* names, const Held* held) { *source = findModel(archive, name); names[0] = held->modelName(); names[1] = held[1].modelName(); }
}
