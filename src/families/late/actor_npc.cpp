// A person of the field: takes the row of its kind, makes its body and goes on when that has loaded (include/actor/SetUp.h). Names are guesses.
// build: lto ../lib/types.cpp
#include "actor/std.h"
#include "actor/SetUp.h"
#define USED __attribute__((used))
// ---- one number for each function
namespace field {
struct Sheet99; struct Line99;
struct Row99 {                                                      // a row and the sheet it belongs to
    Row99() : mLine(nullptr) {}
    Row99(Row99&& o) : mSheet(std::move(o.mSheet)), mLine(o.mLine) { o.mLine = nullptr; }
    Row99& operator=(Row99&& o) { mSheet = std::move(o.mSheet); mLine = o.mLine; o.mLine = nullptr; return *this; }
    std::shared_ptr<Sheet99> mSheet; Line99* mLine;
};
struct Rows99 {                                                     // 0x20 bytes
    static Rows99& instance() {
        if (!sInstance) sInstance = new Rows99;
        return *sInstance;
    }
    Rows99() : _0(nullptr), _8(nullptr), _10(nullptr), _18(nullptr) {}
    void rowInto(NOESCAPE Row99* out, unsigned char kind);
    MAKER Row99 row(unsigned char kind) noexcept { Row99 made; rowInto(&made, kind); return made; }     // 0x0899bc0
    void *_0, *_8, *_10, *_18;
    static Rows99* sInstance;                                       // 0x1cb2990
};
#define V(n) virtual void v##n();
struct Person99 {
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19) V(20) V(21) V(22) V(23) V(24)
    V(25) V(26) V(27) V(28) V(29) V(30) V(31) V(32) V(33) V(34) V(35) V(36)
    virtual std::shared_ptr<Part<99>> makeBody(const Name& name);   // 0x128
    void setUp();
    Node* node() { return reinterpret_cast<Node*>(this); }
    std::weak_ptr<Object> mWeak;                                    // 0x08
    char _18[0x2d0 - 0x18];
    Row99 mRow;                                                     // 0x2d0
    unsigned char mWho;                                             // 0x2e8
    std::shared_ptr<Part<99>> mBody;                                // 0x2f0
};
#undef V
// family 0x08b6b70 _ZN5field8Person995setUpEv
USED void Person99::setUp() {
    std::shared_ptr<Self<99>> self = selfOf<Self<99>>(mWeak);
    mRow = Rows99::instance().row(mWho);
    std::shared_ptr<Init<99>> init = addDeferredInit<99>(node(), Name("DeferredInit", 12));
    mBody = makeBody(Name("Npc", 3));
    if (!mBody) {
        destroy(node());
        return;
    }
    After<Loaded<99>>::end(mBody->mLoading, Begin<99>{self, init});
}
USED void usePerson99(Rows99& r, const std::weak_ptr<Object>& w, Node* n, const Name& name) { r.row(1); selfOf<Self<99>>(w); addDeferredInit<99>(n, name); }
}
