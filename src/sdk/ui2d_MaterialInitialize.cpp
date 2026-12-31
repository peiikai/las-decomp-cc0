// level: O3 no-exceptions
// flags: -g
// nn::ui2d::Material: the pieces of the material memory get their first values. Names are guesses.
#include "sdk/ui2d_Material.h"
namespace nn { namespace ui2d {
// 0x1162160 _ZN2nn4ui2d8Material16InitializeMemoryEiiiiiiiiiiii
void Material::InitializeMemory(int textures, int texSrts, int texGens, int tevStages, int alphaCompare, int blendModes, int indirect, int projections, int fontShadow, int detailed, int combiner, int vectors) {
    MaterialBits& capacity = reinterpret_cast<MaterialBits*>(&colors + 1)[0]; MaterialBits& used = reinterpret_cast<MaterialBits*>(&colors + 1)[1];
    capacity.textures = textures; capacity.texSrts = texSrts; capacity.texGens = texGens; capacity.tevStages = tevStages; capacity.alphaCompare = alphaCompare; capacity.blendModes = blendModes; capacity.indirect = indirect; capacity.projections = projections; capacity.fontShadow = fontShadow; capacity.detailed = detailed; capacity.combiner = combiner; capacity.vectors = vectors;
    used.texSrts = texSrts; TexSrt* srts = MaterialPieces::Get<TexSrt, MaterialPieces::TexSrts>(this); for (int i = 0, count = used.texSrts; i < count; ++i) { srts[i].SetDefault(); }
    used.alphaCompare = capacity.alphaCompare; if (capacity.alphaCompare) { MaterialPieces::Get<ResAlphaCompare, MaterialPieces::AlphaCompare>(this)->SetDefault(); }
    used.blendModes = capacity.blendModes; if (used.blendModes != 0) { MaterialPieces::Get<ResBlendMode, MaterialPieces::BlendModes>(this)->SetDefault(); if (used.blendModes == 2) { MaterialPieces::Get<ResBlendMode, MaterialPieces::BlendModes>(this)[1].SetDefault(); } }
    used.indirect = capacity.indirect; if (capacity.indirect) { MaterialPieces::Get<IndirectParameter, MaterialPieces::Indirect>(this)->SetDefault(); }
    used.fontShadow = capacity.fontShadow; if (capacity.fontShadow) { MaterialPieces::Get<FontShadowParameter, MaterialPieces::FontShadow>(this)->SetDefault(); }
    used.detailed = capacity.detailed; if (capacity.detailed) { MaterialPieces::Get<DetailedCombinerParameter, MaterialPieces::Detailed>(this)->SetDefault(); for (int i = 0; i < tevStages; ++i) { MaterialPieces::Get<DetailedCombinerStage, MaterialPieces::DetailedStages>(this)[i].SetDefault(); } }
    used.combiner = capacity.combiner; if (capacity.combiner) { MaterialPieces::Get<CombinerUserParameter, MaterialPieces::Combiner>(this)->SetDefault(); }
    used.vectors = capacity.vectors; if (used.vectors != 0) { for (int i = 0; i < vectors; ++i) { MaterialPieces::Get<VectorTextureParameter, MaterialPieces::Vectors>(this)[i].time = 0.0f; MaterialPieces::Get<VectorTextureParameter, MaterialPieces::Vectors>(this)[i].SetClearColor(0.0f, 0.0f, 0.0f, 0.0f); MaterialPieces::Get<VectorTextureParameter, MaterialPieces::Vectors>(this)[i].texture = nullptr; } }
}
} }  // namespace nn::ui2d
