// level: O3 no-exceptions
// flags: -g
// nn::ui2d::TextBox: the text. The names are guesses.
#include <string.h>
#include "sdk/base.h"
#include "sdk/ui2d.h"
namespace nn { namespace util { int PickOutCharacterFromUtf8String(char* out, const char** text); } }
namespace nn { namespace font { class DispStringBuffer { public: void Finalize(gfx::Device* device); ~DispStringBuffer(); }; } }       // 0x111a600, 0x111a570, guesses
namespace nn { namespace ui2d {
inline int GetUtf8Length(const char* text) { int count = 0; char character[4]; while (*text != 0) { util::PickOutCharacterFromUtf8String(character, &text); ++count; } return count; }
inline int GetLength(const u16* text) { int count = 0; for (; *text != 0; ++text) { ++count; } return count; }
template <class C> inline int TextBox::CopyString(const C* from, u16 offset, int count) {
    if (font == nullptr) { return 0; } if (text == nullptr) { return 0; }
    const u16 limit = GetBufferLength(); if (limit <= offset) { return 0; }
    const int room = limit - offset; const int n = room < count ? room : count;
    memcpy(static_cast<C*>(text) + offset, from, n * sizeof(C)); C* to = static_cast<C*>(text); textLength = to[0] == 0 ? 0 : n + offset; to[textLength] = 0;
    changed = true; calculated = false; return n;
}
// 0x11726f0 _ZN2nn4ui2d7TextBox9SetStringEPKtt
int TextBox::SetString(const u16* from, u16 offset) { return CopyString(from, offset, GetLength(from)); }
// 0x11727c0 _ZN2nn4ui2d7TextBox13SetStringUtf8EPKct
int TextBox::SetStringUtf8(const char* from, u16 offset) { return CopyString(from, offset, static_cast<int>(strlen(from))); }
// 0x1172880 _ZN2nn4ui2d7TextBox9SetStringEPKttt
int TextBox::SetString(const u16* from, u16 offset, u16 count) { return CopyString(from, offset, count); }
// 0x1172940 _ZN2nn4ui2d7TextBox13SetStringUtf8EPKctt
int TextBox::SetStringUtf8(const char* from, u16 offset, u16 count) { return CopyString(from, offset, count); }
// 0x1172d00 _ZN2nn4ui2d7TextBox10SetElementEif
void TextBox::SetElement(int index, float value) { if (index == 0) { lineInfo->values[0] = value; } else if (index == 1) { lineInfo->values[1] = value; } changed = true; }
// 0x1170940 _ZN2nn4ui2d7TextBox16InitializeStringEPNS_3gfx6DeviceERKNS0_11BuildArgSetERKNS1_9ResStringE
bool TextBox::InitializeString(gfx::Device* device, const BuildArgSet&, const ResString& string) {
    if (string.text == nullptr) { return false; } int count = string.length; if (count == 0) { count = GetLength(static_cast<const u16*>(string.text)); }
    if (string.bufferLength != 0) { AllocateStringBuffer(device, string.bufferLength); } else { AllocateStringBuffer(device, count); } if (text != nullptr) { SetString(static_cast<const u16*>(string.text), 0, count); } return true;
}
// 0x1170a20 _ZN2nn4ui2d7TextBox20InitializeStringUtf8EPNS_3gfx6DeviceERKNS0_11BuildArgSetERKNS1_9ResStringE
bool TextBox::InitializeStringUtf8(gfx::Device* device, const BuildArgSet&, const ResString& string) {
    if (string.text == nullptr) { return false; } int count = string.length; if (count == 0) { count = GetUtf8Length(static_cast<const char*>(string.text)); }
    if (string.bufferLength != 0) { AllocateStringBuffer(device, string.bufferLength); } else { AllocateStringBuffer(device, count); } if (text != nullptr) { SetStringUtf8(static_cast<const char*>(string.text), 0, count); } return true;
}
// 0x11710e0 _ZN2nn4ui2d7TextBox8FinalizeEPNS_3gfx6DeviceE
void TextBox::Finalize(gfx::Device* device) {
    Pane::Finalize(device); if (material != nullptr && !(material->p49 & 1)) { material->Finalize(device); if (Material* m = material) { m->V0(); Layout::FreeMemory(m); } material = nullptr; }
    FreeStringBuffer(device); if (lineOffset != nullptr) { Layout::FreeMemory(lineOffset->widths); Layout::FreeMemory(lineOffset->x); Layout::FreeMemory(lineOffset); lineOffset = nullptr; }
    if (lineInfo != nullptr) { Layout::FreeMemory(lineInfo); lineInfo = nullptr; }
}
inline void SetFlag(TextBox* t, bool d) { u8 v = t->changed; v |= d; t->changed = v; }
inline bool IsDifferent(const util::Unorm8x4& a, const util::Unorm8x4& b) { return a.v[0] != b.v[0] || a.v[1] != b.v[1] || a.v[2] != b.v[2] || a.v[3] != b.v[3]; }
// 0x1171220 _ZN2nn4ui2d7TextBox14SetVertexColorEiRKNS_4util8Unorm8x4E
void TextBox::SetVertexColor(int index, const util::Unorm8x4& color) { SetFlag(this, IsDifferent(colors[index / 2], color)); colors[index / 2] = color; }
// 0x11712e0 _ZN2nn4ui2d7TextBox21SetVertexColorElementEih
void TextBox::SetVertexColorElement(int index, u8 value) { u8& element = colors[index / 8].v[index % 4]; SetFlag(this, element != value); element = value; }
// 0x1172670 _ZN2nn4ui2d7TextBox16FreeStringBufferEPNS_3gfx6DeviceE
void TextBox::FreeStringBuffer(gfx::Device* device) {
    if (text != nullptr) {
        if (dispString != nullptr) { dispString->Finalize(device); dispString->~DispStringBuffer(); Layout::FreeMemory(dispString); dispString = nullptr; }
        Layout::FreeMemory(text); text = nullptr; textLimit = 0; textLength = 0;
    }
    if (lineInfo != nullptr && lineInfo->memory != nullptr) { Layout::FreeMemory(lineInfo->memory); lineInfo->memory = nullptr; }
}
// 0x1171200 _ZNK2nn4ui2d7TextBox14GetVertexColorEi
util::Unorm8x4 TextBox::GetVertexColor(int index) const { return colors[index / 2]; }
// 0x11712b0 _ZNK2nn4ui2d7TextBox21GetVertexColorElementEi
u8 TextBox::GetVertexColorElement(int index) const { return colors[index / 8].v[index % 4]; }
// 0x1172d40 _ZNK2nn4ui2d7TextBox10GetElementEi
float TextBox::GetElement(int index) const { if (index == 0) { return lineInfo->values[0]; } if (index == 1) { return lineInfo->values[1]; } return 0.0f; }
// 0x1170f90 _ZN2nn4ui2d7TextBox8CopyFromERKS1_PNS_3gfx6DeviceE
void TextBox::CopyFrom(const TextBox& other, gfx::Device* device) {
    CopyMembers(other, device);
    const u16 length = other.GetBufferLength();
    if (length != 0) {
        AllocateStringBuffer(device, length, other.dispString != nullptr ? reinterpret_cast<const int*>(other.dispString)[0x26] : 0);
        if (isUtf8) { SetStringUtf8(reinterpret_cast<const char* const&>(other.text), 0, other.textLength); } else { SetString(reinterpret_cast<const u16* const&>(other.text), 0, other.textLength); }
    }
    const Material* source = other.material; void* memory = Layout::AllocateMemory(sizeof(Material)); material = memory ? new (memory) Material(*source, device) : nullptr;
}
} }  // namespace nn::ui2d
