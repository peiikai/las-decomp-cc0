// Shared by the statically linked NintendoWare libraries (SDK 8.2.0). They were built apart from the game: clang 7.0.0, -O3, no profile
// counts, no link-time optimisation, and their globals are visible, so they are reached through the import table.
// Names are the ones of the public API where the function's purpose shows it; members after comments with offsets are guesses.
#pragma once
#pragma GCC visibility push(default)
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long u64;
typedef signed char s8; typedef short s16; typedef int s32; typedef long s64;
typedef unsigned long size_t;
// The checks of the debug build leave an empty statement; a destructor with one still stores its table.
#define NN_SDK_ASSERT(...) static_cast<void>(0)
#ifndef _LIBCPP_NEW                                                        // a file that needs the standard library includes it first
inline void* operator new(size_t, void* p) noexcept { return p; }
#endif
extern "C" { void* memset(void*, int, size_t); void* memcpy(void*, const void*, size_t); int strcmp(const char*, const char*); size_t strlen(const char*);
             int memcmp(const void*, const void*, size_t); int strncmp(const char*, const char*, size_t); float fmodf(float, float);
             void qsort(void*, size_t, size_t, int (*)(const void*, const void*)); }

namespace nn {
namespace util {
int SNPrintf(char* out, size_t size, const char* format, ...);

// Copies at most count - 1 characters and the zero; returns the length of the source.
template <class T> inline int Strlcpy(T* out, const T* source, int count) {
    const T* p = source; int length = 0;
    if (count > 0) {
        while (--count != 0 && *p) { *out++ = *p++; ++length; }
        *out = 0;
    }
    while (*p != 0) { ++p; ++length; } return length;
}
struct RelocationTable { void Relocate(); void Unrelocate(); };
template <typename T> constexpr T AlignUp(T value, size_t alignment) { return static_cast<T>((value + alignment - 1) & ~static_cast<T>(alignment - 1)); }
struct KeyView {                                                        // string_view
    KeyView(const char* s) : data(s), length(s != nullptr ? strlen(s) : 0) {} KeyView(const char* s, size_t n) : data(s), length(n) {}
    static int CompareData(const char* a, const char* b, size_t n) { if (n == 0) { return 0; } return memcmp(a, b, n); }
    int Compare(const KeyView& o) const { int r = CompareData(data, o.data, o.length < length ? o.length : length); if (r != 0) { return r; } if (length > o.length) { return 1; } if (length < o.length) { return -1; } return 0; }
    friend bool operator==(const KeyView& a, const KeyView& b) { return a.Compare(b) == 0; }
    const char* data; size_t length;
};
struct BinString { const char* GetData() const { return data; } KeyView GetView() const { return KeyView(data, length); } u16 length; char data[2]; };
struct ResDic {                                                            // names to numbers: a tree over single bits of the names, counted from the end; the root comes first
    struct Node { int bit; u16 child[2]; const BinString* key; }; enum { Npos = -1 };
    static size_t GetBit(const char* key, size_t length, int bit) { size_t i = bit >> 3; if (i < length) { return key[length - 1 - i] >> (bit & 7) & 1; } return 0; }      // has to be 64 bits wide
    const Node* Find(const char* key, size_t length) const { const Node* parent = &nodes[0]; const Node* child = &nodes[parent->child[0]]; while (parent->bit < child->bit) { parent = child; child = &nodes[child->child[GetBit(key, length, child->bit)]]; } return child; }
    bool Get(int* index, const KeyView& key) const { const Node* node = Find(key.data, key.length); if (!(node->key->GetView() == key)) { return false; } *index = static_cast<int>(node - &nodes[1]); return true; }
    __attribute__((always_inline)) static int FindIndex(const ResDic* dic, const char* name) { int index; if (dic != nullptr && dic->Get(&index, name)) { return index; } return Npos; }
    __attribute__((always_inline)) int IndexOf(const char* name) const { int index; if (Get(&index, name)) { return index; } return Npos; }        // as FindIndex, for a dictionary that is always there
    const char* GetKey(int i) const { return nodes[i + 1].key->GetData(); }
    u32 signature; int count; Node nodes[1];                               // 0, 4, 8
};
struct BinaryBlockHeader { size_t GetBlockSize() const; const BinaryBlockHeader* GetNextBlock() const; };
struct BinaryFileHeader { bool IsRelocated() const; bool IsEndianReverse() const; RelocationTable* GetRelocationTable(); BinaryBlockHeader* GetFirstBlock(); const BinaryBlockHeader* GetFirstBlock() const; size_t GetAlignment() const; bool IsSignatureValid(s64 signature) const; bool IsAlignmentValid() const; };       // the fields come in BinaryFileHeaderData: other files count from the start
struct BinaryFileHeaderData : BinaryFileHeader { s64 signature; u8 micro, minor; u16 major, byteOrder; u8 alignmentShift, addressSize; u32 fileName; u16 flag, firstBlock; };       // 0, 8, 9, 0xa, 0x16
void ReferSymbol(const void* symbol);

struct IntrusiveListNode {
    IntrusiveListNode* prev;    // 0
    IntrusiveListNode* next;    // 8
    IntrusiveListNode() { prev = this; next = this; }
    void LinkPrev(IntrusiveListNode* node) {
        IntrusiveListNode* last = node->prev;
        node->prev = prev;
        last->next = this;
        prev->next = node;
        prev = last;
    }
    void UnlinkPrev(IntrusiveListNode* node) {
        IntrusiveListNode* last = node->prev;
        prev->next = node;
        node->prev = prev;
        last->next = this;
        prev = last;
    }
    void Unlink() { UnlinkPrev(next); }
};
// A list whose elements hold their node at a fixed offset.
template <class T, int Offset> struct IntrusiveList {
    IntrusiveListNode root;
    struct iterator {
        IntrusiveListNode* node;
        T& operator*() const { return *ToItem(node); }
        T* operator->() const { return ToItem(node); }
        iterator& operator++() { node = node->next; return *this; }
        iterator operator++(int) { iterator it = *this; node = node->next; return it; }
        // Elements are compared, not nodes: it shows in the operand order. Without an offset both are the same.
        bool operator==(const iterator& o) const { return Offset ? &**this == &*o : node == o.node; }
        bool operator!=(const iterator& o) const { return Offset ? &**this != &*o : node != o.node; }
    };
    static T* ToItem(IntrusiveListNode* n) { return reinterpret_cast<T*>(reinterpret_cast<char*>(n) - Offset); }
    static IntrusiveListNode* ToNode(T& t) { return reinterpret_cast<IntrusiveListNode*>(reinterpret_cast<char*>(&t) + Offset); }
    static iterator at(IntrusiveListNode* n) { return iterator{n}; }
    iterator begin() const { return at(root.next); }
    iterator end() const { return at(const_cast<IntrusiveListNode*>(&root)); }
    bool empty() const { return root.next == &root; }
    int size() const { int count = 0; for (auto it = begin(); it != end(); ++it) ++count; return count; }
    iterator iterator_to(T& t) const { return at(ToNode(t)); }
    void push_back(T& t) { root.LinkPrev(ToNode(t)); }
    void insert(iterator it, T& t) { it.node->LinkPrev(ToNode(t)); }
    void erase(iterator it) { if (it.node != &root) it.node->Unlink(); }
    void pop_front() { root.next->Unlink(); }
    void clear() { while (!empty()) root.next->Unlink(); }
};
namespace detail {
struct SinCosSample { float cos, sin, cosStep, sinStep; };
extern const SinCosSample SinCosSampleTable[256]; extern const u32 AngleIndexHalfRound; extern const float FloatDegree180; extern const float FloatPi;
}
struct Float2 { float x, y; };
struct Float3 { float x, y, z; };
struct Float4 { float x, y, z, w; };
struct Unorm8x4 { u8 v[4]; };
}

namespace font { namespace detail {
struct RuntimeTypeInfo {
    const RuntimeTypeInfo* parent;
    explicit RuntimeTypeInfo(const RuntimeTypeInfo* p) : parent(p) {}
    bool IsDerivedFrom(const RuntimeTypeInfo* type) const {
        for (const RuntimeTypeInfo* self = this; self; self = self->parent) if (self == type) return true;
        return false;
    }
};
} }
}
// ui2d_Types.cpp sets this to have the virtual functions written out there.
#ifndef NN_RUNTIME_TYPEINFO_KEEP
#define NN_RUNTIME_TYPEINFO_KEEP
#endif
#define NN_RUNTIME_TYPEINFO_ROOT_STATIC() \
    static const ::nn::font::detail::RuntimeTypeInfo* GetRuntimeTypeInfoStatic() { static const ::nn::font::detail::RuntimeTypeInfo s_Info(nullptr); return &s_Info; }
#define NN_RUNTIME_TYPEINFO_ROOT() NN_RUNTIME_TYPEINFO_ROOT_STATIC() \
    NN_RUNTIME_TYPEINFO_KEEP virtual const ::nn::font::detail::RuntimeTypeInfo* GetRuntimeTypeInfo() const { return GetRuntimeTypeInfoStatic(); }
#define NN_RUNTIME_TYPEINFO(Base) \
    static const ::nn::font::detail::RuntimeTypeInfo* GetRuntimeTypeInfoStatic() { static const ::nn::font::detail::RuntimeTypeInfo s_Info(Base::GetRuntimeTypeInfoStatic()); return &s_Info; } \
    NN_RUNTIME_TYPEINFO_KEEP virtual const ::nn::font::detail::RuntimeTypeInfo* GetRuntimeTypeInfo() const { return GetRuntimeTypeInfoStatic(); }
namespace nn { namespace font {
template <class To, class From> To* DynamicCast(From* p) {
    const detail::RuntimeTypeInfo* type = To::GetRuntimeTypeInfoStatic();
    if (p && p->GetRuntimeTypeInfo()->IsDerivedFrom(type)) return static_cast<To*>(p);
    return nullptr;
}
} }
#define UNKNOWN(from, to) char unknown_##from[to - 0x##from]
