// Set-up of the things that are pushed or blown over (ObjGrave, ObjWeathercock, ObjSquareBlock and two more): the class adds the model for
// its kind and what it collides with. Names are guesses.
// build: lto ../lib/types.cpp
#include "actor_setup.h"
#include "ui/Steps.h"
extern float gStepsPerSecond;                                       // 0x1cc6e7c, guess
// ---- one number for each function
namespace field {
TEXT(48, "Obj", "ObjGrave")
struct Grave48 : Any<48> {
    Grave48(const NodeArg<Owner<48>>& node, const char* model, int kind);           // 0x0c803e0
    char _2e0[0x350 - 0x2e0];
};
struct Body48 { void attach(void* steps); };                        // 0x0e3de50
struct Thing48 : Self<48> {
    void setUp();
    void enterWait(int); void updateWait(); void enterMove(int); void updateMove(); void enterFall(int); void updateFall(); void enterEnd(int); void updateEnd();
    char _2a8[8];
    ui::Steps<Thing48, 4> mSteps;                                   // 0x2b0
    std::shared_ptr<Held<48>> mPart;                                // 0x3f0
    std::shared_ptr<Body48> mBody;                                  // 0x400
    char _410[0x20];
    float mStep;                                                    // 0x430
    char _434[0x28];
    bool mGone;                                                     // 0x45c, guess
    void* place() { return reinterpret_cast<char*>(this) + 0x1b0; }
};
template <int K> void partInto48(NOESCAPE std::shared_ptr<Held<48>>* out, Node* parent, NOESCAPE const Name& name, const char* model, NOESCAPE const int& kind);
template <int K> MAKER std::shared_ptr<Held<48>> addPart48(Node* parent, const Name& name, const char* model, const int& kind) { std::shared_ptr<Held<48>> made; partInto48<K>(&made, parent, name, model, kind); return made; }  // 0x0c7f320
template <int K> void plainInto48(NOESCAPE std::shared_ptr<Held<48>>* out, Node* parent, NOESCAPE const Name& name, NOESCAPE const int& kind);
template <int K> MAKER std::shared_ptr<Held<48>> addPlain48(Node* parent, const Name& name, const int& kind) { std::shared_ptr<Held<48>> made; plainInto48<K>(&made, parent, name, kind); return made; }  // 0x0c7f880, 0x0c7f5d0
void bodyInto48(NOESCAPE std::shared_ptr<Body48>* out, Node* parent, NOESCAPE const Name& name, const void* place);
MAKER std::shared_ptr<Body48> addBody48(Node* parent, const Name& name, const void* place) { std::shared_ptr<Body48> made; bodyInto48(&made, parent, name, place); return made; }               // 0x0e24ae0
inline std::shared_ptr<Body48> bodyOf48(Node* parent, const void* place, void* steps, const Name& name) {
    std::shared_ptr<Body48> made = addBody48(parent, name, place);
    made->attach(steps);
    return made;
}
// family 0x0c7c220 _ZN5field7Thing485setUpEv
USED void Thing48::setUp() {
    mGone = false;
    if (mOptions[7].isNumber() && mOptions[7].mValue == 1) mGone = true;
    mSteps.setOwner(this);
    mSteps.set(0, "Wait", &Thing48::enterWait, &Thing48::updateWait, nullptr);
    mSteps.set(1, "Move", &Thing48::enterMove, &Thing48::updateMove, nullptr);
    mSteps.set(2, "Fall", &Thing48::enterFall, &Thing48::updateFall, nullptr);
    mSteps.set(3, "End", &Thing48::enterEnd, &Thing48::updateEnd, nullptr);
    mStep = 60.0f / gStepsPerSecond;
    std::shared_ptr<Self<48>> self = selfOf<Self<48>>(this->weak_from());
    std::shared_ptr<Init<48>> init = addDeferredInit<48>(this, Name("DeferredInit", 12));
    switch (mKind) {
    case 0xcb: mPart = addHere<48, Grave48>(this, Name("Obj", 3), "ObjGrave", 3); break;
    case 0xc7: mPart = addPart48<0>(this, Name("Obj", 3), "ObjWeathercock", 0); break;
    case 0x138: mPart = addPlain48<0>(this, Name("Obj", 3), 0); break;
    case 0xf6: mPart = addPlain48<1>(this, Name("Obj", 3), 1); break;
    case 0x100: mPart = addPart48<0>(this, Name("Obj", 3), "ObjSquareBlock", 1); break;
    }
    if (!mPart) {
        destroy(this);
        return;
    }
    std::shared_ptr<After<Loaded<48>>::Ending> loading = Place<48>::loading(mPart.get());
    After<Loaded<48>>::endOf(loading, Start<48>{self, init});
    mBody = *reinterpret_cast<std::shared_ptr<Body48>*>(reinterpret_cast<char*>(mPart.get()) + 0x158);
    if (!mBody) mBody = bodyOf48(this, place(), &mSteps, Name("ActorTailorPlayer", 17));
}
}
