// The component that moves a skeleton model (0x177a70 makes it) and its clips. Names are guesses.
#pragma once
#include "actor/Part.h"
#define NOESCAPE __attribute__((noescape))                          // the real bodies do not keep the address of the result
#define MAKER __attribute__((noinline)) inline

namespace per {
struct Bones;
struct Archive {};
struct Model;
struct ClipData;
template <int N> struct MotionClip;                                 // the number only keeps the run counts of different users apart
struct ClipSource { std::shared_ptr<ClipData> mObject; void* mMore; };          // the file, kept alive, and one clip in it
void findClipInto(NOESCAPE ClipSource* out, const Archive* archive, const char* name);                      // 0x1046550
MAKER ClipSource findClip(const Archive* archive, const char* name) { ClipSource made; findClipInto(&made, archive, name); return made; }
template <int N> void makeClipFrom(NOESCAPE std::shared_ptr<MotionClip<N>>* out, ClipData* data, void* more, Bones* bones);
// 0x1033cd0. The compiler has to see that it only reads the source, after something else that it does first.
void beforeClip();
template <int N> MAKER std::shared_ptr<MotionClip<N>> makeClip(ClipSource source, Bones* bones) {
    std::shared_ptr<MotionClip<N>> made; beforeClip(); makeClipFrom(&made, source.mObject.get(), source.mMore, bones); return made;
}

// What the component can do; the numbers are the places in its table.
struct Animation {
#define V(n) virtual void v##n();
    V(00) V(01) V(02) V(03) V(04) V(05) V(06) V(07) V(08) V(09) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22)
    V(23) V(24) V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32)
    virtual Bones* bones();                                   // 0x108
#undef V
};
template <class A, class M> void makeAnimationInto(NOESCAPE std::shared_ptr<A>* out, Node* parent, const Name& name, const std::shared_ptr<M>& model);      // 0x0177a70
template <class A = Animation, class M> MAKER std::shared_ptr<A> makeAnimation(Node* parent, const Name& name, const std::shared_ptr<M>& model) {
    std::shared_ptr<A> made; makeAnimationInto(&made, parent, name, model); return made;
}
#define NAME(TEXT) Name(TEXT, sizeof(TEXT) - 1)

// An actor with its model file, its model and what moves it.
template <int cModel, int cAnimation> struct Animated : Node {
    char _88[0x130 - 0x88];
    const Archive* mArchive;                                        // 0x130
    char _138[cModel - 0x138];
    std::shared_ptr<Model> mModel;
    char _model[cAnimation - cModel - 0x10];
    std::shared_ptr<Animation> mAnimation;
};
}
