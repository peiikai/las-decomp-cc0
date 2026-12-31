// Things that burn away: the animation of the materials is played once and the thing goes. Names are guesses; the texts are from the game.
// build: lto ../mid/movers_inserted.cpp
#include "actor/ModelParts.h"
#define USED __attribute__((used))

namespace per {
struct BurnClip;                                                        // one animation, ready to play
struct Layout;                                                      // what the clip is bound to
struct FadeBefore;
template <int N> struct MaterialFade : Object {                                      // a part that plays animations of the materials
#define V(n) virtual void f##n();
    V(16) V(17)
    virtual void play(std::shared_ptr<BurnClip> clip, float blend);     // 0x090
    V(19) V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30)
    virtual const Layout* layout() const;                           // 0x0f8
#undef V
};
void findFadeInto(NOESCAPE ModelSource* out, const Archive* archive, const char* name);         // 0x1046840
MAKER ModelSource findFade(const Archive* archive, const char* name) { ModelSource made; findFadeInto(&made, archive, name); return made; }
void clipInto(NOESCAPE std::shared_ptr<BurnClip>* out, std::shared_ptr<Setup> file, const void* data, const Layout* layout);
MAKER std::shared_ptr<BurnClip> makeClip(ModelSource source, const Layout* layout) { std::shared_ptr<BurnClip> made; clipInto(&made, source.mObject, source.mMore, layout); return made; }        // 0x0fe7170
void fadeInto(NOESCAPE std::shared_ptr<MaterialFade<1>>* out, Node* owner, const Name& name, const std::shared_ptr<FadeBefore>& before, const int& kind);
void fadeInto(NOESCAPE std::shared_ptr<MaterialFade<2>>* out, Node* owner, const Name& name, const std::shared_ptr<FadeBefore>& before);
MAKER std::shared_ptr<MaterialFade<1>> insertFade(Node* owner, const Name& name, const std::shared_ptr<FadeBefore>& before, const int& kind) { std::shared_ptr<MaterialFade<1>> made; fadeInto(&made, owner, name, before, kind); return made; }        // 0x0ba4310
MAKER std::shared_ptr<MaterialFade<2>> insertFade(Node* owner, const Name& name, const std::shared_ptr<FadeBefore>& before) { std::shared_ptr<MaterialFade<2>> made; fadeInto(&made, owner, name, before); return made; }        // 0x0bf4a50
void remove(Object* thing);                                         // 0x0fac040

struct GrassThing : Node {
    void burn();
    char _88[0x130 - 0x88];
    std::shared_ptr<Archive> mFile;                                 // 0x130
    char _140[0x590 - 0x140];
    std::shared_ptr<FadeBefore> mBefore;                            // 0x590
    char _5a0[0x10];
    std::shared_ptr<MaterialFade<1>> mFade;                            // 0x5b0
};
struct BushThing : Node {
    void burn();
    char _88[0x130 - 0x88];
    std::shared_ptr<Archive> mFile;                                 // 0x130
    char _140[0x330 - 0x140];
    std::shared_ptr<MaterialFade<2>> mFade;                            // 0x330
    char _340[0x3a8 - 0x340];
    std::shared_ptr<FadeBefore> mBefore;                            // 0x3a8
};
// family 0x0ba3ed0 _ZN3per10GrassThing4burnEv
USED void GrassThing::burn() {
    mFade = insertFade(this, NAME("MaterialAnim"), mBefore, 1);
    if (!isAlive(mFade)) { remove(this); return; }
    ModelSource source = findFade(mFile.get(), "burn");
    if (!source.mMore) { remove(this); return; }
    std::shared_ptr<BurnClip> clip = makeClip(source, mFade->layout());
    if (!clip) { remove(this); return; }
    mFade->play(clip, 0.0f);
}
// family 0x0bf4620 _ZN3per9BushThing4burnEv
USED void BushThing::burn() {
    mFade = insertFade(this, NAME("MaterialAnim"), mBefore);
    if (!isAlive(mFade)) { remove(this); return; }
    ModelSource source = findFade(mFile.get(), "burn");
    if (!source.mMore) { remove(this); return; }
    std::shared_ptr<BurnClip> clip = makeClip(source, mFade->layout());
    if (!clip) { remove(this); return; }
    mFade->play(clip, 0.0f);
}
// Not in the game: keeps the makers from knowing their arguments.
USED void otherUses(GrassThing* grass, BushThing* bush, const Name& name, int kind, ModelSource* source, const char* text, std::shared_ptr<BurnClip>* clip, const Layout* layout) {
    grass->mFade = insertFade(bush, name, bush->mBefore, kind);
    bush->mFade = insertFade(grass, name, grass->mBefore);
    *source = findFade(grass->mFile.get(), text);
    *clip = makeClip(*source, layout);
}
}
