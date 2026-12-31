// level: O3 no-exceptions
// flags: -g
// nn::ui2d: the matrix of a texture, and two helpers for file names. The names are guesses.
#include <string.h>
#include "sdk/base.h"
#include "sdk/ui2d_PaneBehavior.h"
namespace nn { namespace ui2d {
inline void SinCosDegree(float* sin, float* cos, float degrees) {
    const u32 angle = static_cast<u32>(static_cast<s64>(degrees * (static_cast<float>(util::detail::AngleIndexHalfRound) / util::detail::FloatDegree180)));
    const util::detail::SinCosSample* sample = &util::detail::SinCosSampleTable[angle >> 24]; const float rate = static_cast<float>(angle & 0xffffff) / 16777216.0f;
    *sin = sample->sin + sample->sinStep * rate; *cos = sample->cos + sample->cosStep * rate;
}
inline int FindName(const char* name) { const size_t length = strlen(name); for (int i = 0; i < static_cast<int>(length); ++i) { const int at = static_cast<int>(length + ~i); if (name[at] == '%') { return static_cast<int>(length - i); } } return 0; }
// OPEN 0x1174cf0 _ZN2nn4ui2d11GetFileNameEPKc: the exit with nothing found stands there twice, the game has it once
const char* GetFileName(const char* name) { return &name[FindName(name)]; }
// 0x1174d70 _ZN2nn4ui2d12CountFoldersEPKc
int CountFolders(const char* name) {
    int count = 0; const int length = static_cast<int>(strlen(name)); for (int i = 0; i < length; ++i) { if (name[i] == '%') { ++count; } } return count;
}
// 0x11627c0 _ZN2nn4ui2d22CalculateTextureMatrixEPNS0_13TextureMatrixERKNS0_6TexSrtERKNS0_10TextureMapE
void CalculateTextureMatrix(TextureMatrix* out, const TexSrt& srt, const TextureMap&) {
    float sin, cos; SinCosDegree(&sin, &cos, srt.rotate); const float center = 0.5f; float a, b;
    a = srt.scale[0] * cos; b = -srt.scale[1] * sin; out->m[0][0] = a; out->m[0][1] = b; out->m[0][2] = srt.translate[0] + center - a * center - b * center;
    a = srt.scale[0] * sin; b = srt.scale[1] * cos; out->m[1][0] = a; out->m[1][1] = b; const float t = srt.translate[1] + center - a * center - b * center;
    out->m[1][0] = -a; out->m[1][1] = -b; out->m[1][2] = -t + 1.0f;
}
} }  // namespace nn::ui2d
