// The boss "StretchyGhost": the models of its two ghosts, what moves them, and the colour that each one has. Names are guesses; the texts are from the game.
// build: lto
// level: O3
#define ENEMY ghost_models
#include "actor/EnemySetUp.h"
#include <array>

namespace per { namespace ENEMY {
void makeGhostMaterialsInto(NOESCAPE std::shared_ptr<OwnMaterials>* out, Node* parent, NOESCAPE const Name& name, const std::shared_ptr<Model>& model);
MAKER std::shared_ptr<OwnMaterials> makeGhostMaterials(Node* parent, const Name& name, const std::shared_ptr<Model>& model) {        // 0x06eb7d0
    std::shared_ptr<OwnMaterials> made; beforeClip(); makeGhostMaterialsInto(&made, parent, name, model); return made;
}
__attribute__((used)) inline void otherGhostMaterials(std::shared_ptr<OwnMaterials>* out, Node* e, const Name& name, const std::shared_ptr<Model>& model) { *out = makeGhostMaterials(e, name, model); }
// A short text made from a pattern ("GhostModelComponent{0}").
struct ShortText {

    char mText[0x21];
    size_t mLength;
    ShortText() { mLength = 0; memset(mText, 0, sizeof mText); }
};
struct TextName : Name { TextName(const ShortText& text) : Name(text.mText, 0) { mLength = text.mLength; } };
void formatInto(NOESCAPE ShortText* out, const Name& pattern, unsigned char number);
MAKER void format(ShortText* out, const Name& pattern, const unsigned char& number) { beforeClip(); formatInto(out, pattern, number); }        // 0x06eb6a0
__attribute__((used)) inline void otherFormat(ShortText* out, const Name& pattern, const unsigned char& number) { format(out, pattern, number); }
void playOn(OwnMaterials* materials, int place, MaterialClip* clip, float blend);
MAKER void play(OwnMaterials* materials, int place, std::shared_ptr<MaterialClip> clip, float blend) { beforeClip(); playOn(materials, place, clip.get(), blend); }              // 0x1055830
__attribute__((used)) inline void otherPlay(OwnMaterials* materials, int place, const std::shared_ptr<MaterialClip>& clip, float blend) { play(materials, place, clip, blend); }
void makeColorClipFrom(NOESCAPE std::shared_ptr<MaterialClip>* out, MaterialClipData* data, void* more, MaterialPlace* place);
MAKER std::shared_ptr<MaterialClip> makeColorClip(MaterialSource source, MaterialPlace* place) {                                                             // 0x0fe7170, as makeMaterialClip
    std::shared_ptr<MaterialClip> made; beforeClip(); makeColorClipFrom(&made, source.mObject.get(), source.mMore, place); return made;
}
__attribute__((used)) inline void otherColorClip(std::shared_ptr<MaterialClip>* out, const MaterialSource& source, MaterialPlace* place) { *out = makeColorClip(source, place); }
#define FOUR(n) virtual void a##n(); virtual void b##n(); virtual void c##n(); virtual void d##n();
struct Player { FOUR(0) FOUR(1) FOUR(2) virtual void setTime(float time) noexcept; };                                        // 0x60
struct Speeder { FOUR(0) FOUR(1) virtual void v40(); virtual void setSpeed(float speed) noexcept; };                         // 0x48
#undef FOUR
struct Running { virtual void v0(); virtual void v1(); virtual bool isReady(); virtual void v3(); virtual void begin(); virtual void moveTo(float* time); };        // 0x10, 0x20, 0x28
struct Slot {                                                       // MaterialPlace seen as data
    void* _0; Running* mClip; void* mCount; float* mTime; char _20; bool mStarted;                // 0x08, 0x18, 0x21
    bool ready() const { return mClip && mClip->isReady(); }
    void start() { if (ready()) { mClip->begin(); mStarted = true; } if (ready()) mClip->moveTo(mTime); }
};
struct Names { const char* mNames[2]; const char* const& at(size_t i) const; };        // an array, its at() is 0x063a4d0
extern const Names cGhosts;                                         // 0x1baf2b8: "StretchyGhostBlue01" and another

struct Self : EnemyBase {
    void setUpModels() noexcept;
    char _ff0[0x14c0 - 0xff0];
    std::array<std::shared_ptr<Model>, 2> mModels;                  // 0x14c0
    std::array<std::shared_ptr<Clips>, 2> mClips;                   // 0x14e0
    std::array<std::shared_ptr<OwnMaterials>, 2> mMaterials;        // 0x1500
    char _1520[0x50];
    std::shared_ptr<HitColor> mHitColor;                            // 0x1570
};
static_assert(__builtin_offsetof(Self, mHitColor) == 0x1570, "");
// family 0x06e6b40 _ZN3per12ghost_models4Self11setUpModelsEv
__attribute__((used)) void Self::setUpModels() noexcept {
    ShortText text;
    for (unsigned char i = 0; i < 2; ++i) {
        ModelSource source = findModel(mFile.get(), cGhosts.at(i));
        format(&text, NAME("GhostModelComponent{0}"), i);
        mModels.at(i) = prependModel(this, TextName(text), source, Manager::instance().mWorld);
        format(&text, NAME("GhostSkeltalAnimComp{0}"), i);
        mClips.at(i) = makeClips(this, TextName(text), mModels.at(i));
        format(&text, NAME("GhostMaterialAnimComp{0}"), i);
        mMaterials.at(i) = makeGhostMaterials(this, TextName(text), mModels.at(i));
    }
    mHitColor = makeHitColor(this, NAME("DamageColor"), as<std::shared_ptr<Materials>>(mMaterials.at(1)));
    const unsigned short kind = at<unsigned short>(this, 0xa0);
    const float speed = kind == 0x4c ? 0.0f : kind == 0x4b ? 2.0f : 1.0f;
    static const char* const cColors[2] = {"StretchyGhostBlue01Color", "StretchyGhostBlue02Color"};
#pragma unroll
    for (int i = 0; i < 2; i++) {
        MaterialSource colors = findMaterialClip(mFile.get(), cColors[i]);
        if (colors.mMore) {
            std::shared_ptr<MaterialClip> clip = makeColorClip(colors, mMaterials.at(i)->place(0));
            play(mMaterials.at(i).get(), 0, clip, 0.0f);
            if (MaterialPlace* place = mMaterials.at(i)->place(0)) ((Player*)place)->setTime(0.0f);
            if (MaterialPlace* place = mMaterials.at(i)->place(0)) ((Speeder*)place)->setSpeed(speed);
            ((Slot*)mMaterials.at(i)->place(0))->start();
        }
    }
}
}}
