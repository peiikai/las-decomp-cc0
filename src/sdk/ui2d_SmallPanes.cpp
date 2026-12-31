// level: O3 no-exceptions
// flags: -g
// nn::ui2d: the constructors of the small panes. Class and member names are guesses.
#include "sdk/ui2d_SmallPanes.h"
namespace nn { namespace ui2d {
// 0x1156ad0 _ZN2nn4ui2d8BoundingC2EPKNS0_7ResPaneES4_RKNS0_11BuildArgSetE
Bounding::Bounding(const ResPane* block, const ResPane*, const BuildArgSet& args) : Pane(nullptr, nullptr, block, args) {}
// 0x1155bf0 _ZN2nn4ui2d11CapturePaneC2EPKNS0_7ResPaneES4_RKNS0_11BuildArgSetE
CapturePane::CapturePane(const ResPane* block, const ResPane*, const BuildArgSet& args) : Pane(nullptr, nullptr, block, args) {}
// 0x117d000 _ZN2nn4ui2d7ScissorC2EPKNS0_7ResPaneERKNS0_11BuildArgSetE
Scissor::Scissor(const ResPane* block, const BuildArgSet& args) : Pane(block, args) {}
// 0x117a100 _ZN2nn4ui2d13AlignmentPaneC2EPKNS0_12ResAlignmentERKNS0_11BuildArgSetE
AlignmentPane::AlignmentPane(const ResAlignment* block, const BuildArgSet& args) : Pane(block, args), kind(block->kind), margin(block->margin), extendsMargin(block->extendsMargin), flags(0) { bit1 = block->bit1; enabled = 1; }
// 0x1156b10 _ZN2nn4ui2d8BoundingC2ERKS1_
Bounding::Bounding(const Bounding& other) : Pane(other) {}
// 0x1155c30 _ZN2nn4ui2d11CapturePaneC2ERKS1_
CapturePane::CapturePane(const CapturePane& other) : Pane(other) {}
// 0x117a170 _ZN2nn4ui2d13AlignmentPaneC2ERKS1_
AlignmentPane::AlignmentPane(const AlignmentPane& other) : Pane(other), kind(other.kind), margin(other.margin), extendsMargin(other.extendsMargin), flags(other.flags) {}
} }  // namespace nn::ui2d
