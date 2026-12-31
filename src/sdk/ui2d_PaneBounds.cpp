// level: O3 no-exceptions
// flags: -g
// nn::ui2d: the space that a pane and the panes below it take up. The names are guesses.
#include "sdk/ui2d.h"
#include "sdk/ui2d_Window.h"
#include "sdk/ui2d_SmallPanes.h"
#include "sdk/ui2d_RowMatrix.h"
namespace nn { namespace ui2d {
RowMatrix GetLocalMatrix(const Pane* pane);                                // 0x117c180
inline void Mul(RowMatrix* out, const RowMatrix& a, const RowMatrix& b) {
    const float32x4_t zero = vdupq_n_f32(0.0f); RowMatrix r; const float32x4_t d0 = vdupq_laneq_f32(a.v[0], 3); r.v[0] = vaddq_f32(vfmaq_laneq_f32(vfmaq_laneq_f32(vmulq_laneq_f32(b.v[0], a.v[0], 0), b.v[1], a.v[0], 1), b.v[2], a.v[0], 2), __builtin_shufflevector(zero, d0, 0, 1, 2, 5)); r.v[1] = vaddq_f32(vfmaq_laneq_f32(vfmaq_laneq_f32(vmulq_laneq_f32(b.v[0], a.v[1], 0), b.v[1], a.v[1], 1), b.v[2], a.v[1], 2), __builtin_shufflevector(zero, vdupq_laneq_f32(a.v[1], 3), 0, 1, 2, 5)); r.v[2] = vaddq_f32(vfmaq_laneq_f32(vfmaq_laneq_f32(vmulq_laneq_f32(b.v[0], a.v[2], 0), b.v[1], a.v[2], 1), b.v[2], a.v[2], 2), __builtin_shufflevector(zero, vdupq_laneq_f32(a.v[2], 3), 0, 1, 2, 5)); *out = r;
}
inline float32x4_t TransformPoint(const RowMatrix& m, float32x4_t p) {
    const float32x4_t zero = vdupq_n_f32(0.0f); const float32x4x2_t a = vzipq_f32(m.v[0], m.v[2]), b = vzipq_f32(m.v[1], zero), c = vzipq_f32(a.val[0], b.val[0]), d = vzipq_f32(a.val[1], b.val[1]);
    return vaddq_f32(d.val[1], vfmaq_laneq_f32(vfmaq_laneq_f32(vmulq_laneq_f32(c.val[0], p, 0), c.val[1], p, 1), d.val[0], p, 2));
}
struct PaneArea { PaneArea() {} float left, top, right, bottom; };
inline float32x4_t MakePoint(float x, float y) { const float32x4_t p = { x, y, 0.0f, 0.0f }; return p; }
inline void MakeTranslation(RowMatrix* out, const float32x4_t& t) {
    const float32x4_t c0 = { 1.0f, 0.0f, 0.0f, 0.0f }, c1 = { 0.0f, 1.0f, 0.0f, 0.0f }, c2 = { 0.0f, 0.0f, 1.0f, 0.0f }; out->v[0] = vsetq_lane_f32(vgetq_lane_f32(t, 0), c0, 3); out->v[1] = vsetq_lane_f32(vgetq_lane_f32(t, 1), c1, 3); out->v[2] = vsetq_lane_f32(vgetq_lane_f32(t, 2), c2, 3);
}
inline void MulParent(RowMatrix* out, const RowMatrix& a, const RowMatrix& b) {
    const float32x4_t zero = vdupq_n_f32(0.0f); RowMatrix r; r.v[0] = vaddq_f32(vfmaq_laneq_f32(vfmaq_laneq_f32(vmulq_laneq_f32(b.v[0], a.v[0], 0), b.v[1], a.v[0], 1), b.v[2], a.v[0], 2), __builtin_shufflevector(zero, vdupq_laneq_f32(a.v[0], 3), 0, 1, 2, 5)); const float32x4_t d1 = vdupq_laneq_f32(a.v[1], 3); r.v[1] = vaddq_f32(vfmaq_laneq_f32(vfmaq_laneq_f32(vmulq_laneq_f32(b.v[0], a.v[1], 0), b.v[1], a.v[1], 1), b.v[2], a.v[1], 2), __builtin_shufflevector(zero, d1, 0, 1, 2, 5)); r.v[2] = vaddq_f32(vfmaq_laneq_f32(vfmaq_laneq_f32(vmulq_laneq_f32(b.v[0], a.v[2], 0), b.v[1], a.v[2], 1), b.v[2], a.v[2], 2), __builtin_shufflevector(zero, vdupq_laneq_f32(a.v[2], 3), 0, 1, 2, 5)); *out = r;
}
// 0x117c830 _ZN2nn4ui2d18GetTransformedRectEPNS0_4RectEPKNS0_4PaneEPKNS0_9Matrix34xEffff
void GetTransformedRect(Rect* __restrict out, const Pane* pane, const Matrix34x* matrix, float width, float height, float x, float y) {
    const float halfWidth = width * 0.5f, halfHeight = height * 0.5f; RowMatrix m = GetLocalMatrix(pane); if (matrix != nullptr) { MulParent(&m, reinterpret_cast<const RowMatrix&>(*matrix), m); }
    RowMatrix move; const float32x4_t offset = { halfWidth + x, y - halfHeight, 0.0f, 0.0f }; MakeTranslation(&move, offset); { RowMatrix r; Mul(&r, m, move); m = r; }
    const float32x4_t corners[4] = { MakePoint(-halfWidth, halfHeight), MakePoint(halfWidth, halfHeight), MakePoint(halfWidth, -halfHeight), MakePoint(-halfWidth, -halfHeight) }; float32x4_t points[4]; for (int i = 0; i < 4; ++i) { points[i] = TransformPoint(m, corners[i]); } float left = 3.40282347e+38f, top = -3.40282347e+38f, right = -3.40282347e+38f, bottom = 3.40282347e+38f;
    for (int i = 0; i < 4; ++i) { right = points[i][0] < right ? right : points[i][0]; top = points[i][1] < top ? top : points[i][1]; left = left < points[i][0] ? left : points[i][0]; bottom = bottom < points[i][1] ? bottom : points[i][1];}
    out->bottom = bottom; out->right = right; out->top = top; out->left = left;
}
// 0x117bc30 _ZN2nn4ui2d11GetTextRectEPNS0_4RectEPKNS0_4PaneEffffff
void GetTextRect(Rect* __restrict out, const Pane* pane, float width, float height, float x, float y, float textWidth, float textHeight) {
    RowMatrix m = GetLocalMatrix(pane); const float halfWidth = width * 0.5f, halfHeight = height * 0.5f;
    RowMatrix move; const float32x4_t offset = { halfWidth + x, y - halfHeight, 0.0f, 0.0f }; MakeTranslation(&move, offset); { RowMatrix r; Mul(&r, m, move); m = r; }
    const float halfTextWidth = textWidth * 0.5f, halfTextHeight = textHeight * 0.5f;
    float32x4_t corners[4] = { MakePoint(-halfTextWidth, halfTextHeight), MakePoint(halfTextWidth, halfTextHeight), MakePoint(halfTextWidth, -halfTextHeight), MakePoint(-halfTextWidth, -halfTextHeight) };
    if (const TextBox* box = DynamicCast<const TextBox>(pane)) {
        switch (box->textOrigin.x) { case 1: { const float spaceX = halfWidth - halfTextWidth; for (int i = 0; i < 4; ++i) { corners[i] = MakePoint(corners[i][0] - spaceX, corners[i][1]); } break; } case 2: { const float spaceX = halfWidth - halfTextWidth; for (int i = 0; i < 4; ++i) { corners[i] = MakePoint(corners[i][0] + spaceX, corners[i][1]); } break; } }
        if (!box->isOriginCentered) { switch (box->textOrigin.y) { case 1: { const float spaceY = halfHeight - halfTextHeight; for (int i = 0; i < 4; ++i) { corners[i] = MakePoint(corners[i][0], corners[i][1] + spaceY); } break; } case 2: { const float spaceY = halfHeight - halfTextHeight; for (int i = 0; i < 4; ++i) { corners[i] = MakePoint(corners[i][0], corners[i][1] - spaceY); } break; } } }
    }
    for (int i = 0; i < 4; ++i) { corners[i] = TransformPoint(m, corners[i]); } float left = 3.40282347e+38f, top = -3.40282347e+38f, right = -3.40282347e+38f, bottom = 3.40282347e+38f;
    for (int i = 0; i < 4; ++i) { right = corners[i][0] < right ? right : corners[i][0]; top = corners[i][1] < top ? top : corners[i][1]; left = left < corners[i][0] ? left : corners[i][0]; bottom = bottom < corners[i][1] ? bottom : corners[i][1];}
    out->bottom = bottom; out->right = right; out->top = top; out->left = left;
}
bool IsAlignmentExtendMargin(const Pane* pane);                            // 0x1168af0
template <class T> inline const T& Min(const T& a, const T& b) { return b < a ? b : a; }
template <class T> inline const T& Max(const T& a, const T& b) { return a < b ? b : a; }
inline Pane* ToPane(util::IntrusiveListNode* node) { return reinterpret_cast<Pane*>(reinterpret_cast<uintptr_t>(node) - 8); }
inline float GetOffsetX(const Pane* pane, float width) { switch (pane->GetOriginX()) { case 1: return 0.0f; case 2: return -width; default: return width * -0.5f; } }
inline float GetOffsetY(const Pane* pane, float height) { switch (pane->GetOriginY()) { case 1: return 0.0f; case 2: return height; default: return height * 0.5f; } }
inline void GetRect(Rect* out, const Pane* pane, const Matrix34x* matrix, float width, float height) { const float x = GetOffsetX(pane, width), y = GetOffsetY(pane, height); GetTransformedRect(out, pane, matrix, width, height, x, y); }
inline float GetTextWidth(const TextBox* box) { const TextBox::DrawRect rect = box->GetTextDrawRect(); return rect.right - rect.left; }
inline float GetTextHeight(const TextBox* box) { const TextBox::DrawRect rect = box->GetTextDrawRect(); return rect.top - rect.bottom; }
inline void AlignHorizontal(float* from, float* to, const TextBox* box, const PaneArea& own, const PaneArea& area) {
    const float space = area.right - area.left;
    switch (box->textOrigin.x) { case 2: *to = own.right; *from = *to - space; break; case 1: *from = own.left; *to = *from + space; break; default: *from = area.left; *to = area.right; break; }
}
inline void AlignVertical(float* from, float* to, const TextBox* box, const PaneArea& own, const PaneArea& area) {
    const float space = area.top - area.bottom; if (box->isOriginCentered) { *to = area.bottom; *from = area.top; } else { switch (box->textOrigin.y) { case 1: *from = own.top; *to = *from - space; break; case 2: *to = own.bottom; *from = *to + space; break; default: *to = area.bottom; *from = area.top; break; } }
}
// 0x117c320 _ZN2nn4ui2d19GetHorizontalBoundsEPNS0_4PaneEPfS3_PKNS0_9Matrix34xE
void GetHorizontalBounds(Pane* pane, float* left, float* right, const Matrix34x* matrix) {
    if (!pane->visible) { return; }
    if (!IsAlignmentExtendMargin(pane)) {
        float from = 3.40282347e+38f, to = -3.40282347e+38f;
        if (TextBox* box = DynamicCast<TextBox>(pane)) {
            PaneArea own; GetRect(reinterpret_cast<Rect*>(&own), box, matrix, box->size.width, box->size.height);
            const float width = GetTextWidth(box), height = GetTextHeight(box); PaneArea area; GetRect(reinterpret_cast<Rect*>(&area), box, matrix, width, height); AlignHorizontal(&from, &to, box, own, area);
        } else {
            Picture* picture = DynamicCast<Picture>(pane); Window* window = DynamicCast<Window>(pane);
            if (picture != nullptr || window != nullptr) { PaneArea area; GetRect(reinterpret_cast<Rect*>(&area), pane, matrix, pane->size.width, pane->size.height); from = area.left; to = area.right; }
        }
        *left = Min(*left, from); *right = Max(*right, to);
    }
    for (Pane& child : pane->children) { GetHorizontalBounds(&child, left, right, matrix); }
}
// 0x117caa0 _ZN2nn4ui2d17GetVerticalBoundsEPNS0_4PaneEPfS3_PKNS0_9Matrix34xE
void GetVerticalBounds(Pane* pane, float* top, float* bottom, const Matrix34x* matrix) {
    if (!pane->visible) { return; }
    if (!IsAlignmentExtendMargin(pane)) {
        float to = 3.40282347e+38f, from = -3.40282347e+38f;
        if (TextBox* box = DynamicCast<TextBox>(pane)) {
            PaneArea own; GetRect(reinterpret_cast<Rect*>(&own), box, matrix, box->size.width, box->size.height);
            const float width = GetTextWidth(box), height = GetTextHeight(box); PaneArea area; GetRect(reinterpret_cast<Rect*>(&area), box, matrix, width, height); AlignVertical(&from, &to, box, own, area);
        } else {
            Picture* picture = DynamicCast<Picture>(pane); Window* window = DynamicCast<Window>(pane);
            if (picture != nullptr || window != nullptr) { PaneArea area; GetRect(reinterpret_cast<Rect*>(&area), pane, matrix, pane->size.width, pane->size.height); to = area.bottom; from = area.top; }
        }
        *top = Max(*top, from); *bottom = Min(*bottom, to);
    }
    for (Pane& child : pane->children) { GetVerticalBounds(&child, top, bottom, matrix); }
}
bool IsAlignmentMarginGiven(const Pane* pane); bool IsAlignmentLast(const Pane* pane); float GetAlignmentMargin(const Pane* pane);       // 0x1168b50, 0x1168bb0, 0x1168c10
struct PlacedPane { PlacedPane() : size(0.0f), margin(0.0f), offset(0.0f), pane(nullptr) {} float size, margin, offset; Pane* pane; };
inline float32x4_t RotatePoint(const RowMatrix& m, float32x4_t p) { RowMatrix r; for (int i = 0; i < 3; ++i) { r.v[i] = vsetq_lane_f32(0.0f, m.v[i], 3); } return TransformPoint(r, p); }
inline bool MeasureChildrenX(Pane* pane, PlacedPane* out) {
    const bool isVisible = pane->visible; float left = 3.40282347e+38f, right = -3.40282347e+38f, size = 0.0f; const RowMatrix m = GetLocalMatrix(pane); for (Pane& child : pane->children) { GetHorizontalBounds(&child, &left, &right, reinterpret_cast<const Matrix34x*>(&m)); }
    if (!(left > right)) { right -= m.v[0][3]; left -= m.v[0][3]; size = right - left; out->offset = (right + left) * 0.5f; } out->size = size; return isVisible && size != 0.0f;
}
inline bool MeasureChildrenY(Pane* pane, PlacedPane* out) {
    const bool isVisible = pane->visible; float top = -3.40282347e+38f, bottom = 3.40282347e+38f, size = 0.0f; const RowMatrix m = GetLocalMatrix(pane); for (Pane& child : pane->children) { GetVerticalBounds(&child, &top, &bottom, reinterpret_cast<const Matrix34x*>(&m)); }
    if (!(top < bottom)) { top -= m.v[1][3]; bottom -= m.v[1][3]; size = top - bottom; out->offset = (top + bottom) * 0.5f; } out->size = size; return isVisible && size != 0.0f;
}
inline bool MeasureListX(Pane* pane, PlacedPane* out, util::IntrusiveList<Pane, 8>::iterator it, util::IntrusiveList<Pane, 8>::iterator end) {
    const bool isVisible = pane->visible; float left = 3.40282347e+38f, right = -3.40282347e+38f; const RowMatrix m = GetLocalMatrix(pane); for (; it != end; ++it) { GetHorizontalBounds(&*it, &left, &right, reinterpret_cast<const Matrix34x*>(&m)); }
    if (left > right) { out->size = 0.0f; } else { right -= m.v[0][3]; left -= m.v[0][3]; out->size = right - left; out->offset = (right + left) * 0.5f; } return isVisible && out->size != 0.0f;
}
inline bool MeasureListY(Pane* pane, PlacedPane* out, util::IntrusiveList<Pane, 8>::iterator it, util::IntrusiveList<Pane, 8>::iterator end) {
    const bool isVisible = pane->visible; float top = -3.40282347e+38f, bottom = 3.40282347e+38f; const RowMatrix m = GetLocalMatrix(pane); for (; it != end; ++it) { GetVerticalBounds(&*it, &top, &bottom, reinterpret_cast<const Matrix34x*>(&m)); }
    if (top < bottom) { out->size = 0.0f; } else { top -= m.v[1][3]; bottom -= m.v[1][3]; out->size = top - bottom; out->offset = (top + bottom) * 0.5f; } return isVisible && out->size != 0.0f;
}
inline bool MeasurePlainX(Pane* pane, PlacedPane* out, bool isVisible) {
        const float width = pane->size.width, height = pane->size.height; const float x = GetOffsetX(pane, width), y = GetOffsetY(pane, height); PaneArea area; GetTransformedRect(reinterpret_cast<Rect*>(&area), pane, nullptr, width, height, x, y); out->size = area.right - area.left;
        if ((pane->origin & 0xf) == 0) { return isVisible; } { const float w = pane->size.width, dx = GetOffsetX(pane, w), h = pane->size.height, dy = GetOffsetY(pane, h); const float px = w * 0.5f + dx, py = dy - h * 0.5f; RowMatrix m = GetLocalMatrix(pane); m.v[0][3] = 0.0f; m.v[1][3] = 0.0f; m.v[2][3] = 0.0f; out->offset += TransformPoint(m, MakePoint(px, py))[0]; } return isVisible;
}
inline bool MeasurePlainY(Pane* pane, PlacedPane* out, bool isVisible) {
        const float width = pane->size.width, height = pane->size.height; const float x = GetOffsetX(pane, width), y = GetOffsetY(pane, height); PaneArea area; GetTransformedRect(reinterpret_cast<Rect*>(&area), pane, nullptr, width, height, x, y); out->size = area.top - area.bottom;
        if ((pane->origin & 0xf) == 0) { return isVisible; } { const float w = pane->size.width, dx = GetOffsetX(pane, w), h = pane->size.height, dy = GetOffsetY(pane, h); const float px = w * 0.5f + dx, py = dy - h * 0.5f; RowMatrix m = GetLocalMatrix(pane); m.v[0][3] = 0.0f; m.v[1][3] = 0.0f; m.v[2][3] = 0.0f; out->offset += TransformPoint(m, MakePoint(px, py))[1]; } return isVisible;
}
// 0x117a560 _ZN2nn4ui2d17MeasureHorizontalEPNS0_4PaneEPNS0_10PlacedPaneE
bool MeasureHorizontal(Pane* pane, PlacedPane* out) {
    if (IsAlignmentExtendMargin(pane)) { return false; }
    const AlignmentPane* parent = DynamicCast<const AlignmentPane>(pane->parent); out->pane = pane; out->size = pane->size.width; out->margin = 0.0f; out->offset = 0.0f; bool isUsed = pane->visible;
    if (Parts* parts = DynamicCast<Parts>(pane)) { isUsed = MeasureChildrenX(parts, out); }
    else if (IsAlignmentLast(pane) && pane->children.begin() != pane->children.end()) { isUsed = MeasureListX(pane, out, pane->children.begin(), pane->children.end()); }
    else if (TextBox* box = DynamicCast<TextBox>(pane)) {
        const float textWidth = GetTextWidth(box), textHeight = GetTextHeight(box); const float width = box->size.width, height = box->size.height, x = GetOffsetX(box, width), y = GetOffsetY(box, height);
        PaneArea area; GetTextRect(reinterpret_cast<Rect*>(&area), box, width, height, x, y, textWidth, textHeight); out->size = area.right - area.left; const float start = area.left - pane->translate.x; out->offset = out->size * 0.5f + start;
    } else {
        isUsed = MeasurePlainX(pane, out, isUsed);
    }
    if (isUsed) { if (IsAlignmentMarginGiven(pane)) { out->margin = GetAlignmentMargin(out->pane); } else { out->margin = parent->margin; } return true; } else { out->margin = 0.0f; return false; }
}
// 0x117b1d0 _ZN2nn4ui2d15MeasureVerticalEPNS0_4PaneEPNS0_10PlacedPaneE
bool MeasureVertical(Pane* pane, PlacedPane* out) {
    if (IsAlignmentExtendMargin(pane)) { return false; }
    const AlignmentPane* parent = DynamicCast<const AlignmentPane>(pane->parent); out->pane = pane; out->size = pane->size.height; out->margin = 0.0f; out->offset = 0.0f; bool isUsed = pane->visible;
    if (Parts* parts = DynamicCast<Parts>(pane)) { isUsed = MeasureChildrenY(parts, out); }
    else if (IsAlignmentLast(pane) && pane->children.begin() != pane->children.end()) { isUsed = MeasureListY(pane, out, pane->children.begin(), pane->children.end()); }
    else if (TextBox* box = DynamicCast<TextBox>(pane)) {
        const float textWidth = GetTextWidth(box), textHeight = GetTextHeight(box); const float width = box->size.width, height = box->size.height, x = GetOffsetX(box, width), y = GetOffsetY(box, height);
        PaneArea area; GetTextRect(reinterpret_cast<Rect*>(&area), box, width, height, x, y, textWidth, textHeight); out->size = area.top - area.bottom; const float start = area.top - pane->translate.y; out->offset = -(out->size * 0.5f - start);
    } else {
        isUsed = MeasurePlainY(pane, out, isUsed);
    }
    if (isUsed) { if (IsAlignmentMarginGiven(pane)) { out->margin = GetAlignmentMargin(out->pane); } else { out->margin = parent->margin; } return true; } else { out->margin = 0.0f; return false; }
}
} }  // namespace nn::ui2d
