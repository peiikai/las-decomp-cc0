// level: O3 no-exceptions
// flags: -g
// nn::ui2d::TextBox: the characters that move one by one, and the constants for the text. Offsets are certain, names are guesses.
#include <math.h>
#include <float.h>
#include "sdk/font_text.h"
#include "sdk/ui2d_Material.h"
namespace nn { namespace util { int PickOutCharacterFromUtf8String(char* out, const char** text); int ConvertCharacterUtf8ToUtf32(u32* out, const char* text); } }
namespace nn { namespace ui2d {
struct CurveKeyHermite { float frame, value, slope; };
struct ResFloatCurve { const CurveKeyHermite* GetKeys() const { return reinterpret_cast<const CurveKeyHermite*>(reinterpret_cast<const u8*>(this) + offset); } u32 p0; u16 count; u32 offset; };
float GetHermiteValue(const CurveKeyHermite* keys, int count, float frame);
inline void SinCosDegree(float* sin, float* cos, float degrees) {
    const u32 angle = static_cast<u32>(static_cast<s64>(degrees * (static_cast<float>(util::detail::AngleIndexHalfRound) / util::detail::FloatDegree180)));
    const util::detail::SinCosSample* sample = &util::detail::SinCosSampleTable[angle >> 24]; const float rate = static_cast<float>(angle & 0xffffff) / 16777216.0f;
    *sin = sample->sin + sample->sinStep * rate; *cos = sample->cos + sample->cosStep * rate;
}
struct TransformElements { float scale[2], cos[3], sin[3], translate[3]; u8 color0[4], color1[4]; };
// 0x1172d70 _ZNK2nn4ui2d7TextBox27CalculateCharacterTransformEPNS_4font13CharTransformEf
void TextBox::CalculateCharacterTransform(font::CharTransform* transform, float time) const {
    TransformElements* out = reinterpret_cast<TransformElements*>(transform);
    for (int i = 0, n = lineInfo->curveCount; i < n; ++i) {
        const ResFloatCurve* curve = lineInfo->curves[i].keys; const int target = lineInfo->curves[i].target; const CurveKeyHermite* keys = curve->GetKeys(); float frame = time;
        if (lineInfo->loopKind == 1 && curve->count >= 2) {
            const float first = keys[0].frame, last = keys[curve->count - 1].frame;
            if (last < time) { frame = first + fmodf(time - first, last - first); } else if (time < first) { frame = last - fmodf(first - time, last - first); }
        }
        float value = GetHermiteValue(keys, curve->count, frame);
        if (target <= 2) { if (target == 1) { value = -value; } const u64 k = static_cast<u64>(static_cast<u32>(target)) + 8; reinterpret_cast<float*>(transform)[k] = value; }
        else if (target <= 5) { float* e = reinterpret_cast<float*>(transform) + static_cast<u32>(target - 3); if (target != 4) { value = -value; } SinCosDegree(&(e + 5)[0], &(e + 2)[0], value); }
        else if (target <= 9) { (reinterpret_cast<u8*>(transform) + static_cast<u32>(target - 6))[0x2c] = static_cast<u8>(static_cast<int>(value)); }
        else if (target <= 13) { (reinterpret_cast<u8*>(transform) + static_cast<u32>(target - 10))[0x30] = static_cast<u8>(static_cast<int>(value)); }
        else { reinterpret_cast<float*>(transform)[static_cast<u32>(target - 14)] = value; }
    }
}
template <class Char> struct CharacterFinder : font::TagProcessorBase<Char> { virtual const Char* Find(bool* isPrinted, const Char* text) const; };      // the slot at 0x70 of every handler of tags
static inline u32 ReadCharacter(const char** text) { char bytes[4] = {}; util::PickOutCharacterFromUtf8String(bytes, text); u32 code = 0; util::ConvertCharacterUtf8ToUtf32(&code, bytes); return code; }
inline u32 GetCode(const char* text) { return ReadCharacter(&text); }
inline u32 GetCode(const u16* text) { return *text; }
inline const u16* FindCharacter(u32* code, const u16* current, const TextBox* box, const font::TagProcessorBase<u16>* processor) {
    for (;;) {
        bool isPrinted; const u16* next = static_cast<const CharacterFinder<u16>*>(processor)->Find(&isPrinted, current); if (isPrinted) { *code = GetCode(current); return next; }
        const bool isMoved = next > current; current = next; if (!isMoved || static_cast<const u16*>(box->text) + box->textLength < current) { return nullptr; }
    }
}
inline const char* FindCharacter(u32* code, const char* current, const TextBox* box, const font::TagProcessorBase<char>* processor) {
    bool isInside;
    do {
        bool isPrinted; const char* next = static_cast<const CharacterFinder<char>*>(processor)->Find(&isPrinted, current); if (isPrinted) { *code = GetCode(current); return next; }
        const char* end = static_cast<const char*>(box->text) + box->textLength; isInside = next > current & end >= next; current = next;
    } while (isInside);
    return nullptr;
}
template <class Char> float TextBox::CalculateCharacterScale(float* width, font::TagProcessorBase<Char>* processor) const {
    const u32 count = dispString->charCount; *width = 0.0f;
    if (isOriginCentered && isSpaceInserted) {
        const font::Font* f = static_cast<const font::Font*>(font); const float fontWidth = fontSize.width; const Char* current = static_cast<const Char*>(text); const float scale = fontWidth / f->GetWidth();
        for (u32 i = 0; i < count; ++i) {
            u32 code; const Char* next = FindCharacter(&code, current, this, processor); if (next == nullptr) { break; }
            const float w = static_cast<const font::Font*>(font)->GetCharWidth(code); *width += scale * (charSpace + w); current = next;
        }
        if (size.width == 0.0f) { return 0.0f; } return lineInfo->values[1] / size.width;
    }
    if (isOriginCentered && isWidthFixed) { return lineInfo->fixedWidth; }
    if (!isSplitByWidth) { const u32 n = count - 1; if (n == 0) { return 0.0f; } return lineInfo->values[1] / n; }
    const Char* current = static_cast<const Char*>(text);
    for (u32 i = 0; i < count; ++i) {
        u32 code; const Char* next = FindCharacter(&code, current, this, processor); if (next == nullptr) { break; }
        if (isOriginCentered) { const float w = static_cast<const font::Font*>(font)->GetCharWidth(code); *width += charSpace + w; } else if (i != 0) { const float w = static_cast<const font::Font*>(font)->GetCharWidth(code); *width += charSpace + w; } current = next;
    }
    if (*width == 0.0f) { return 0.0f; } return lineInfo->values[1] / *width;
}
// 0x1172fa0 _ZNK2nn4ui2d7TextBox23CalculateCharacterScaleIcEEfPfPNS_4font16TagProcessorBaseIT_EE
template float TextBox::CalculateCharacterScale<char>(float* width, font::TagProcessorBase<char>* processor) const;
// 0x1173200 _ZNK2nn4ui2d7TextBox23CalculateCharacterScaleItEEfPfPNS_4font16TagProcessorBaseIT_EE
template float TextBox::CalculateCharacterScale<u16>(float* width, font::TagProcessorBase<u16>* processor) const;
template <class Char> void TextBox::UpdateCharacterTransforms(font::TagProcessorBase<Char>* processor) {
    const u32 count = dispString->charCount; if (count == 0) { return; }
    float width; const float scale = CalculateCharacterScale(&width, processor); float position = lineInfo->values[0];
    if (isOriginCentered && isSpaceInserted) {
        const float w = width; switch (lineInfo->fixedAlignment) { case 1: position += (lineInfo->values[1] - scale * w) * 0.5f; break; case 2: position = position + lineInfo->values[1] - scale * w; break; }
    } else if (isOriginCentered && isWidthFixed) {
        const u32 n = dispString->charCount;
        switch (lineInfo->fixedAlignment) { case 1: position += (lineInfo->values[1] - lineInfo->fixedWidth * n) * 0.5f; break; case 2: position = position + lineInfo->values[1] - lineInfo->fixedWidth * n; break; }
    }
    const Char* current = static_cast<const Char*>(text);
    for (u32 i = 0; i < count; ++i) {
        float charWidth;
        if (isOriginCentered && isSpaceInserted) {
            u32 code; const Char* next = FindCharacter(&code, current, this, processor); if (next == nullptr) { break; }
            const float fontScale = fontSize.width / static_cast<const font::Font*>(font)->GetWidth(); const float w = static_cast<const font::Font*>(font)->GetCharWidth(code); charWidth = fontScale * (charSpace + w); position += scale * charWidth * 0.5f; current = next;
        } else if (isOriginCentered && isWidthFixed) {
            position += scale * 0.5f; charWidth = 0.0f;
        } else if (isSplitByWidth) {
            u32 code; const Char* next = FindCharacter(&code, current, this, processor); if (next == nullptr) { break; }
            const float w = static_cast<const font::Font*>(font)->GetCharWidth(code); charWidth = charSpace + w; if (isOriginCentered) { position += scale * charWidth * 0.5f; } else if (i != 0) { position += scale * charWidth; } current = next;
        } else {
            position = lineInfo->values[0] + scale * i; charWidth = 0.0f;
        }
        CalculateCharacterTransform(&static_cast<font::CharTransform*>(lineInfo->memory)[i], position);
        if (isOriginCentered && isSpaceInserted) { position += scale * charWidth * 0.5f; }
        else if (isOriginCentered && isWidthFixed) { position += scale * 0.5f; }
        else if (isOriginCentered && isSplitByWidth) { position += scale * charWidth * 0.5f; }
    }
}
// 0x1171d00 _ZN2nn4ui2d7TextBox25UpdateCharacterTransformsIcEEvPNS_4font16TagProcessorBaseIT_EE
template void TextBox::UpdateCharacterTransforms<char>(font::TagProcessorBase<char>* processor);
// OPEN 0x1172080 _ZN2nn4ui2d7TextBox25UpdateCharacterTransformsItEEvPNS_4font16TagProcessorBaseIT_EE: 62 lines; x21/x22 and the two stack slots of isPrinted are swapped (the version for char matches from the same text)
template void TextBox::UpdateCharacterTransforms<u16>(font::TagProcessorBase<u16>* processor);
inline Material::Color GetColor(const Material* m, int i) {
    if (m->p49 & 8 << i) { return m->colors[i]; }
    const u8* c = reinterpret_cast<const u8*>(&m->colors) + i * 4; Material::Color color; color.x = c[0] * (1.0f / 255.0f); color.y = c[1] * (1.0f / 255.0f); color.z = c[2] * (1.0f / 255.0f); color.w = c[3] * (1.0f / 255.0f); return color;
}
inline void SetInterpolation(font::Interpolation* to, const Material::Color& black, const Material::Color& white, const Pane& pane) { to->black.x = black.x; to->black.y = black.y; to->black.z = black.z; to->unused = 0.0f; to->white.x = white.x; to->white.y = white.y; to->white.z = white.z; to->whiteAlpha = white.w; to->alpha = pane.globalAlpha; }
// 0x1171640 _ZNK2nn4ui2d7TextBox14SetUpConstantsEPv
void TextBox::SetUpConstants(void* p) const {
    font::DispStringBuffer::ConstantBufferContent* content = static_cast<font::DispStringBuffer::ConstantBufferContent*>(p);
    if (isBorderInvisible) { content->flags |= 1; }
    const Material::Color white = GetColor(material, 1), black = GetColor(material, 0);
    SetInterpolation(&content->text, black, white, *this);
    if (material->GetBits().fontShadow) {
        const FontShadowParameter* p = MaterialPieces::Get<FontShadowParameter, MaterialPieces::FontShadow>(material); const float scale = 1.0f / 255.0f;
        const u8 ub0 = p->black[0]; const u8 ub1 = p->black[1]; const u8 ub2 = p->black[2]; content->shadowText.black.x = ub0 * scale; content->shadowText.black.y = ub1 * scale; content->shadowText.black.z = ub2 * scale; content->shadowText.unused = 0.0f; const u8 uw0 = p->white[0]; const u8 uw1 = p->white[1]; const u8 uw2 = p->white[2]; const u8 uw3 = p->white[3]; content->shadowText.white.x = uw0 * scale; content->shadowText.white.y = uw1 * scale; content->shadowText.white.z = uw2 * scale; content->shadowText.whiteAlpha = uw3 * scale; content->shadowText.alpha = globalAlpha;
    } else {
        const u8 alpha = globalAlpha; content->shadowText.black.x = 0.0f; content->shadowText.black.y = 0.0f; content->shadowText.black.z = 0.0f; content->shadowText.unused = 0.0f; content->shadowText.white.x = 1.0f; content->shadowText.white.y = 1.0f; content->shadowText.white.z = 1.0f; content->shadowText.whiteAlpha = 1.0f; content->shadowText.alpha = alpha;
    }
    if (isAnimatedByCharacter) { content->transforms = static_cast<const font::CharTransform*>(lineInfo->memory); content->center = lineInfo->origin; content->centerOffset = lineInfo->centerOffset; }
}
// 0x1171b00 _ZN2nn4ui2d7TextBox9CalculateERNS0_8DrawInfoERNS0_16CalculateContextEb
void TextBox::Calculate(DrawInfo& info, CalculateContext& context, bool force) {
    Pane::Calculate(info, context, force);
    if (textLength == 0 || font == nullptr || material == nullptr) { calculated = 0; return; }
    if (SkipIfHidden()) { return; }
    dispString->SetGpuBuffer(reinterpret_cast<font::GpuBuffer*>(info.vertices)); material->SetUpBlend(info);
    if (!changed) { BuildConstantBuffer(info); return; }
    changed = 0;
    if (isUtf8) {
        font::TextWriter<char> writer; writer.isCeilingCentered = isCenterCeiling; SetUpWriter(&writer); writer.buffer = dispString; writer.StartPrint();
        if (lineOffset != nullptr) { writer.Print(static_cast<const char*>(text), textLength, 16, static_cast<const float*>(lineOffset->widths), static_cast<const float*>(lineOffset->x)); } else { writer.Print(static_cast<const char*>(text), textLength); }
        writer.EndPrint(); if (isAnimatedByCharacter) { UpdateCharacterTransforms(writer.processor); }
    } else {
        font::TextWriter<u16> writer; writer.isCeilingCentered = isCenterCeiling; SetUpWriter(&writer); writer.buffer = dispString; writer.StartPrint();
        if (lineOffset != nullptr) { writer.Print(static_cast<const u16*>(text), textLength, 16, static_cast<const float*>(lineOffset->widths), static_cast<const float*>(lineOffset->x)); } else { writer.Print(static_cast<const u16*>(text), textLength); }
        writer.EndPrint(); if (isAnimatedByCharacter) { UpdateCharacterTransforms(writer.processor); }
    }
    BuildConstantBuffer(info);
}
inline util::Float2 GetTextOffset(const TextBox* box) {
    float x = 0.0f, y = 0.0f;
    switch (box->textOrigin.x) { case 0: x = box->size.width * 0.5f; break; case 2: x = box->size.width; break; default: x = 0.0f; break; }
    if (box->isOriginCentered) { y = box->size.height * 0.5f; } else { switch (box->textOrigin.y) { case 0: y = box->size.height * 0.5f; break; case 2: y = box->size.height; break; default: y = 0.0f; break; } }
    const util::Float2 at = {x, y}; return at;
}
void GetViewMatrix(Matrix34x* matrix, const DrawInfo& info);               // 0x1174b90
inline void Translate(Matrix34x* m, float x, float y) {
    Matrix34x::Row a = m->m[0], b = m->m[1], c = m->m[2]; const float wa = x * a.x + y * a.y; a.y = -a.y; a.w = a.w + wa; const float wb = x * b.x + y * b.y; b.y = -b.y; b.w = b.w + wb; const float wc = x * c.x + y * c.y; c.y = -c.y; c.w = c.w + wc; m->m[0] = a; m->m[1] = b; m->m[2] = c;
}
// 0x1171840 _ZN2nn4ui2d7TextBox19BuildConstantBufferERNS0_8DrawInfoE
void TextBox::BuildConstantBuffer(DrawInfo& info) {
    font::DispStringBuffer::ConstantBufferContent content; Matrix34x view;
    if (HasExtension(0x11)) { GetViewMatrix(&view, info); } else { view = globalMatrix; }
    util::Float2 at = GetVtxPos(); util::Float2 offset = {0.0f, 0.0f}; if (lineOffset == nullptr) { offset = GetTextOffset(this); }
    Translate(&view, at.x + offset.x, at.y - offset.y);
    Matrix34x model; model.m[0] = Matrix34x::Row{1.0f, 0.0f, 0.0f, 0.0f}; model.m[1] = Matrix34x::Row{0.0f, 1.0f, 0.0f, 0.0f}; model.m[2] = Matrix34x::Row{0.0f, 0.0f, 1.0f, 0.0f};
    content.view = reinterpret_cast<const util::MatrixT4x3fType*>(&view); content.model = reinterpret_cast<const util::MatrixT4x3fType*>(&model);
    font::ShadowParam shadow;
    if (isShadowUsed) {
        shadow.color0 = reinterpret_cast<const font::Color4u8&>(shadowColors[0]); shadow.color1 = reinterpret_cast<const font::Color4u8&>(shadowColors[1]); reinterpret_cast<util::Float2&>(shadow.x) = reinterpret_cast<const util::Float2&>(shadowOffset); reinterpret_cast<util::Float2&>(shadow.scaleX) = reinterpret_cast<const util::Float2&>(shadowScale);
        shadow.italic = shadowItalicRatio * fontSize.width; content.shadow = &shadow;
    }
    SetUpConstants(&content);
    const Matrix44x* projection = &info.projection; Matrix44x own;
    if (HasExtension(0x11)) { GetProjection(&own); projection = &own; if (IsWaitingForTarget()) { content.text.alpha = 255; } }
    if (isOriginCentered) { dispString->BuildConstantBuffer(*reinterpret_cast<const util::MatrixT4x4fType*>(projection), &content, isRightToLeft, true); } else { dispString->BuildConstantBuffer(*reinterpret_cast<const util::MatrixT4x4fType*>(projection), &content, isRightToLeft, false); }
}
template <class Char> __attribute__((always_inline)) inline void PrepareWriter(const TextBox* box, font::TextWriter<Char>* writer) {
    writer->isCeilingCentered = box->isCenterCeiling; writer->SetCursor(0.0f, 0.0f); writer->italicRatio = box->italicRatio; writer->isLineHeightIncluded = box->isLineHeightIncluded; writer->font = static_cast<const font::Font*>(box->font);
    if (box->font != nullptr) { writer->SetFontSize(box->fontSize.width, box->fontSize.height); writer->lineSpace = box->lineSpace; writer->charSpace = box->charSpace; if (box->isWidthLimited) { writer->widthLimit = box->size.width; } else { writer->widthLimit = FLT_MAX; } }
    if (box->tagProcessor != nullptr) { writer->processor = static_cast<font::TagProcessorBase<Char>*>(box->tagProcessor); }
}
template <class Char> __attribute__((always_inline)) inline Size CalculateTextSize(const TextBox* box, font::Rectangle* rect) {
    font::TextWriter<Char> writer; PrepareWriter(box, &writer); writer.CalculateStringRect(rect, static_cast<const Char*>(box->text), box->textLength);
    const Size size = {rect->GetWidth(), rect->GetHeight()}; return size;
}
inline float Half(const TextBox* box, float value) { value *= 0.5f; return box->isCenterCeiling ? __builtin_ceilf(value) : value; }
// OPEN 0x1171340 _ZNK2nn4ui2d7TextBox15GetTextDrawRectEv: 31 lines; the game reads the byte 0x116 again before the second x switch, and its two fcsel are "ne"
TextBox::DrawRect TextBox::GetTextDrawRect() const {
    if (font == nullptr) { return DrawRect(0.0f, 0.0f, 0.0f, 0.0f); }
    font::Rectangle rect(0.0f, 0.0f, 0.0f, 0.0f); float width, height; if (isUtf8) { font::TextWriter<char> writer; PrepareWriter(this, &writer); writer.CalculateStringRect(&rect, static_cast<const char*>(text), textLength); width = rect.GetWidth(); height = rect.GetHeight(); } else { font::TextWriter<u16> writer; PrepareWriter(this, &writer); writer.CalculateStringRect(&rect, static_cast<const u16*>(text), textLength); width = rect.GetWidth(); height = rect.GetHeight(); }
    const util::Float2 at = GetVtxPos(); float ay = 0.0f, ax = 0.0f, by = 0.0f, bx = 0.0f; if (lineOffset == nullptr) { switch (textOrigin.x) { case 0: ax = size.width * 0.5f; break; case 2: ax = size.width; break; default:  break; } if (isOriginCentered) { ay = size.height * 0.5f; } else { switch (textOrigin.y) { case 0: ay = size.height * 0.5f; break; case 2: ay = size.height; break; default:  break; } } switch (textOrigin.x) { case 0: bx = Half(this, width); break; case 2: bx = width; break; default:  break; } if (isOriginCentered) { by = Half(this, height); } else { switch (textOrigin.y) { case 0: by = Half(this, height); break; case 2: by = height; break; default:  break; } } } const float left = at.x + (ax - bx), top = at.y - (ay - by); return DrawRect(left, top, width + left, top - height);
}
struct DefaultTransform : font::CharTransform { DefaultTransform() { for (int i = 0; i < 2; ++i) { (&scaleX)[i] = 1.0f; } for (int i = 0; i < 3; ++i) { (&cosX)[i] = 1.0f; (&sinX)[i] = 0.0f; (&x)[i] = 0.0f; } for (int i = 0; i < 4; ++i) { color0.v[i] = 255; } for (int i = 0; i < 4; ++i) { color1.v[i] = 255; } } };
// 0x11724a0 _ZN2nn4ui2d7TextBox20AllocateStringBufferEPNS_3gfx6DeviceEtt
void TextBox::AllocateStringBuffer(gfx::Device* device, u16 length, u16 drawnLength) {
    if (length == 0 || drawnLength == 0) { return; }
    if (length < textLimit && dispString != nullptr && drawnLength <= dispString->charCountMax) { return; }
    const int limit = length + 1; FreeStringBuffer(device);
    font::DispStringBuffer::InitializeArg arg = {}; arg.charCountMax = drawnLength;
    const size_t bufferSize = font::DispStringBuffer::GetDrawBufferSize(arg) + sizeof(font::DispStringBuffer); void* newText = Layout::AllocateMemory((isUtf8 ? 4ul : 2ul) * limit); void* memory = Layout::AllocateMemory(bufferSize);
    if (lineInfo != nullptr) { lineInfo->memory = Layout::NewArray<DefaultTransform>(drawnLength); }
    if (newText != nullptr && memory != nullptr && (lineInfo == nullptr || lineInfo->memory != nullptr)) {
        text = newText; textLimit = limit; dispString = new (memory) font::DispStringBuffer();
        font::DispStringBuffer::InitializeArg own; own.memory = static_cast<u8*>(memory) + sizeof(font::DispStringBuffer); own.buffer = nullptr; own.charCountMax = drawnLength; own.isShadowEnabled = isShadowUsed; own.isDoubleDrawEnabled = isBorderDrawnTwice; own.isTransformEnabled = isAnimatedByCharacter; own.isShadowAlphaEnabled = isShadowAlphaAutomatic;
        dispString->Initialize(reinterpret_cast<gfx::detail::Device*>(device), own);
    } else {
        if (newText != nullptr) { Layout::FreeMemory(newText); } if (memory != nullptr) { Layout::FreeMemory(memory); } if (lineInfo != nullptr && lineInfo->memory != nullptr) { Layout::FreeMemory(lineInfo->memory); lineInfo->memory = nullptr; }
    }
}
struct SearchResult { SearchResult() : string() {} TextBox::ResString string; int searchedLength; };
class TextSearcher { public: virtual ~TextSearcher(); virtual void Search(SearchResult* out, const char* id, Layout* layout, TextBox* box, const char* name) = 0; virtual void SearchUtf8(SearchResult* out, const char* id, Layout* layout, TextBox* box, const char* name) = 0; };
namespace vg { size_t GetAlignedSize(gfx::Device* device, int access, size_t size); }        // 0x1174910
// 0x1170750 _ZN2nn4ui2d7TextBox11BuildStringEPNS0_11BuildResultEPNS_3gfx6DeviceERKNS0_11BuildArgSetERKNS1_9StringArgE
void TextBox::BuildString(BuildResult* result, gfx::Device* device, const BuildArgSet& args, const StringArg& string) {
    bool isDone = false;
    if (TextSearcher* searcher = static_cast<TextSearcher*>(args.textures)) {
        if (args.c9) {
            SearchResult found; found.searchedLength = -1; if (string.flags & 2) { found.searchedLength = string.bufferLength; }
            searcher->SearchUtf8(&found, textId, args.layout, this, string.name); isDone = InitializeStringUtf8(device, args, found.string);
        } else {
            SearchResult found; found.searchedLength = -1; if (string.flags & 2) { found.searchedLength = string.bufferLength; }
            searcher->Search(&found, textId, args.layout, this, string.name); isDone = InitializeString(device, args, found.string);
        }
    }
    if (!isDone) { const size_t length = string.length; AllocateStringBuffer(device, string.bufferLength < length ? length : string.bufferLength); }
    if (string.length > 0 && !(isDone | (text == nullptr))) { if (args.c9) { const char* p = static_cast<const char*>(string.text); SetStringUtf8(p, 0, string.length); } else { const u16* p = static_cast<const u16*>(string.text); SetString(p, 0, string.length); } }
    font::DispStringBuffer::InitializeArg arg = {}; arg.charCountMax = dispString != nullptr ? dispString->charCountMax : 0;
    arg.isShadowEnabled = isShadowUsed; arg.isDoubleDrawEnabled = isBorderDrawnTwice; arg.isTransformEnabled = isAnimatedByCharacter; arg.isShadowAlphaEnabled = isShadowAlphaAutomatic;
    const size_t size = font::DispStringBuffer::GetRequiredMemorySize(reinterpret_cast<gfx::detail::Device*>(device), arg); if (result != nullptr) { result->bufferMemorySize += vg::GetAlignedSize(device, 0x10, size); }
}
} }  // namespace nn::ui2d
