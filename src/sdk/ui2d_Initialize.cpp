// level: O3 no-exceptions
// flags: -g
// nn::ui2d: the start of the library, and the panes that work out their own matrix. The names are guesses.
#include "sdk/base.h"
#include "sdk/ui2d.h"
#include <arm_neon.h>
namespace nn { namespace os { struct Tick { s64 value; }; Tick GetSystemTick(); } }
namespace nn { namespace ui2d {
struct TinyMt {
    void Initialize(u32 seed) { state[0] = 0x6c078965 * (seed ^ (seed >> 30)) + 1; for (int i = 1; i < 4; ++i) { state[i] = 0x6c078965 * (state[i - 1] ^ (state[i - 1] >> 30)) + (i + 1); } }
    u32 state[4];
};
extern const void* g_DefaultTable; extern const u8 g_DefaultTableData[]; extern TinyMt g_Random;       // 0x1cd85d8, 0x1c841d8, 0x1cd85e0
// 0x1154b90 _ZN2nn4ui2d10InitializeEPFPvmmS1_EPFvS1_S1_ES1_
void Initialize(AllocateFunction allocate, FreeFunction free, void* userData) {
    const os::Tick tick = os::GetSystemTick(); util::ReferSymbol("SDK MW+Nintendo+NintendoWare_Ui2d-8_2_0-Release");
    Layout::SetAllocator(allocate, free, userData); g_DefaultTable = g_DefaultTableData; g_Random.Initialize(static_cast<u32>(tick.value));
}
class Table1c856d8 : public Pane {
public:
    virtual void Calculate(DrawInfo& info, CalculateContext& context, bool force);
    void PlaceHorizontal(); void PlaceHorizontalFromEnd(); void PlaceVertical(); void PlaceVerticalFromEnd();        // 0x117a2b0, 0x117ad50, 0x117af10, 0x117b9d0
    template <class Iterator> bool IsStretched(const Iterator& it) const;
    u32 kind; float margin; bool isStretched; u8 needsPlacing : 1, isVertical : 1, bitsdd : 6;                // 0xd4: 0 from the start, 1 centered, 2 from the end; 0xd8, 0xdc, 0xdd
};
// 0x117a200 _ZN2nn4ui2d12Table1c856d89CalculateERNS0_8DrawInfoERNS0_16CalculateContextEb
void Table1c856d8::Calculate(DrawInfo& info, CalculateContext& context, bool force) {
    if (needsPlacing) {
        needsPlacing = 0; CalculateGlobalMatrix(context, true);
        if (isVertical) { if (kind <= 1) { PlaceVertical(); } else { PlaceVerticalFromEnd(); } } else { if (kind <= 1) { PlaceHorizontal(); } else { PlaceHorizontalFromEnd(); } }
    }
    Pane::Calculate(info, context, force); LoadMatrix(info);
}
// The panes in it side by side or one below the other. The last one, or both outer ones, may take the space that is left.
inline Pane* ToPane(util::IntrusiveListNode* node) { return reinterpret_cast<Pane*>(reinterpret_cast<uintptr_t>(node) - 8); }
struct PlacedPane { PlacedPane() : size(0.0f), margin(0.0f), offset(0.0f), pane(nullptr) {} float size, margin, offset; Pane* pane; };
bool MeasureHorizontal(Pane* pane, PlacedPane* out); bool MeasureVertical(Pane* pane, PlacedPane* out);         // 0x117a560, 0x117b1d0
bool IsAlignmentExtendMargin(const Pane* pane);                            // 0x1168af0
inline void SetX(Pane* pane, float x) { pane->translate.x = x; pane->dirtyMatrix = true; }
inline void SetY(Pane* pane, float y) { pane->translate.y = y; pane->dirtyMatrix = true; }
inline void SetWidth(Pane* pane, float width) { pane->size.width = width; pane->dirtyMatrix = true; }
inline void SetHeight(Pane* pane, float height) { pane->size.height = height; pane->dirtyMatrix = true; }
inline void StretchRight(Pane* pane, float width) { SetWidth(pane, width); const float x = pane->translate.x; switch (pane->origin & 3) { case 0: SetX(pane, width * 0.5f + x); break; case 2: SetX(pane, width + x); break; } }
inline void StretchLeft(Pane* pane, float width) { SetWidth(pane, width); const float x = pane->translate.x; switch (pane->origin & 3) { case 0: SetX(pane, x - width * 0.5f); break; case 1: SetX(pane, x - width); break; } }
inline void StretchDown(Pane* pane, float height) { SetHeight(pane, height); const u8 origin = pane->origin; const float y = pane->translate.y; switch (origin >> 2 & 3) { case 0: SetY(pane, y - height * 0.5f); break; case 2: SetY(pane, y - height); break; } }
inline void StretchUp(Pane* pane, float height) { SetHeight(pane, height); const u8 origin = pane->origin; const float y = pane->translate.y; switch (origin >> 2 & 3) { case 0: SetY(pane, height * 0.5f + y); break; case 1: SetY(pane, height + y); break; } }
struct ReverseIterator {
    util::IntrusiveListNode* node;
    Pane& operator*() const { return *util::IntrusiveList<Pane, 8>::ToItem(node->prev); }
    ReverseIterator& operator++() { node = node->prev; return *this; }
};
template <class Iterator> inline bool Table1c856d8::IsStretched(const Iterator& it) const {
    if (!isStretched || children.root.next == &children.root) { return false; }
    const u32 k = kind; const Pane* pane = &*it;
    switch (k) { case 0: return children.ToItem(children.root.prev) == pane; case 1: return children.ToItem(children.root.next) == pane || children.ToItem(children.root.prev) == pane; case 2: return children.ToItem(children.root.next) == pane; default: return false; }
}
// 0x117a2b0 _ZN2nn4ui2d12Table1c856d815PlaceHorizontalEv
void Table1c856d8::PlaceHorizontal() {
    float total = 0.0f, position = 0.0f; if (kind != 1) { position = size.width * -0.5f; }
    bool isStarted = false; Pane* first = nullptr; Pane* last = nullptr;
    const util::IntrusiveList<Pane, 8>::iterator begin = children.begin(), end = children.end();
    for (util::IntrusiveList<Pane, 8>::iterator it = begin; end != it; ++it) {
        PlacedPane placed; if (!MeasureHorizontal(ToPane(it.node), &placed)) { continue; }
        if (IsStretched(it)) { placed.size = 0.0f; placed.offset = 0.0f; }
        if (isStarted) { position += placed.margin; } else { total -= placed.margin; first = placed.pane; }
        isStarted = true; last = placed.pane; SetX(&*it, position + placed.size * 0.5f - placed.offset); total += placed.margin + placed.size; position += placed.size;
    }
    if (kind == 1) { for (util::IntrusiveList<Pane, 8>::iterator it = begin; end != it; ++it) { const float half = total * 0.5f; if (it->visible && !IsAlignmentExtendMargin(ToPane(it.node))) { SetX(&*it, it->translate.x - half); } } }
    if (isStretched) { switch (kind) { case 0: { const float rest = size.width - total; StretchRight(last, rest); break; } case 1: { const float rest = (size.width - total) * 0.5f; StretchRight(last, rest); StretchLeft(first, rest); break; } default: break; } }
}
// OPEN 0x117ad50 _ZN2nn4ui2d12Table1c856d822PlaceHorizontalFromEndEv: 15 lines, order of the sums after SetX, x23/x24 swapped
void Table1c856d8::PlaceHorizontalFromEnd() {
    float total = 0.0f; float position = size.width * 0.5f; Pane* last = nullptr; bool isStarted = false;
    for (ReverseIterator it = {&children.root}, end = {children.root.next}; end.node != it.node; ++it) {
        PlacedPane placed; if (!MeasureHorizontal(&*it, &placed)) { continue; }
        if (IsStretched(it)) { placed.size = 0.0f; placed.offset = 0.0f; }
        if (isStarted) { position -= placed.margin; } else { total -= placed.margin; }
        SetX(&*it, position - placed.size * 0.5f - placed.offset); total += placed.margin + placed.size; position -= placed.size; isStarted = true; last = placed.pane;
    }
    if (isStretched) { StretchLeft(last, size.width - total); }
}
// 0x117af10 _ZN2nn4ui2d12Table1c856d813PlaceVerticalEv
void Table1c856d8::PlaceVertical() {
    float total = 0.0f, position = 0.0f; if (kind != 1) { position = size.height * 0.5f; }
    bool isStarted = false; Pane* first = nullptr; Pane* last = nullptr;
    const util::IntrusiveList<Pane, 8>::iterator begin = children.begin(), end = children.end();
    for (util::IntrusiveList<Pane, 8>::iterator it = begin; end != it; ++it) {
        PlacedPane placed; if (!MeasureVertical(ToPane(it.node), &placed)) { continue; }
        if (IsStretched(it)) { placed.size = 0.0f; placed.offset = 0.0f; }
        if (isStarted) { position -= placed.margin; } else { total -= placed.margin; first = placed.pane; }
        isStarted = true; last = placed.pane; SetY(&*it, position - placed.size * 0.5f - placed.offset); total += placed.margin + placed.size; position -= placed.size;
    }
    if (kind == 1) { for (util::IntrusiveList<Pane, 8>::iterator it = begin; end != it; ++it) { const float half = total * 0.5f; if (it->visible && !IsAlignmentExtendMargin(ToPane(it.node))) { SetY(&*it, it->translate.y + half); } } }
    if (isStretched) { switch (kind) { case 0: { const float rest = size.height - total; StretchDown(last, rest); break; } case 1: { const float rest = (size.height - total) * 0.5f; StretchDown(last, rest); StretchUp(first, rest); break; } default: break; } }
}
// OPEN 0x117b9d0 _ZN2nn4ui2d12Table1c856d820PlaceVerticalFromEndEv: 15 lines, order of the sums after SetY, x23/x24 swapped; the game adds size + position
void Table1c856d8::PlaceVerticalFromEnd() {
    float total = 0.0f; float position = size.height * -0.5f; Pane* last = nullptr; bool isStarted = false;
    for (ReverseIterator it = {&children.root}, end = {children.root.next}; end.node != it.node; ++it) {
        PlacedPane placed; if (!MeasureVertical(&*it, &placed)) { continue; }
        if (IsStretched(it)) { placed.size = 0.0f; placed.offset = 0.0f; }
        if (isStarted) { position += placed.margin; } else { total -= placed.margin; }
        SetY(&*it, position + placed.size * 0.5f - placed.offset); total += placed.margin + placed.size; position += placed.size; isStarted = true; last = placed.pane;
    }
    if (isStretched) { StretchUp(last, size.height - total); }
}
void GetViewMatrix(Matrix34x* matrix, const DrawInfo& info);               // 0x1174b90
inline void SetOrthographic(Matrix44x* out, float left, float right, float bottom, float top) {
    const float width = 1.0f / (right - left), sx = width + width, tx = -(left + right) * width;
    const float32x4_t row = vcombine_f32(float32x2_t{ sx, 0.0f }, float32x2_t{ 0.0f, tx });
    const float height = 1.0f / (top - bottom), sy = height + height, ty = -(bottom + top) * height;
    out->m[0] = row; out->m[1] = vcombine_f32(float32x2_t{ 0.0f, sy }, float32x2_t{ 0.0f, ty }); out->m[2] = float32x4_t{ 0.0f, 0.0f, -0.002f, -0.0f }; out->m[3] = float32x4_t{ 0.0f, 0.0f, 0.0f, 1.0f };
}
// OPEN 0x1155ce0 _ZN2nn4ui2d11CapturePane9CalculateERNS0_8DrawInfoERNS0_16CalculateContextEb: the copy of the projection stores 0x18, 0, 8, 0x10 of each half with single registers; 20 kinds of copies tried (assignment, memcpy, rows, vectors, loops)
void CapturePane::Calculate(DrawInfo& info, CalculateContext& context, bool force) {
    typedef float R __attribute__((ext_vector_type(4))); struct Copy { R m[4]; }; Copy copy __attribute__((aligned(8))); const Copy& from = reinterpret_cast<const Copy&>(info.projection); copy = from; const Matrix44x& saved = reinterpret_cast<const Matrix44x&>(copy); Matrix44x projection; Matrix34x view;
    const float right = size.width * 0.5f, top = size.height * 0.5f; SetOrthographic(&projection, -right, right, top, -top); info.SetProjection(projection);
    GetViewMatrix(&view, info); globalMatrix = view; ownMatrix = 1;
    Pane::Calculate(info, context, force); info.SetProjection(saved);
    if (info.drawCallback != nullptr) { info.drawCallback(info, this, info.drawUser); }
}
} }  // namespace nn::ui2d
