// nn::font: the list of fonts that wait for their glyphs, and the scalable font.
// level: O3 no-exceptions
// flags: -g
#include "sdk/font_scalable.h"
namespace nn { namespace font {
struct WaitingList { void Clear(); util::IntrusiveListNode root; os::MutexType mutex; };
// 0x111a070 _ZN2nn4font11WaitingList5ClearEv
void WaitingList::Clear() { os::LockMutex(&mutex); while (root.next != &root) root.next->Unlink(); os::UnlockMutex(&mutex); }
// 0x111dfa0 _ZN2nn4font12ScalableFont10InitializeERKNS1_13InitializeArgE
void ScalableFont::Initialize(const InitializeArg& arg) {
    if (arg.cache == nullptr) return;
    cache = arg.cache; size = arg.size; face = arg.face;
    const FaceMetrics* metrics = cache->GetFaceMetrics(face); const float s = static_cast<float>(size);
    ascent = static_cast<int>(metrics->ascent * s + 0.5f); height = static_cast<int>(metrics->height * s + 0.5f); baseline = static_cast<int>(metrics->top * s + 0.5f);
    lineFeed = height + arg.lineSpace; widths.left = 0; widths.glyphWidth = size; widths.charWidth = size;
    if (arg.isAlternateSpace) { kind = 0; alternateCode = 0x20; } else if (arg.isProportional) { kind = 1; alternateCode = arg.alternateCode; } else { kind = 2; alternateCode = arg.alternateCode; }
    isHyphenReplaced = arg.isHyphenReplaced; UpdateAlternateGlyph();
}
} }
