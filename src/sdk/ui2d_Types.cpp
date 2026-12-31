// The type objects of the layout and font libraries: GetRuntimeTypeInfo of each class. The addresses of the objects prove which class derives
// from which; classes named after their table are not identified.
// level: O3 no-exceptions
// flags: -g
#define NN_RUNTIME_TYPEINFO_KEEP __attribute__((used))
#include "sdk/ui2d_SmallPanes.h"
#include "sdk/ui2d_Window.h"
namespace nn {
namespace ui2d {
// 0x1168c70 _ZNK2nn4ui2d4Pane18GetRuntimeTypeInfoEv
// 0x1151e00 _ZNK2nn4ui2d19RenderTargetTexture18GetRuntimeTypeInfoEv
// 0x1152240 _ZNK2nn4ui2d8DrawInfo18GetRuntimeTypeInfoEv
// 0x116f5d0 _ZNK2nn4ui2d20ResourceAccessorBase18GetRuntimeTypeInfoEv
// 0x1156bd0 _ZNK2nn4ui2d8Bounding18GetRuntimeTypeInfoEv
// 0x1156940 _ZNK2nn4ui2d11CapturePane18GetRuntimeTypeInfoEv
// 0x1156a00 _ZNK2nn4ui2d14CaptureTexture18GetRuntimeTypeInfoEv
// 0x11873c0 _ZNK2nn4ui2d13VectorTexture18GetRuntimeTypeInfoEv
// 0x114f440 _ZNK2nn4ui2d18AnimTransformBasic18GetRuntimeTypeInfoEv
// 0x1150e00 _ZNK2nn4ui2d16ResourceAccessor18GetRuntimeTypeInfoEv
// 0x116cb20 _ZNK2nn4ui2d5Parts18GetRuntimeTypeInfoEv
// 0x115e8e0 _ZNK2nn4ui2d10PartLayout18GetRuntimeTypeInfoEv
// 0x116f210 _ZNK2nn4ui2d7Picture18GetRuntimeTypeInfoEv
// 0x1173d50 _ZNK2nn4ui2d12RenderTarget18GetRuntimeTypeInfoEv
// 0x1179ff0 _ZNK2nn4ui2d6Window18GetRuntimeTypeInfoEv
// 0x117bb80 _ZNK2nn4ui2d13AlignmentPane18GetRuntimeTypeInfoEv
// 0x117d290 _ZNK2nn4ui2d7Scissor18GetRuntimeTypeInfoEv
struct TextureBase { NN_RUNTIME_TYPEINFO_ROOT_STATIC() };                  // type object 0x1ccf720, name is a guess
// 0x1173910 _ZNK2nn4ui2d12Table1c853d818GetRuntimeTypeInfoEv
class Table1c853d8 : public TextureBase { public: NN_RUNTIME_TYPEINFO(TextureBase) };
// 0x1173f20 _ZNK2nn4ui2d12Table1c8548818GetRuntimeTypeInfoEv
class Table1c85488 : public TextureBase { public: NN_RUNTIME_TYPEINFO(TextureBase) };
}
namespace font {
struct Font { NN_RUNTIME_TYPEINFO_ROOT_STATIC() };
struct BaseOf1c5dab8 { NN_RUNTIME_TYPEINFO_ROOT_STATIC() };
struct BaseOf1c5db58 { NN_RUNTIME_TYPEINFO_ROOT_STATIC() };
// (0x111dd50 is counted in font_ResFontBase.cpp)
class ResFontBase : public Font { public: NN_RUNTIME_TYPEINFO(Font) };     // table 0x1c5d5d8
// 0x1126a60 _ZNK2nn4font12Table1c5dab818GetRuntimeTypeInfoEv
class Table1c5dab8 : public BaseOf1c5dab8 { public: NN_RUNTIME_TYPEINFO(BaseOf1c5dab8) };
// 0x1126b60 _ZNK2nn4font12Table1c5db5818GetRuntimeTypeInfoEv
class Table1c5db58 : public BaseOf1c5db58 { public: NN_RUNTIME_TYPEINFO(BaseOf1c5db58) };
}
}
