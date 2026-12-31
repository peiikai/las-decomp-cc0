// The boss "DemonPot" as a thing to carry: the solid part that hands can touch, what the button does there, and what happens while it is
// carried. At the end it looks up the middle of its room. Names are guesses; the texts are from the game.
// build: lto
#define ENEMY demonpot_carry
#include "actor/BossColliders.h"

namespace per { namespace ENEMY {
struct BoxShape : Shape {                                           // vtable 0x1c50af8
    BoxShape(float x, float y, float z) : Shape(cBox) { mData = &mBox; mBox.x = x; mBox.y = y; mBox.z = z; }
    struct alignas(8) Data { Data() : kind(3), x(0), y(0), z(0) {} int kind; float x, y, z; } mBox;
};
struct Touch; struct Carry;                                         // what the calls get, not known
typedef std::function<void(const Touch&)> TouchCall;
typedef std::function<void(Carry&)> CarryCall;
typedef std::function<Reaction(Carry&)> LastCall;
struct Signals { char _0[0x4c0]; void* _4c0; Event<void(const Touch&)>* mTouched; };
struct HandPart : SolidPart {                                       // the part that the hands touch
    char _90[0x170 - sizeof(SolidPart)];
    std::shared_ptr<Signals> mSignals;                              // 0x170
    std::shared_ptr<Signals> signals() const { return mSignals; }
    void*& touched() { return signals()->_4c0; }
};
inline void listenTouched(const std::shared_ptr<HandPart>& part, const TouchCall& call) { ((Event<void(const Touch&)>**)&part->touched())[1]->listen(call); }
inline void send(std::shared_ptr<HandPart> part, unsigned kind, unsigned sender) { if (part) part->receive(Message(kind, sender, nullptr)); }
void insertHandPartInto(NOESCAPE std::shared_ptr<HandPart>* out, Node* parent, NOESCAPE const Name& name, Before* before, const Scene& scene, const Shape& shape, NOESCAPE const bool& on);
MAKER std::shared_ptr<HandPart> insertHandPart(Node* parent, const Name& name, const std::shared_ptr<Before>& before, const Scene& scene, const Shape& shape, const bool& on) {        // 0x038f320
    std::shared_ptr<HandPart> made; beforeClip(); insertHandPartInto(&made, parent, name, before.get(), scene, shape, on); return made;
}
__attribute__((used)) inline void otherHandPart(std::shared_ptr<HandPart>* out, Node* e, const Name& name, const std::shared_ptr<Before>& before, const Scene& scene, const Shape& shape, const bool& on) { *out = insertHandPart(e, name, before, scene, shape, on); }
struct Angle { Angle(float value) : mValue(value) {} float mValue; };
struct Action;                                                      // what the button does here
void insertActionInto(NOESCAPE std::shared_ptr<Action>* out, Node* parent, NOESCAPE const Name& name, Before* part, unsigned char kind, const Angle& angle, const float& reach);
MAKER std::shared_ptr<Action> insertAction(Node* parent, const Name& name, const std::shared_ptr<Before>& part, const unsigned char& kind, const Angle& angle, const float& reach) {        // 0x0602740
    std::shared_ptr<Action> made; beforeClip(); insertActionInto(&made, parent, name, part.get(), kind, angle, reach); return made;
}
__attribute__((used)) inline void otherAction(std::shared_ptr<Action>* out, Node* e, const Name& name, const std::shared_ptr<Before>& part, const unsigned char& kind, const Angle& angle, const float& reach) { *out = insertAction(e, name, part, kind, angle, reach); }
struct Carryable {
    char _0[0x78];
    struct Hook { std::shared_ptr<Event<void(Carry&)>> mEvent; char _10[0x48]; } mHooks[5];                // 0x78, 0xd0, 0x128, 0x180, 0x1d8
    char _230[0x292 - 0x230];
};
struct Carryable2 { char _0[0x220]; LastCall mLast; void setLast(LastCall call) { mLast = call; } };
inline void listen(const std::shared_ptr<Carryable>& part, int which, const CarryCall& call) { part->mHooks[which].mEvent->listen(call); }
void makeCarryableInto(NOESCAPE std::shared_ptr<Carryable>* out, Node* parent, NOESCAPE const Name& name);
MAKER std::shared_ptr<Carryable> makeCarryable(Node* parent, const Name& name) { std::shared_ptr<Carryable> made; beforeClip(); makeCarryableInto(&made, parent, name); return made; }        // 0x0602f70
struct Room { char _0[0x20]; Vector3f mLow, mHigh; };               // 0x20, 0x30
struct Rooms { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual std::shared_ptr<Room> find(const Vector3f& at) const; };        // 0x20
struct Level { char _0[0x208]; Rooms* mRooms; std::shared_ptr<Room> roomAt(const Vector3f& at) const { if (mRooms) return mRooms->find(at); return {}; } };
void levelInto(NOESCAPE std::shared_ptr<Level>* out, void* holder);
MAKER std::shared_ptr<Level> levelOf(void* holder) { std::shared_ptr<Level> made; beforeClip(); levelInto(&made, holder); return made; }        // 0x001b730
__attribute__((used)) inline void otherLevel(std::shared_ptr<Level>* out, void* holder) { *out = levelOf(holder); }

struct Self : EnemyBase {
    typedef const std::weak_ptr<Self>& Me;
    void setUpCarry(Me self) noexcept;
    Vector3f& position() { return *(Vector3f*)mPlace; }
    char _ff0[0x15e0 - 0xff0];
    std::shared_ptr<HandPart> mHands;                               // 0x15e0
    std::shared_ptr<Action> mAction;                                // 0x15f0
    std::shared_ptr<Carryable> mCarryable;                          // 0x1600
    char _1610[0x20];
    Vector3f mMiddle;                                               // 0x1630
};
void touched(Self::Me self, const Touch& what); void taken(Self::Me self, Carry& what); void held(Self::Me self, Carry& what); void thrown(Self::Me self, Carry& what);
void dropped(Self::Me self, Carry& what); void landed(Self::Me self, Carry& what); Reaction broken(Self::Me self, Carry& what);
#define CARRY(F) [self](Carry& what) { F(self, what); }
// family 0x0601960 _ZN3per14demonpot_carry4Self10setUpCarryERKNSt3__18weak_ptrIS1_EE
__attribute__((used)) void Self::setUpCarry(Me self) noexcept {
    {
        const Scene& scene = currentScene();
        BoxShape box(0.6f, 0.6f, 0.90000004f);
        mHands = insertHandPart(this, NAME("DemonPot:CarryColComp"), std::shared_ptr<Before>(firstChild()), scene, box, false);
        mHands->setMode(1);
        mHands->addLayer(0);
        mHands->setOffset(Vector3f{0, 0.6f, -0.3f});
        listenTouched(mHands, [self](const Touch& what) { touched(self, what); });
        send(mHands, 0xd1063cc8, mId);
    }
    static const Angle cAngle(0.7853982f);
    static constexpr float cReach = 2.0f;
    mAction = insertAction(this, NAME("DemonPotDoAction"), std::shared_ptr<Before>(as<std::shared_ptr<Before>>(mHands)), 4, cAngle, cReach);
    mCarryable = makeCarryable(this, NAME("DemonPot:CarryableComp"));
    at<bool>(mCarryable.get(), 0x292) = false;
    listen(mCarryable, 0, CARRY(taken));
    listen(mCarryable, 1, CARRY(held));
    listen(mCarryable, 2, CARRY(thrown));
    listen(mCarryable, 3, CARRY(dropped));
    listen(mCarryable, 4, CARRY(landed));
    ((Carryable2*)mCarryable.get())->setLast([self](Carry& what) -> Reaction { return broken(self, what); });
    auto level = levelOf(at<void*>(&Manager::instance(), 0x4a8));
    if (level) {
        std::shared_ptr<Room> room = level->roomAt(position());
        if (room) {
            const float x = (room->mLow.mValue[0] + room->mHigh.mValue[0]) * 0.5f, z = (room->mLow.mValue[2] + room->mHigh.mValue[2]) * 0.5f;
            mMiddle.mValue = Vector3f::Lanes{x, position().mValue[1], z, 0};
        }
    }
}
}}
