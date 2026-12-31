// nn::ui2d: panes that add little to Pane. Class and member names are guesses.
#pragma once
#include "sdk/ui2d.h"
namespace nn { namespace ui2d {
class Bounding : public Pane { public: NN_RUNTIME_TYPEINFO(Pane) Bounding(const Bounding& other); Bounding(const ResPane* block, const ResPane* property, const BuildArgSet& args); virtual void DrawSelf(DrawInfo& info, gfx::CommandBuffer& commands); };      // table 0x1c843a8
class Scissor : public Pane { public: NN_RUNTIME_TYPEINFO(Pane) Scissor(const Scissor& other) : Pane(other) {} Scissor(const ResPane* block, const BuildArgSet& args); virtual void Draw(DrawInfo& info, gfx::CommandBuffer& commands); };      // table 0x1c857e8
struct ResAlignment : ResPane { int kind; float margin; bool extendsMargin; u8 bit1; };             // 0x54, 0x58, 0x5c
class AlignmentPane : public Pane { public: NN_RUNTIME_TYPEINFO(Pane) AlignmentPane(const AlignmentPane& other); AlignmentPane(const ResAlignment* block, const BuildArgSet& args); virtual void Calculate(DrawInfo& info, CalculateContext& context, bool force); int kind; float margin; bool extendsMargin; union { u8 flags; struct { u8 enabled : 1, bit1 : 1; }; }; };      // table 0x1c856d8
} }  // namespace nn::ui2d
