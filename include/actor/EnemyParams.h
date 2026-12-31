#pragma once
// The parameter file of the enemies and the parts that are set up from it. Names are guesses.
#include <memory>

struct Name;
struct Buffer; struct ModelBase {}; struct Model : ModelBase {}; struct ThrowShape; struct ThrowResource; struct Resource; struct Effect; struct Shape; struct Sound;
struct Row { char _0[0x108]; };

struct ParamFile {
    const Row* find(const Name&, size_t rowSize) const;         // 0x0fa6440
    std::shared_ptr<Buffer> getBuffer() const { return mBuffer; }
    char _0[0x60];
    std::shared_ptr<Buffer> mBuffer;                            // 0x60: keeps the rows alive
};

// A row together with the buffer it is in.
struct RowRef {
    RowRef() : row(nullptr) {}
    RowRef(const std::shared_ptr<Buffer>& b, const Row* r) : buffer(b), row(r) {}
    std::shared_ptr<Buffer> buffer;
    const Row* row;
};

struct EnemyParams {
    static EnemyParams& instance() {
        if (!sInstance) sInstance = new EnemyParams();
        return *sInstance;
    }
    RowRef find(const Name& name) const;
    std::shared_ptr<ParamFile> file;
    static EnemyParams* sInstance;                              // 0x1cad0a0
};

// What a part is set up with.
struct BodySetup { BodySetup(); BodySetup(const BodySetup&); virtual ~BodySetup(); char _8[0x70]; };                  // 0x00266e0
struct LinkSetup { std::shared_ptr<Shape> a; std::shared_ptr<Resource> b; };
struct ThrowSetup { std::shared_ptr<ThrowShape> a; std::shared_ptr<ThrowResource> b; std::shared_ptr<Effect> c; void* d; std::shared_ptr<Sound> e; };
struct ModelSetup {
        std::shared_ptr<ModelBase> model;
    std::shared_ptr<Resource> b;
};

struct Body {
    virtual void v0();
    void setUp(const BodySetup&);                               // 0x07cbe20
    char _8[0x118];
    unsigned char mKind;                                        // 0x120
    char _121[3];
    unsigned char mFlags;                                       // 0x124
    char _125[0xf];
    bool _134;
};
struct TouchBody : Body { void setUp(const BodySetup& s) { Body::setUp(s); mKind = 20; } };
struct HitBody : Body { void setUp(const BodySetup& s) { Body::setUp(s); _134 = false; mFlags &= ~2; } };
struct Links { void setUp(const LinkSetup& s) { mA = s.a; mB = s.b; } std::shared_ptr<Shape> mA; std::shared_ptr<Resource> mB; };
struct ModelLinks {  void setUp(const ModelSetup& s) { mA = s.model; mB = s.b; } std::shared_ptr<ModelBase> mA; std::shared_ptr<Resource> mB; };
struct Throw { void setUp(const ThrowSetup&) noexcept; char _0[0x98]; };     // 0x07cac10: the caller knows that it does not throw
struct Carry { void setUp(const LinkSetup&); };                 // 0x07d1130

struct Enemy {
    void load(const Name& name, const std::shared_ptr<Model>& model);
    void setUpParts(const RowRef& row, const std::shared_ptr<Model>& model);

    char _0[0x2c0];
    Body mBody;                 char _3f8[0x410 - 0x2c0 - sizeof(Body)];
    Body mBody2;                char _548[0x5b0 - 0x410 - sizeof(Body)];
    Body mBody3;                char _6e8[0x700 - 0x5b0 - sizeof(Body)];
    TouchBody mBody4;           char _838[0x8b0 - 0x700 - sizeof(Body)];
    HitBody mBody5;             char _9e8[0x9f8 - 0x8b0 - sizeof(Body)];
    Links mLinks;               char _a18[0xa30 - 0xa18];
    Links mLinks2;              char _a50[0xb28 - 0xa50];
    Throw mThrow;               char _bc0[0xbd0 - 0xbc0];
    Carry mCarry;               char _bd1[0xf90 - 0xbd1];
    ModelLinks mModel;
};

// Each reads the settings of one part.
template <int N> BodySetup bodySetup(const Enemy* e, RowRef r, const std::shared_ptr<Model>& m);
template <int N> LinkSetup linkSetup(const Enemy* e, RowRef r, const std::shared_ptr<Model>& m);
ThrowSetup throwSetup(const Enemy* e, RowRef r, const std::shared_ptr<Model>& m);
LinkSetup carrySetup(const Enemy* e, RowRef r, const std::shared_ptr<Model>& m);
ModelSetup modelSetup(const Enemy*, RowRef, const std::shared_ptr<Model>& m);
