// nn::font::detail::GlyphTreeMap: the known glyphs, a red-black tree that leans to the left.
// level: O3 no-exceptions
// flags: -g
#include "sdk/font_scalable.h"
namespace nn { namespace font { namespace detail {
inline GlyphNode::GlyphNode(u32 code, u16 size, u16 face) : left(nullptr), right(nullptr) { metrics = GlyphMetrics(); key.keys.code = code; key.keys.size = size; key.keys.face = face; flags = 0; color = 1; lineKind = 0; lineIndex = 0; lockBits = 0; }
static inline bool IsRed(const GlyphNode* node) { if (node == nullptr) return false; return node->color == 1; }
static inline GlyphNode* RotateLeft(GlyphNode* h) { GlyphNode* x = h->right; h->right = x->left; x->left = h; x->color = h->color; h->color = 1; return x; }
static inline GlyphNode* RotateRight(GlyphNode* h) { GlyphNode* x = h->left; h->left = x->right; x->right = h; x->color = h->color; h->color = 1; return x; }
static inline void FlipColors(GlyphNode* h) { h->color = !h->color; h->left->color = !h->left->color; h->right->color = !h->right->color; }
static inline GlyphNode* FixUp(GlyphNode* h) { if (IsRed(h->right)) h = RotateLeft(h); if (IsRed(h->left) && IsRed(h->left->left)) h = RotateRight(h); if (IsRed(h->left) && IsRed(h->right)) FlipColors(h); return h; }
static inline GlyphNode* MoveRedLeft(GlyphNode* h) { FlipColors(h); if (IsRed(h->right->left)) { h->right = RotateRight(h->right); h = RotateLeft(h); FlipColors(h); } return h; }
static inline GlyphNode* MoveRedRight(GlyphNode* h) { FlipColors(h); if (IsRed(h->left->left)) { h = RotateRight(h); FlipColors(h); } return h; }
static inline u64 GetMin(const GlyphNode* h) { while (h->left != nullptr) h = h->left; return h->key.value; }
static inline GlyphNode* FindNode(GlyphNode* x, u64 key) { while (x != nullptr) { if (key < x->key.value) x = x->left; else if (key > x->key.value) x = x->right; else return x; } return nullptr; }
// 0x1122eb0 _ZN2nn4font6detail12GlyphTreeMapC1Ev
GlyphTreeMap::GlyphTreeMap() : root(nullptr), free(nullptr), nodes(nullptr), capacity(0) {}
// 0x1122ec0 _ZN2nn4font6detail12GlyphTreeMap10InitializeEPFPvmmS3_ES3_j
void GlyphTreeMap::Initialize(AllocateFunction allocate, void* userData, u32 newCapacity) {
    root = nullptr; capacity = newCapacity; free = static_cast<GlyphNode*>(allocate(sizeof(GlyphNode) * newCapacity, 8, userData));
    GlyphNode* p = free; LinkAll(p, newCapacity); nodes = p;
}
// 0x1122f70 _ZN2nn4font6detail12GlyphTreeMap8FinalizeEPFvPvS3_ES3_
void GlyphTreeMap::Finalize(FreeFunction freeFunction, void* userData) { freeFunction(nodes, userData); nodes = nullptr; free = nullptr; }
// 0x1122fa0 _ZNK2nn4font6detail12GlyphTreeMap4FindEjtt
GlyphNode* GlyphTreeMap::Find(u32 code, u16 size, u16 face) const { GlyphKey key; key.code = code; key.size = size; key.face = face; return FindNode(root, *reinterpret_cast<u64*>(&key)); }
// 0x1122ff0 _ZN2nn4font6detail12GlyphTreeMap6InsertEjtt
GlyphNode* GlyphTreeMap::Insert(u32 code, u16 size, u16 face) {
    GlyphNode* node = free; if (node == nullptr) return nullptr;
    free = *reinterpret_cast<GlyphNode**>(node); new (node) GlyphNode(code, size, face); root = Insert(root, node); root->color = 0; return node;
}
// 0x1123060 _ZN2nn4font6detail12GlyphTreeMap6InsertEPNS1_9GlyphNodeES4_
GlyphNode* GlyphTreeMap::Insert(GlyphNode* h, GlyphNode* node) {
    if (h == nullptr) { node->color = 1; node->left = nullptr; node->right = nullptr; return node; }
    if (node->key.value < h->key.value) h->left = Insert(h->left, node);
    else if (node->key.value > h->key.value) h->right = Insert(h->right, node);
    else if (h != node) { node->right = h->right; node->left = h->left; node->color = h->color; PushFree(h); h = node; }
    if (IsRed(h->right) && !IsRed(h->left)) h = RotateLeft(h);
    if (IsRed(h->left) && IsRed(h->left->left)) h = RotateRight(h);
    if (IsRed(h->left) && IsRed(h->right)) FlipColors(h);
    return h;
}
// 0x1123240 _ZN2nn4font6detail12GlyphTreeMap5EraseEjtt
void GlyphTreeMap::Erase(u32 code, u16 size, u16 face) { GlyphKey key; key.code = code; key.size = size; key.face = face; root = Erase(root, *reinterpret_cast<u64*>(&key)); if (root != nullptr) root->color = 0; }
// 0x1123290 _ZN2nn4font6detail12GlyphTreeMap5EraseEPNS1_9GlyphNodeEm
GlyphNode* GlyphTreeMap::Erase(GlyphNode* h, u64 key) {
    if (key < h->key.value) { if (!IsRed(h->left) && !IsRed(h->left->left)) h = MoveRedLeft(h); h->left = Erase(h->left, key); }
    else {
        if (IsRed(h->left)) h = RotateRight(h);
        if (key == h->key.value && h->right == nullptr) { PushFree(h); return nullptr; }
        if (!IsRed(h->right) && !IsRed(h->right->left)) h = MoveRedRight(h);
        if (key == h->key.value) { GlyphNode* x = FindNode(h->right, GetMin(h->right)); x->right = EraseMin(h->right); x->left = h->left; x->color = h->color; PushFree(h); h = x; }
        else h->right = Erase(h->right, key);
    }
    return FixUp(h);
}
// 0x11236f0 _ZN2nn4font6detail12GlyphTreeMap8EraseMinEPNS1_9GlyphNodeE
GlyphNode* GlyphTreeMap::EraseMin(GlyphNode* h) {
    if (h->left == nullptr) return nullptr;
    if (!IsRed(h->left) && !IsRed(h->left->left)) h = MoveRedLeft(h);
    h->left = EraseMin(h->left); return FixUp(h);
}
// 0x1123940 _ZN2nn4font6detail12GlyphTreeMap5ResetEv
void GlyphTreeMap::Reset() {
    root = nullptr; GlyphNode* p = nodes; free = p; LinkAll(p, capacity); nodes = p;
}
// 0x11239c0 _ZN2nn4font6detail12GlyphTreeMap43UpdateFlagsForCompleteTextureCacheRecursiveEPNS1_9GlyphNodeE
void GlyphTreeMap::UpdateFlagsForCompleteTextureCacheRecursive(GlyphNode* node) {
    node->wasUsed = node->IsKept(); node->isUsed = 0; node->isNew = 0; node->isDrawn = 0; node->isErased = 0; node->unused = 0;
    if (node->left != nullptr) UpdateFlagsForCompleteTextureCacheRecursive(node->left);
    if (node->right != nullptr) UpdateFlagsForCompleteTextureCacheRecursive(node->right);
}
// 0x1123a10 _ZN2nn4font6detail12GlyphTreeMap23ClearLockGroupRecursiveEPNS1_9GlyphNodeEj
void GlyphTreeMap::ClearLockGroupRecursive(GlyphNode* node, u32 mask) {
    node->lockBits &= ~mask;
    if (node->left != nullptr) ClearLockGroupRecursive(node->left, mask);
    if (node->right != nullptr) ClearLockGroupRecursive(node->right, mask);
}
} } }
