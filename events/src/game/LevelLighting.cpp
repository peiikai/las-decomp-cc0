// The object that sets the values of the post processing passes of a level.
#include <algorithm>
#include "game/ToneMap.h"

using namespace engine;

template <class Pass> static Pass* findPass(Renderer& renderer) {
    PostProcessPass* passes = typeCast<PostProcessPass>(renderer.pass(PostProcessPass::ID));
    return static_cast<Pass*>(passes->find(Pass::ID));
}

// 0x1056040 _ZN13LevelLighting4fadeEv
PostProcessFade* LevelLighting::fade() {
    std::shared_ptr<Renderer> renderer = mRenderer.lock();
    if (!renderer) return nullptr;
    return findPass<PostProcessFade>(*renderer);
}

// 0x10566f0 _ZN13LevelLighting4ssaoEv
PostProcessSsao* LevelLighting::ssao() {
    std::shared_ptr<Renderer> renderer = mRenderer.lock();
    if (!renderer) return nullptr;
    return findPass<PostProcessSsao>(*renderer);
}

// 0x1056840 _ZN13LevelLighting12depthOfFieldEv
PostProcessDepthOfField* LevelLighting::depthOfField() {
    std::shared_ptr<Renderer> renderer = mRenderer.lock();
    if (!renderer) return nullptr;
    return findPass<PostProcessDepthOfField>(*renderer);
}

// 0x1056990 _ZN13LevelLighting15setDepthOfFieldERK12DepthOfField
void LevelLighting::setDepthOfField(const DepthOfField& values) {
    if (mIsLocked) return;
    PostProcessDepthOfField* pass = depthOfField();
    if (pass == nullptr) return;
    pass->_950 = values._00;
    pass->_580[0] = values._04[0];
    pass->_580[1] = values._04[1];
    pass->_580[2] = values._04[2];
    pass->_580[3] = values._04[3];
    pass->_580[4] = values._04[4];
    pass->_580[5] = values._04[5];
    pass->_580[6] = values._04[6];
    pass->_580[7] = values._04[7];
    pass->_630.SetX(values._24[0]);
    pass->_630.SetY(values._24[1]);
    pass->_690[0] = values._2c[0];
    pass->_690[1] = values._2c[1];
    pass->_640[0] = values._34[0];
    pass->_640[1] = values._34[1];
    pass->_640[2] = values._34[2];
    pass->_640[3] = values._34[3];
    pass->_6a0[0] = values._44[0];
    pass->_6a0[1] = values._44[1];
    pass->_6a0[2] = values._44[2];
    pass->_6a0[3] = values._44[3] > 0.01f ? values._44[3] : 0.01f;
    pass->_5b8 = values._54;
    pass->_5f8 = values._54;
}

// 0x1056aa0 _ZNK13LevelLighting15getDepthOfFieldEP12DepthOfField
void LevelLighting::getDepthOfField(DepthOfField* values) const {
    PostProcessDepthOfField* pass = depthOfField();
    if (pass == nullptr) return;
    values->_00 = pass->_950;
    values->_04[0] = pass->_580[0];
    values->_04[1] = pass->_580[1];
    values->_04[2] = pass->_580[2];
    values->_04[3] = pass->_580[3];
    values->_04[4] = pass->_580[4];
    values->_04[5] = pass->_580[5];
    values->_04[6] = pass->_580[6];
    values->_04[7] = pass->_580[7];
    values->_24[0] = pass->_630.GetX();
    values->_24[1] = pass->_630.GetY();
    values->_2c[0] = pass->_690[0];
    values->_2c[1] = pass->_690[1];
    values->_34[0] = pass->_640[0];
    values->_34[1] = pass->_640[1];
    values->_34[2] = pass->_640[2];
    values->_34[3] = pass->_640[3];
    values->_44[0] = pass->_6a0[0];
    values->_44[1] = pass->_6a0[1];
    values->_44[2] = pass->_6a0[2];
    values->_44[3] = pass->_6a0[3];
    values->_54 = pass->_5b8;
}

// 0x1056b80 _ZNK13LevelLighting12depthOfFieldEv
PostProcessDepthOfField* LevelLighting::depthOfField() const {
    std::shared_ptr<Renderer> renderer = mRenderer.lock();
    if (!renderer) return nullptr;
    return findPass<PostProcessDepthOfField>(*renderer);
}

// 0x1056cd0 _ZNK13LevelLighting11colorFilterEv
PostProcessColorFilter* LevelLighting::colorFilter() const {
    std::shared_ptr<Renderer> renderer = mRenderer.lock();
    if (!renderer) return nullptr;
    return findPass<PostProcessColorFilter>(*renderer);
}

// 0x1056e20 _ZNK13LevelLighting10getToneMapEP7ToneMap
void LevelLighting::getToneMap(ToneMap* toneMap) const {
    PostProcessColorFilter* filter = nullptr;
    if (std::shared_ptr<Renderer> renderer = mRenderer.lock()) filter = findPass<PostProcessColorFilter>(*renderer);
    if (filter == nullptr) return;
    toneMap->_00 = filter->_4c0;
    toneMap->_04 = filter->_4d8;
    toneMap->mExposure = filter->mExposure;
    toneMap->_0c = filter->_3d0;
    toneMap->_10 = filter->_3a0;
    toneMap->_14 = filter->_3d8;
    toneMap->_18 = filter->_3a4;
    toneMap->_1c = filter->_3a8;
}

// 0x1056fb0 _ZN13LevelLighting15setBloomEnabledEb
void LevelLighting::setBloomEnabled(bool enabled) {
    PostProcessPass21* old = nullptr;
    if (std::shared_ptr<Renderer> renderer = mRenderer.lock()) old = findPass<PostProcessPass21>(*renderer);
    if (old) old->setEnabled(enabled);
    if (PostProcessBloom* pass = bloom()) pass->setEnabled(enabled);
}

// 0x1057120 _ZN13LevelLighting5bloomEv
PostProcessBloom* LevelLighting::bloom() {
    std::shared_ptr<Renderer> renderer = mRenderer.lock();
    if (!renderer) return nullptr;
    return findPass<PostProcessBloom>(*renderer);
}
