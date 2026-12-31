// nn::g3d: connects shading models and materials by the names of their options and parameters. Names after nn::g3d.
// level: O3 no-exceptions
// flags: -g
#include "sdk/g3d_Shader.h"
namespace nn { namespace g3d {
struct ShaderUtility { static void InitializeShaderKey(ShadingModelObj* shadingModel, const ResShaderAssign* assign); static void BindShaderParam(ResMaterial* material, const ResShadingModel* shadingModel); };
// 0x113da00 _ZN2nn3g3d13ShaderUtility19InitializeShaderKeyEPNS0_15ShadingModelObjEPKNS0_15ResShaderAssignE
void ShaderUtility::InitializeShaderKey(ShadingModelObj* shadingModel, const ResShaderAssign* assign) {
    shadingModel->ClearStaticKey();
    for (int i = 0, count = assign->GetStaticOptionCount(); i < count; ++i) {
        const char* name = assign->GetStaticOptionName(i); const int option = ResDic::FindIndex(shadingModel->resource->staticOptionDic, name); if (option >= 0) { const char* value = assign->GetStaticOption(i); const int choice = ResDic::FindIndex(shadingModel->resource->GetStaticOption(option)->choiceDic, value); if (choice >= 0) { shadingModel->WriteStaticKey(option, choice); } }
    }
}
// 0x113dca0 _ZN2nn3g3d13ShaderUtility15BindShaderParamEPNS0_11ResMaterialEPKNS0_15ResShadingModelE
void ShaderUtility::BindShaderParam(ResMaterial* material, const ResShadingModel* shadingModel) {
    const int blockIndex = shadingModel->materialBlockIndex; if (blockIndex == -1) { material->uniformBlockSize = 0; return; }
    const ResUniformBlockVar* block = &shadingModel->uniformBlocks[blockIndex]; material->uniformBlockSize = block->size; 
    for (int i = 0, count = material->GetShaderParamCount(); i < count; ++i) { ResShaderParam* param = &material->shaderParams[i]; const ResUniformVar* var = block->FindUniform(param->name->GetData()); param->offset = var != nullptr ? var->GetOffset() : -1; }
}
} }  // namespace nn::g3d
