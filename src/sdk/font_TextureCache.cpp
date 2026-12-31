// nn::font::TextureCache: draws the glyphs of the system fonts into one texture and keeps them there.
// level: O3 no-exceptions
// flags: -g
#include "sdk/font_scalable.h"
namespace nn { namespace font {
// 0x111f600 _ZN2nn4font12TextureCache13InitializeArg10SetDefaultEv
void TextureCache::InitializeArg::SetDefault() {
    width = 1024; height = 1024; allocate = nullptr; userData = nullptr;
    for (int i = 0; i < GroupCountMax; ++i) {
        for (int j = 0; j < FaceCountMax; ++j) {
            fontData[i][j] = nullptr; fontDataSize[i][j] = 0; boldWeight[i][j] = 0.0f; outlineWidth[i][j] = 0; scaleX[i][j] = 1.0f; scaleY[i][j] = 1.0f; fontType[i][j] = 0; isPalt[i][j] = 0; hasAdditionalWidth[i][j] = 0; additionalWidth[i][j] = 0;
            isWidthFixed[i][j] = 0; fixedWidth[i][j] = 0; baselineOffset[i][j] = 0; ascent[i][j] = 0; descent[i][j] = 0; rangeCount[i][j] = 0;
            for (int k = 0; k < RangeCountMax; ++k) { rangeFirst[i][j][k] = 0; rangeLast[i][j][k] = 0; }
            fontNumber[i][j] = 0;
        }
        faceCount[i] = 1;
    }
    groupCount = 1; memorySize = 0x80000; memorySizePerFace = 0xc800; glyphCountMax = 1024; isMultiThreaded = false; workerCount = 1; getWorker = nullptr; getLineKind = nullptr; getLineHeight = nullptr; isAutoHint = false; isAdvanceFromGlyph = true;
}
// 0x111f870 _ZN2nn4font12TextureCacheC1Ev
TextureCache::TextureCache() : engine(nullptr), engines(nullptr), names(nullptr), pixels(nullptr), width(0), height(0), lineCount(0), groupCount(0), currentFace(0), error(0), hasAdvanceError(false), isMultiThreaded(false), workerCount(1), getWorker(nullptr), getLineKind(nullptr), getLineHeight(nullptr), metrics(nullptr), boldWeights(nullptr), outlineWidths(nullptr), hasAdditionalWidth(nullptr), additionalWidths(nullptr), isWidthFixed(nullptr), fixedWidths(nullptr), rangeCounts(nullptr), rangeFirsts(nullptr), rangeLasts(nullptr), kerningTables(nullptr), isAdvanceFromGlyph(true), pool(nullptr), poolOffset(0) {
    memset(faceCounts, 0, sizeof(faceCounts)); memset(faces, 0, sizeof(faces)); memset(faceTable, 0, sizeof(faceTable));
}
// 0x111f9f0 _ZN2nn4font12TextureCacheD1Ev
TextureCache::~TextureCache() {}
// 0x111fb50 _ZN2nn4font12TextureCache18GetPixelMemorySizeEPNS_3gfx6detail6DeviceEjj
ptrdiff_t TextureCache::GetPixelMemorySize(gfx::detail::Device* device, u32 width, u32 height) {
    gfx::detail::MemoryPoolInfo info; info.SetDefault(); info.flags = 0x22; const int granularity = gfx::detail::MemoryPool::GetSizeGranularity(device, info); return static_cast<int>((height * width + granularity - 1) & -granularity);
}
static inline void SetTextureInfo(gfx::detail::TextureInfo* info, u32 width, u32 height) {
    info->SetDefault(); info->width = width; info->height = height; info->depth = 1; info->storageDimension = 2; info->format = 0x201; info->access = 0x20; info->imageStorage = 1; info->mipCount = 1; info->arrayLength = 1;
}
static inline size_t GetPixelMemoryAlignment(gfx::detail::Device* device, u32 width, u32 height) {
    gfx::detail::TextureInfo info; SetTextureInfo(&info, width, height); gfx::detail::MemoryPoolInfo poolInfo; poolInfo.SetDefault(); poolInfo.flags = 0x22;
    const size_t forTexture = gfx::detail::Texture::CalculateMipDataAlignment(device, info), forPool = gfx::detail::MemoryPool::GetMemoryAlignment(device, poolInfo); return forTexture < forPool ? forPool : forTexture;
}
// 0x111fbc0 _ZN2nn4font12TextureCache10InitializeEPNS_3gfx6detail6DeviceERKNS1_13InitializeArgEPNS3_10MemoryPoolElm
void TextureCache::Initialize(gfx::detail::Device* device, const InitializeArg& arg, gfx::detail::MemoryPool* newPool, ptrdiff_t offset, size_t size) {
    if ((arg.width & (arg.width - 1)) != 0) return;
    if (arg.allocate == nullptr) return;
    if (arg.groupCount == 0 || arg.groupCount > GroupCountMax) return;
    const int total = SetFaces(arg); groupCount = arg.groupCount; isMultiThreaded = arg.isMultiThreaded; workerCount = arg.workerCount;
    getWorker = arg.getWorker == nullptr ? &os::GetCurrentCoreNumber : arg.getWorker; getLineKind = arg.getLineKind == nullptr ? &GetLineKind : arg.getLineKind; getLineHeight = arg.getLineHeight == nullptr ? &GetLineHeight : arg.getLineHeight;
    names = static_cast<char*>(arg.allocate(total * NameSize, 4, arg.userData)); metrics = static_cast<FaceMetrics*>(arg.allocate(total * sizeof(FaceMetrics), 4, arg.userData)); boldWeights = static_cast<int*>(arg.allocate(total * sizeof(int), 4, arg.userData));
    outlineWidths = static_cast<u8*>(arg.allocate(total, 4, arg.userData)); hasAdditionalWidth = static_cast<u8*>(arg.allocate(total, 4, arg.userData)); additionalWidths = static_cast<s16*>(arg.allocate(total * sizeof(s16), 4, arg.userData)); isWidthFixed = static_cast<u8*>(arg.allocate(total, 4, arg.userData));
    fixedWidths = static_cast<s16*>(arg.allocate(total * sizeof(s16), 4, arg.userData)); rangeCounts = static_cast<int*>(arg.allocate(total * sizeof(int), 4, arg.userData)); rangeFirsts = static_cast<u32 (*)[RangeCountMax]>(arg.allocate(total * sizeof(u32[RangeCountMax]), 4, arg.userData));
    rangeLasts = static_cast<u32 (*)[RangeCountMax]>(arg.allocate(total * sizeof(u32[RangeCountMax]), 4, arg.userData)); kerningTables = static_cast<fontll::OtfKerningTable**>(arg.allocate(total * sizeof(void*), 4, arg.userData));
    width = arg.width; height = arg.height; currentFace = -1; lineCount = 0; error = 0; hasAdvanceError = false; for (int i = 0; i < WorkerCountMax; ++i) currentFaces[i] = -1;
    isAdvanceFromGlyph = arg.isAdvanceFromGlyph; engine = static_cast<fontll::ScalableFontEngine*>(arg.allocate(sizeof(fontll::ScalableFontEngine), 4, arg.userData)); new (engine) fontll::ScalableFontEngine();
    engines = static_cast<fontll::ScalableFontEngine*>(arg.allocate(sizeof(fontll::ScalableFontEngine) * GetEngineCount(), 4, arg.userData)); for (u32 i = 0; i < GetEngineCount(); ++i) new (&engines[i]) fontll::ScalableFontEngine();
    engine->Initialize(arg.allocate(arg.memorySize, 4, arg.userData), arg.memorySize); engine->GetError();
    for (u32 i = 0; i < GetEngineCount(); ++i) { engines[i].Initialize(arg.allocate(total * arg.memorySizePerFace, 4, arg.userData), total * arg.memorySizePerFace); engines[i].GetError(); }
    int face = 0;
    for (u32 i = 0; i < groupCount; ++i) for (int j = 0; j < faceCounts[i]; ++j, ++face) {
        const void* data = nullptr; if (arg.fontType[i][j] == 2 || arg.fontType[i][j] == 3) data = fontll::ScalableFontEngineHelper::Decode(arg.fontData[i][j], arg.fontDataSize[i][j]); else data = arg.fontData[i][j];
        boldWeights[face] = static_cast<int>(arg.boldWeight[i][j] * 65536.0f); outlineWidths[face] = arg.outlineWidth[i][j]; hasAdditionalWidth[face] = arg.hasAdditionalWidth[i][j]; additionalWidths[face] = arg.additionalWidth[i][j]; isWidthFixed[face] = arg.isWidthFixed[i][j]; fixedWidths[face] = arg.fixedWidth[i][j]; rangeCounts[face] = arg.rangeCount[i][j];
        for (int k = 0; k < RangeCountMax; ++k) { rangeFirsts[face][k] = arg.rangeFirst[i][j][k]; rangeLasts[face][k] = arg.rangeLast[i][j][k]; }
        engine->LoadFont(names + static_cast<u32>(face * NameSize), data, arg.fontNumber[i][j], NameSize); engine->GetError();
        for (u32 k = 0; k < GetEngineCount(); ++k) { engines[k].LoadFont(names + static_cast<u32>(face * NameSize), data, arg.fontNumber[i][j], NameSize); engines[k].GetError(); }
        SetFace(face); fontll::Metrics fontMetrics; engine->GetFontMetrics(&fontMetrics); engine->GetError();
        if (arg.ascent[i][j] != 0) { fontMetrics.yMax = arg.ascent[i][j]; fontMetrics.ascent = arg.ascent[i][j]; }
        if (arg.descent[i][j] != 0) { fontMetrics.yMin = -arg.descent[i][j]; fontMetrics.descent = arg.descent[i][j]; }
        metrics[face].top = static_cast<float>(fontMetrics.yMax) / fontMetrics.unitsPerEm; metrics[face].boxHeight = static_cast<float>(fontMetrics.yMax - fontMetrics.yMin) / fontMetrics.unitsPerEm;
        metrics[face].ascent = static_cast<float>(fontMetrics.ascent) / fontMetrics.unitsPerEm; metrics[face].height = static_cast<float>(fontMetrics.ascent + fontMetrics.descent) / fontMetrics.unitsPerEm;
        metrics[face].scaleX = arg.scaleX[i][j]; metrics[face].scaleY = arg.scaleY[i][j]; metrics[face].baselineOffset = arg.baselineOffset[i][j];
        if ((arg.fontType[i][j] == 1 || arg.fontType[i][j] == 3) && !arg.hasAdditionalWidth[i][j] && !arg.isWidthFixed[i][j]) kerningTables[face] = engine->InitializeOtfKerningTable(arg.allocate, arg.userData, reinterpret_cast<const bool&>(arg.isPalt[i][j])); else kerningTables[face] = nullptr;
    }
    face = 0;
    for (u32 i = 0; i < groupCount; ++i) {
        float top = 0.0f, boxHeight = 0.0f, ascent = 0.0f, lineHeight = 0.0f;
        for (int j = 0; j < faceCounts[i]; ++j) if (boxHeight < metrics[face + j].boxHeight) { top = metrics[face + j].top; boxHeight = metrics[face + j].boxHeight; ascent = metrics[face + j].ascent; lineHeight = metrics[face + j].height; }
        for (int j = 0; j < faceCounts[i]; ++j) { metrics[face + j].top = top; metrics[face + j].boxHeight = boxHeight; metrics[face + j].ascent = ascent; metrics[face + j].height = lineHeight; }
        face += faceCounts[i];
    }
    const u32 textureWidth = width, textureHeight = height; textureObject.Set(pixels, 8, textureWidth, textureHeight, 1, true);
    gfx::detail::TextureInfo info; SetTextureInfo(&info, width, height); const size_t alignment = GetPixelMemoryAlignment(device, width, height); const size_t pixelSize = GetPixelMemorySize(device, width, height);
    if (newPool != nullptr) {
        pixels = static_cast<u8*>(newPool->Map()) + offset; memset(pixels, 0, pixelSize); newPool->Unmap(); texture.Initialize(device, info, newPool, offset, size); pool = newPool; poolOffset = offset;
    } else {
        const u32 textureSize = textureHeight * textureWidth; pixels = static_cast<u8*>(arg.allocate(pixelSize, alignment, arg.userData)); memset(pixels, 0, pixelSize);
        gfx::detail::MemoryPoolInfo poolInfo; poolInfo.SetDefault(); poolInfo.flags = 0x22; poolInfo.SetSize(pixelSize); poolInfo.memory = pixels; ownPool.Initialize(device, poolInfo);
        texture.Initialize(device, info, &ownPool, 0, textureSize); pool = &ownPool; poolOffset = 0;
    }
    gfx::detail::TextureViewInfo viewInfo; viewInfo.format = 0x201; viewInfo.channels = 0x2010101; viewInfo.dimension = 1; viewInfo.texture = reinterpret_cast<const gfx::detail::Texture*>(texture.data); view.Initialize(device, viewInfo);
    map.Initialize(arg.allocate, arg.userData, arg.glyphCountMax); if (arg.isAutoHint) engine->SetAutoHint(true);
}
// 0x1120a40 _ZN2nn4font12TextureCache7SetFaceEj
void TextureCache::SetFace(u32 face) {
    if (currentFace == face) return;
    engine->SetFont(names + face * NameSize); engine->GetError(); engine->SetBoldWeight(boldWeights[face]); engine->GetError();
    if (outlineWidths[face]) { engine->SetOutlineWidth(outlineWidths[face]); engine->SetFlags(fontll::ScalableFontEngine::Flags_Outline); } else engine->SetFlags(fontll::ScalableFontEngine::Flags_None);
    engine->GetError(); currentFace = face;
}
// 0x1120ae0 _ZN2nn4font12TextureCache8FinalizeEPNS_3gfx6detail6DeviceEPFvPvS6_ES6_
void TextureCache::Finalize(gfx::detail::Device* device, FreeFunction free, void* userData) {
    void* memory = engine->GetPointerToWorkBuffer(); void* memories[WorkerCountMax] = {};
    for (u32 i = 0; i < GetEngineCount(); ++i) memories[i] = engines[i].GetPointerToWorkBuffer();
    int face = 0;
    for (u32 i = 0; i < groupCount; ++i) for (int j = 0; j < faceCounts[i]; ++j, ++face) if (kerningTables[face] != nullptr) { engine->FinalizeOtfKerningTable(kerningTables[face], free, userData); kerningTables[face] = nullptr; }
    engine->Finalize(); engine->GetError();
    for (u32 i = 0; i < GetEngineCount(); ++i) { engines[i].Finalize(); engines[i].GetError(); }
    free(engine, userData); engine = nullptr; free(engines, userData); engines = nullptr; free(memory, userData);
    for (u32 i = 0; i < GetEngineCount(); ++i) free(memories[i], userData);
    for (int i = 0; i < LineCountMax; ++i) lines[i].glyphs.clear();
    newGlyphs.clear(); erasedGlyphs.clear(); usedGlyphs.clear(); map.Finalize(free, userData);
    free(names, userData); names = nullptr; free(metrics, userData); metrics = nullptr; free(boldWeights, userData); boldWeights = nullptr; free(outlineWidths, userData); outlineWidths = nullptr;
    free(hasAdditionalWidth, userData); hasAdditionalWidth = nullptr; free(additionalWidths, userData); additionalWidths = nullptr; free(isWidthFixed, userData); isWidthFixed = nullptr; free(fixedWidths, userData); fixedWidths = nullptr;
    free(rangeCounts, userData); rangeCounts = nullptr; free(rangeFirsts, userData); rangeFirsts = nullptr; free(rangeLasts, userData); rangeLasts = nullptr; free(kerningTables, userData); kerningTables = nullptr;
    if (textureObject.isInitialized) { view.Finalize(device); texture.Finalize(device); if (pool == &ownPool) pool->Finalize(device); }
    if (pool == &ownPool) { free(pixels, userData); pixels = nullptr; }
}
// 0x1120fb0 _ZN2nn4font12TextureCache13RegisterGlyphEjjtib
bool TextureCache::RegisterGlyph(u32 code, u32 size, u16 group, int lockGroup, bool isHyphenReplaced) {
    if (isHyphenReplaced && code == 0x2011) code = '-';
    u32 face; if (!FindFace(&face, code, group)) return false;
    detail::GlyphNode* node = map.Find(code, size, face);
    if (node != nullptr) { node->isUsed = 1; if (lockGroup < 0) return node->isNew; node->lockBits |= 1 << lockGroup; return node->isNew; }
    node = map.Insert(code, size, face);
    if (node != nullptr) { node->isNew = 1; node->isUsed = 1; if (lockGroup >= 0) node->lockBits |= 1 << lockGroup; newGlyphs.push_back(*node); return true; }
    int count = 0;
    for (auto it = usedGlyphs.begin(); it != usedGlyphs.end();) {
        auto current = it++; if (current->isUsed || current->wasUsed) continue;
        usedGlyphs.erase(current); map.Erase(current->key.keys.code, current->key.keys.size, current->key.keys.face); ++count;
    }
    if (count != 0) return RegisterGlyph(code, size, face, lockGroup, false);        // sic: the face, not the group
    error = 1; return false;
}
// 0x1121280 _ZN2nn4font12TextureCache14RegisterGlyphsEPKtjjtib
int TextureCache::RegisterGlyphs(const u16* text, u32 length, u32 size, u16 group, int lockGroup, bool isHyphenReplaced) {
    int count = 0; for (u32 i = 0; i < length; ++i) { if (text[i] == 0) break; if (RegisterGlyph(text[i], size, group, lockGroup, isHyphenReplaced)) ++count; } return count;
}
// OPEN 0x1121320 _ZN2nn4font12TextureCache18UpdateTextureCacheEv: 1 word of 570, the first glyph->height of the last loop is read from [x28] and not from [x20, #0x1e]
void TextureCache::UpdateTextureCache() {
    for (auto it = newGlyphs.begin(); it != newGlyphs.end();) {
        auto current = it++; newGlyphs.erase(current); SetFace(current->key.keys.face);
        if (!engine->CheckGlyphExist(current->key.keys.code)) { current->isNotInFont = 1; usedGlyphs.push_back(*current); continue; }
        engine->SetScale(current->key.keys.size << 16, 0, 0, current->key.keys.size << 16); engine->GetError();
        const int ascent = static_cast<int>(metrics[current->key.keys.face].top * static_cast<float>(current->key.keys.size) + 0.5f);
        fontll::Glyphmap* glyph = static_cast<fontll::Glyphmap*>(engine->AcquireGlyphmap(current->key.keys.code, 8)); engine->GetError();
        const u8 kind = getLineKind(glyph->height + ascent - glyph->top); current->lineKind = kind;
        Line* line = nullptr; const u32 count = lineCount;
        for (u32 i = 0; i < count; ++i) if (lines[i].kind == kind && static_cast<u32>(lines[i].x + glyph->width + 2) < width) { line = &lines[i]; break; }
        if (line == nullptr) {
            if (count >= LineCountMax) { erasedGlyphs.push_back(*current); engine->ReleasesGlyph(glyph); engine->GetError(); error = 2; continue; }
            u32 y = 0; if (count != 0) y = lines[count - 1].y + getLineHeight(lines[count - 1].kind) + 2;
            if (y + getLineHeight(kind) < height) { line = &lines[lineCount]; line->x = 0; line->y = y; line->kind = kind; line->index = lineCount; ++lineCount; }
        }
        if (line != nullptr) { current->metrics.x = line->x; current->metrics.y = line->y; current->lineIndex = line->index; line->glyphs.push_back(*current); line->x = glyph->width + line->x + 2; }
        else {
            detail::GlyphNode* erased = FindErasedGlyph(current->lineKind, glyph->width);
            if (erased == nullptr) { erasedGlyphs.push_back(*current); engine->ReleasesGlyph(glyph); engine->GetError(); error = 3; continue; }
            current->metrics.x = erased->metrics.x; current->metrics.y = erased->metrics.y; current->lineIndex = erased->lineIndex; erased->lineLink.LinkPrev(&current->lineLink);
        }
        const int glyphTop = glyph->top; const int top = ascent - glyphTop; const int y = current->metrics.y; const int bottom = top + y; const float scaleX = metrics[current->key.keys.face].scaleX, scaleY = metrics[current->key.keys.face].scaleY; const int face = current->key.keys.face;
        current->metrics.rawWidth = static_cast<int>(scaleX * glyph->width); current->metrics.rawHeight = static_cast<int>(scaleY * (top + glyph->height)); current->metrics.width = glyph->width; current->metrics.height = glyph->height + top;
        int bearing;
        if (hasAdditionalWidth[face] && glyph->width != 0) { current->metrics.advance = static_cast<int>(scaleX * (additionalWidths[face] + glyph->width)); bearing = additionalWidths[face] / 2; }
        else if (isWidthFixed[face]) { current->metrics.advance = static_cast<int>(scaleX * fixedWidths[face]); bearing = (fixedWidths[face] - glyph->width) / 2; }
        else {
            if (isAdvanceFromGlyph) current->metrics.advance = static_cast<int>(scaleX * (glyph->advance + additionalWidths[current->key.keys.face]));
            else { s16 advance, unused; int p, q; engine->GetAdvance(&advance, &unused, &p, &q, current->key.keys.code, 8); current->metrics.advance = static_cast<int>(scaleX * (advance + additionalWidths[current->key.keys.face])); }
            bearing = additionalWidths[current->key.keys.face] / 2 + glyph->left;
        }
        current->metrics.bearing = static_cast<int>(scaleX * bearing); current->metrics.baseline = static_cast<int>(scaleY * ascent + metrics[current->key.keys.face].baselineOffset);
        const u32 rowSize = glyph->width + 2; u8* const target = static_cast<u8*>(pool->Map()) + poolOffset;
        for (int i = current->metrics.y; i < bottom; ++i) memset(target + ((height - i - 1) * width + current->metrics.x), 0, rowSize);
        int first = -bottom; if (first < 0) first = 0;
        if (outlineWidths[current->key.keys.face] == 0) {
            for (int i = first; i < glyph->height; ++i) { u8* to = target + ((height + glyphTop - 1 - i - y - ascent) * width + current->metrics.x); memcpy(to + 1, glyph->GetPixel(i * glyph->width), glyph->width); to[0] = 0; to[glyph->width + 1] = 0; }
        } else {
            for (int i = first; i < glyph->height; ++i) { u8* to = target + ((height + glyphTop - 1 - i - y - ascent) * width + current->metrics.x); memcpy(to + 1, glyph->GetPixel(i * glyph->width), glyph->width); to[0] = 0; to[glyph->width + 1] = 0; }
            engine->ReleasesGlyph(glyph); engine->SetFlags(fontll::ScalableFontEngine::Flags_Interior); glyph = static_cast<fontll::Glyphmap*>(engine->AcquireGlyphmap(current->key.keys.code, 8)); engine->GetError(); engine->SetFlags(fontll::ScalableFontEngine::Flags_Outline);
            for (int i = first; i < glyph->height; ++i) { u8* to = target + ((height + glyphTop - 1 - i - y - ascent) * width + current->metrics.x) + 1; for (int j = 0; j < glyph->width; ++j) to[j] = to[j] - (*glyph->GetPixel(i * glyph->width + j) >> 1); }
        }
        const u32 lineHeight = getLineHeight(current->lineKind);
        for (u32 i = glyph->height; i < glyph->height + 2u && i < lineHeight; ++i) memset(target + ((height + glyphTop - 1 - i - y - ascent) * width + current->metrics.x), 0, rowSize);
        pool->Unmap(); engine->ReleasesGlyph(glyph); engine->GetError();
    }
}
// 0x1121c10 _ZN2nn4font12TextureCache15FindErasedGlyphEht
detail::GlyphNode* TextureCache::FindErasedGlyph(u8 kind, u16 width) {
    for (u32 i = 0; i < lineCount; ++i) {
        if (lines[i].kind != kind) continue;
        auto first = lines[i].glyphs.begin(); auto previous = first; int count = 0;
        for (auto it = first; it != lines[i].glyphs.end(); ++it) {
            if (it->flags != 0) { count = 0; continue; }
            if (it->lockBits != 0) { count = 0; continue; }
            auto start = it; u32 total = it->metrics.width; if (count != 0) { total = it->metrics.x + total - previous->metrics.x; start = previous; }
            int gap = 0;
            if (start != first) { auto left = start; do { left.node = left.node->prev; } while (left->isErased && first != left); gap = start->metrics.x - 2 - left->metrics.x - left->metrics.width; total += gap > 0 ? gap : 0; }
            if (total >= width) {
                auto end = it; ++end; auto p = start; while (p != end) { if (!p->isErased) { p->isErased = 1; erasedGlyphs.push_back(*p); } ++p; }
                if (gap > 0) start->metrics.x -= gap;
                return &*start;
            }
            ++count; previous = start;
        }
    }
    return nullptr;
}
// 0x1121db0 _ZN2nn4font12TextureCache20CompleteTextureCacheEv
void TextureCache::CompleteTextureCache() {
    for (auto it = erasedGlyphs.begin(); it != erasedGlyphs.end();) {
        auto current = it++; erasedGlyphs.erase(current);
        if (current->isErased) {
            Line& line = lines[current->lineIndex]; line.glyphs.erase(line.glyphs.iterator_to(*current));
            u16 x = 0; if (line.glyphs.size() != 0) { const detail::GlyphNode& last = *line.glyphs.ToItem(line.glyphs.root.prev); x = last.metrics.x + last.metrics.width + 2; }
            lines[current->lineIndex].x = x;
        }
        map.Erase(current->key.keys.code, current->key.keys.size, current->key.keys.face);
    }
    if (map.root != nullptr) detail::GlyphTreeMap::UpdateFlagsForCompleteTextureCacheRecursive(map.root);
}
// 0x1121f00 _ZN2nn4font12TextureCache5ResetEv
void TextureCache::Reset() {
    memset(static_cast<u8*>(pool->Map()) + poolOffset, 0, width * height); pool->Unmap();
    newGlyphs.clear(); erasedGlyphs.clear(); usedGlyphs.clear(); for (u32 i = 0; i < lineCount; ++i) lines[i].glyphs.clear();
    lineCount = 0; map.Reset();
}
// 0x1122050 _ZN2nn4font12TextureCache9FindGroupEj
int TextureCache::FindGroup(u32 code) { for (u32 i = 0; i < groupCount; ++i) if (IsGlyphExistent(code, i)) return i; return -1; }
// 0x11220c0 _ZN2nn4font12TextureCache15IsGlyphExistentEjt
bool TextureCache::IsGlyphExistent(u32 code, u16 group) { u32 face; return FindFace(&face, code, group); }
// 0x11221f0 _ZNK2nn4font12TextureCache10HasOutlineEt
bool TextureCache::HasOutline(u16 group) const { const u32 count = faceCounts[group]; const u8* p = faces[group]; for (u32 i = 0; i < count; ++i) if (outlineWidths[p[i]]) return true; return false; }
// 0x1122240 _ZNK2nn4font12TextureCache14GetFaceMetricsEt
const FaceMetrics* TextureCache::GetFaceMetrics(u16 group) const {
    const u8* p = faces[group]; u32 face = p[0]; float best = metrics[face].boxHeight;
    for (int i = 1; i < faceCounts[group]; ++i) if (best < metrics[p[i]].boxHeight) { face = p[i]; best = metrics[p[i]].boxHeight; }
    return &metrics[face];
}
// 0x1122310 _ZN2nn4font12TextureCache10GetAdvanceEjjt
int TextureCache::GetAdvance(u32 code, u32 size, u16 group) {
    u32 face; if (!FindFace(&face, code, group)) return 0;
    const u32 worker = GetWorker(); SetFace(face, worker); engines[worker].SetScale(size << 16, 0, 0, size << 16); engines[worker].GetError();
    s16 x, y; int p, q; const int result = engines[worker].GetAdvance(&x, &y, &p, &q, code, 8);
    if (result == 0) return static_cast<int>(metrics[face].scaleX * (x + additionalWidths[face]));
    if (result == 0xc9) hasAdvanceError = true;
    return 0;
}
// 0x1122520 _ZN2nn4font12TextureCache7SetFaceEjj
void TextureCache::SetFace(u32 face, u32 worker) {
    if (currentFaces[worker] == face) return;
    engines[worker].SetFont(names + face * NameSize); engines[worker].GetError(); engines[worker].SetBoldWeight(boldWeights[face]); engines[worker].GetError();
    if (outlineWidths[face]) { engines[worker].SetOutlineWidth(outlineWidths[face]); engines[worker].SetFlags(fontll::ScalableFontEngine::Flags_Outline); } else engines[worker].SetFlags(fontll::ScalableFontEngine::Flags_None);
    engines[worker].GetError(); currentFaces[worker] = face;
}
// 0x1122600 _ZN2nn4font12TextureCache10GetKerningEjjjt
int TextureCache::GetKerning(u32 first, u32 second, u32 size, u16 group) {
    int result = 0;
    if (first == 0) {
        u32 face; if (!FindFace(&face, second, group)) return 0;
        if (hasAdditionalWidth[face] || isWidthFixed[face]) return 0;
        const u32 worker = GetWorker(); SetFace(face, worker); engines[worker].SetScale(size << 16, 0, 0, size << 16); engines[worker].GetError();
        if (kerningTables[face] == nullptr) return 0;
        result = static_cast<int>(metrics[face].scaleX * engines[worker].AcquireOtfKerningFirst(kerningTables[face], second, size));
    } else if (second == 0) {
        u32 face; if (!FindFace(&face, first, group)) return 0;
        if (hasAdditionalWidth[face] || isWidthFixed[face]) return 0;
        const u32 worker = GetWorker(); SetFace(face, worker); engines[worker].SetScale(size << 16, 0, 0, size << 16); engines[worker].GetError();
        if (kerningTables[face] == nullptr) return 0;
        result = static_cast<int>(metrics[face].scaleX * engines[worker].AcquireOtfKerningLast(kerningTables[face], first, size));
    } else {
    u32 face; if (!FindFace(&face, first, group)) return 0;
    u32 secondFace; if (!FindFace(&secondFace, second, group)) return 0;
    if (face != secondFace) return 0;
    if (hasAdditionalWidth[face] || isWidthFixed[face]) return 0;
    const u32 worker = GetWorker(); SetFace(face, worker); engines[worker].SetScale(size << 16, 0, 0, size << 16); engines[worker].GetError();
    if (kerningTables[face] != nullptr) { const int kerning = engines[worker].AcquireOtfKerning(kerningTables[face], first, second, size); if (kerning != 0) return static_cast<int>(metrics[face].scaleX * kerning); }
    int x, y; if (engines[worker].GetKerning(&x, &y, first, second) != 0) return 0;
    result = static_cast<int>(metrics[face].scaleX * x) >> 16;
    }
    return result;
}
// 0x1122c50 _ZN2nn4font12TextureCache4FindEjjt
detail::GlyphNode* TextureCache::Find(u32 code, u32 size, u16 group) { u32 face; if (!FindFace(&face, code, group)) return nullptr; return map.Find(code, size, face); }
// 0x1122e20 _ZN2nn4font12TextureCache11GetLineKindEt
u8 TextureCache::GetLineKind(u16 height) { if (height > 1024) return 0; if (height > 512) return 10; if (height > 256) return 9; if (height > 128) return 8; if (height > 64) return 7; if (height > 32) return 6; if (height > 16) return 5; return 4; }
// 0x1122ea0 _ZN2nn4font12TextureCache13GetLineHeightEh
u32 TextureCache::GetLineHeight(u8 kind) { return 1 << kind; }
} }
