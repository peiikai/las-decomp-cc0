// nn::ui2d::Window, the drawing of the frame and the content. Table 0x1c855c8.
// level: O3 no-exceptions
// flags: -g
#include "sdk/ui2d_Window.h"

namespace nn { namespace ui2d {
extern const int g_Frame4Flags[4], g_Frame4Flips[6], g_Frame8Flags[8], g_Frame8Flips[6];                    // 0x170c814, 0x170c824, 0x170c894, 0x170c8b4
extern const int g_HorizontalFrameFlags[2], g_HorizontalFrameFlips[6];                                   // 0x170c83c, 0x170c844
extern const int g_HorizontalNoContentFrameFlags[2], g_HorizontalNoContentFrameFlips[6];                 // 0x170c85c, 0x170c87c

// 0x1176d00 _ZNK2nn4ui2d6Window11GetMaterialEi
Material* Window::GetMaterial(int index) const {
    GetMaterialCount();
    if (index == 0) return contentMaterial;
    const u32 which = index - 1;
    if (index <= frameCount) return frames[which].material;
    return nullptr;
}
// 0x1176d80 _ZN2nn4ui2d6Window18FindMaterialByNameEPKcb
Material* Window::FindMaterialByName(const char* text, bool recursive) {
    if (contentMaterial != nullptr && EqualsName(contentMaterial->name, text, 28)) return contentMaterial;
    for (int i = 0; i < frameCount; ++i) if (EqualsName(frames[i].material->name, text, 28)) return frames[i].material;
    if (recursive) for (auto it = children.begin(); it != children.end(); ++it) if (Material* found = it->FindMaterialByName(text, true)) return found;
    return nullptr;
}
// 0x1176e80 _ZNK2nn4ui2d6Window18FindMaterialByNameEPKcb
const Material* Window::FindMaterialByName(const char* text, bool recursive) const { return const_cast<Window*>(this)->FindMaterialByName(text, recursive); }
// 0x1176e90 _ZN2nn4ui2d6Window9CalculateERNS0_8DrawInfoERNS0_16CalculateContextEb
void Window::Calculate(DrawInfo& info, CalculateContext& context, bool force) {
    Pane::Calculate(info, context, force);
    LoadMatrix(info);
    if (SkipIfHidden()) return;
    contentMaterial->Allocate(info); contentMaterial->SetUpBlend(info);
    for (int i = 0; i < frameCount; ++i) { frames[i].material->Allocate(info); frames[i].material->SetUpBlend(info); }
    if (contentMaterial->GetConstants(info) == nullptr || contentMaterial->GetConstants2(info) == nullptr) {
        // No memory yet: only the size is counted.
        if (!info.constants->countsOnly || frameCount != 1) return;
        int count = 0;
        switch (kind) { case 0: count = 3; break; case 1: count = 1; break; case 2: count = 1; break; }
        const size_t alignment = info.graphics->constantBufferAlignment;
        for (int i = 0; i < count; ++i) info.constants->Allocate(sizeof(MaterialConstants), alignment);
        return;
    }
    switch (kind) {
    case 0: DrawAround(info); break;
    case 1: DrawHorizontal(info); break;
    case 2: DrawHorizontalNoContent(info); break;
    }
    if (HasExtension(0x11)) {
        SetUpProjections(info);
        Matrix44x projection; GetProjection(&projection);
        for (int i = 0; i < frameCount; ++i) SetIdentityView(frames[i].material->GetConstants(info), projection);
        for (u32 i = 0; i < constantOffsetCount; ++i) SetIdentityView(reinterpret_cast<MaterialConstants*>(info.constants->mapped + constantOffsets[i]), projection);
    }
    if (info.drawCallback != nullptr) info.drawCallback(info, this, info.drawUser);
}
// 0x1177180 _ZN2nn4ui2d6Window10DrawAroundERNS0_8DrawInfoE
void Window::DrawAround(DrawInfo& info) {
    WindowFrameSize frameSize;
    frameSize.left = frameSizeLeft; frameSize.right = frameSizeRight; frameSize.top = frameSizeTop; frameSize.bottom = frameSizeBottom;
    const util::Float2 base = GetVtxPos();
    switch (frameCount) {
    case 1: DrawFrame1(info, base, frames, frameSize, globalAlpha); break;
    case 4: DrawFrame4(info, base, frames, frameSize, globalAlpha); break;
    case 8: DrawFrame8(info, base, frames, frameSize, globalAlpha); break;
    }
    if (hidesContent) return;
    Material* material = contentMaterial;
    int vertexFlags = 0;
    if (material->usesVertexColor || HasVertexColor()) {
        material->SetUp(info, globalAlpha, false, true, globalMatrix, size, GetExtUserDataArray(), GetExtUserDataCount());
        if (usesShaderFrame) { contentMaterial->GetConstants(info)->SetFrameSize(size, frameSize); SetConstantColors(contentMaterial->GetConstants(info)); vertexFlags = 0xd00; }
        else SetConstantColors(contentMaterial->GetConstants(info));
    } else material->SetUp(info, globalAlpha, true, true, globalMatrix, size, GetExtUserDataArray(), GetExtUserDataCount());
    contentMaterial->GetConstants(info)->vertexFlags = vertexFlags;
    DrawContent(info, base, frameSize);
}
// 0x1177550 _ZN2nn4ui2d6Window14DrawHorizontalERNS0_8DrawInfoE
void Window::DrawHorizontal(DrawInfo& info) {
    WindowFrameSize frameSize;
    frameSize.left = frameSizeLeft; frameSize.right = frameSizeRight; frameSize.top = 0.0f; frameSize.bottom = 0.0f;
    SetPaneHeight(frameSizeTop);
    const util::Float2 base = GetVtxPos();
    switch (frameCount) {
    case 1: DrawHorizontalFrame1(info, base, frames, frameSize, globalAlpha); break;
    case 2: DrawHorizontalFrame2(info, base, frames, frameSize, globalAlpha); break;
    }
    if (hidesContent) return;
    Material* material = contentMaterial; const Size& paneSize = size;
    const bool hasVertexColor = material->usesVertexColor || HasVertexColor();
    material->SetUp(info, globalAlpha, !hasVertexColor, false, globalMatrix, paneSize, GetExtUserDataArray(), GetExtUserDataCount());
    if (hasVertexColor) {
        contentMaterial->GetConstants(info)->SetFrameSize(size, frameSize);
        SetConstantColors(contentMaterial->GetConstants(info));
    }
    contentMaterial->GetConstants(info)->vertexFlags = usesShaderFrame ? 0xd00 : 0;
    DrawContent(info, base, frameSize);
}
// 0x1177890 _ZN2nn4ui2d6Window23DrawHorizontalNoContentERNS0_8DrawInfoE
void Window::DrawHorizontalNoContent(DrawInfo& info) {
    WindowFrameSize frameSize;
    frameSize.right = frameSizeRight; frameSize.left = size.width - frameSize.right; frameSize.top = 0.0f; frameSize.bottom = 0.0f;
    SetPaneHeight(frameSizeTop);
    const util::Float2 base = GetVtxPos();
    switch (frameCount) {
    case 1: DrawHorizontalNoContentFrame1(info, base, frames, frameSize, globalAlpha); break;
    case 2: DrawHorizontalNoContentFrame2(info, base, frames, frameSize, globalAlpha); break;
    }
}
// 0x1177960 _ZN2nn4ui2d6Window10DrawSharedERNS0_8DrawInfoERNS_3gfx13CommandBufferE
void Window::DrawShared(DrawInfo& info, gfx::CommandBuffer& commands) {
    Material* material = frames[0].material;
    if (material->HasShader()) {
        if (info.RecordShader(material->shader, material->shaderVariation)) material->LoadShader(commands);
        info.LoadVertexState(commands);
        material->LoadC(commands, info);
        material->LoadD(commands);
        if (HasExtension(0x11)) LoadCaptureState(commands, info);
        if (constantOffsetCount != 0) {
            material->Load(info, commands); material->LoadA(commands, info); material->LoadB(commands, info);
            DrawQuads(commands, info);
            GraphicsResource* graphics = info.graphics;
            for (u32 i = 0; i < constantOffsetCount; ++i) {
                GpuAddress address; address = info.constants->addresses[info.constants->current];
                address.Offset(constantOffsets[i]);
                const ShaderInfo* shader = material->shader; const int variation = material->shaderVariation;
                commands.SetConstantBuffer(shader->constantSlots[variation], 0, &address, sizeof(MaterialConstants));
                commands.DrawIndexed(3, 1, &graphics->quadIndices, 6, 0);
            }
        } else {
            for (int i = 0; i < frameCount; ++i) {
                const Frame& frame = frames[i];
                if (!frame.material->HasShader()) continue;
                frame.material->Load(info, commands); frame.material->LoadA(commands, info); frame.material->LoadB(commands, info);
                DrawQuads(commands, info);
            }
        }
    }
    if (hidesContent) return;
    switch (kind) {
    case 0:
        contentMaterial->Load(info, commands); LoadVertices(commands, info, contentMaterial);
        if (HasExtension(0x11)) LoadCaptureState(commands, info);
        DrawQuads(commands, info);
        break;
    case 1:
        contentMaterial->Load(info, commands); contentMaterial->LoadA(commands, info); contentMaterial->LoadB(commands, info);
        DrawQuads(commands, info);
        break;
    }
}
// 0x1177c00 _ZN2nn4ui2d6Window8DrawEachERNS0_8DrawInfoERNS_3gfx13CommandBufferE
void Window::DrawEach(DrawInfo& info, gfx::CommandBuffer& commands) {
    for (int i = 0; i < frameCount; ++i) {
        const Frame& frame = frames[i]; Material* material = frame.material;
        if (!material->HasShader()) continue;
        material->Load(info, commands);
        if (info.RecordShader(material->shader, material->shaderVariation)) material->LoadShader(commands);
        info.LoadVertexState(commands);
        frame.material->LoadE(commands, info);
        if (HasExtension(0x11)) commands.SetBlendState(GetBlendState(info.graphics, 1));
        DrawQuads(commands, info);
    }
    if (hidesContent) return;
    contentMaterial->Load(info, commands); LoadVertices(commands, info, contentMaterial);
    if (HasExtension(0x11)) LoadCaptureState(commands, info);
    DrawQuads(commands, info);
}
// 0x1177d80 _ZN2nn4ui2d6Window10DrawFrame1ERNS0_8DrawInfoERKNS_4util6Float2EPKNS1_5FrameERKNS0_15WindowFrameSizeEh
void Window::DrawFrame1(DrawInfo& info, const util::Float2& base, const Frame* frames, const WindowFrameSize& frameSize, u8 alpha) {
    Material* material = frames[0].material;
    if (!material->HasShader()) return;
    if (material->usesVertexColor || HasVertexColor()) {
        material->SetUp(info, alpha, false, false, globalMatrix, size, GetExtUserDataArray(), GetExtUserDataCount());
        if (usesShaderFrame) { frames[0].material->GetConstants(info)->SetFrameSize(size, frameSize); SetConstantColors(frames[0].material->GetConstants(info)); }
    } else {
        material->SetUp(info, alpha, true, false, globalMatrix, size, GetExtUserDataArray(), GetExtUserDataCount());
        if (usesShaderFrame) frames[0].material->GetConstants(info)->SetFrameSize(size, frameSize);
    }
    util::Float2 position = base; Size quad; quad.width = size.width - frameSize.right; quad.height = frameSize.top;
    SetVertexFlags(frames[0].material, info, usesShaderFrame ? 0x813 : 0x40000813);
    DrawQuad(info, frames[0].material->GetConstants(info), position, quad);
    const size_t alignment = info.graphics->constantBufferAlignment;
    constantOffsets[0] = info.constants->Allocate(sizeof(MaterialConstants), alignment);
    if (info.constants->mapped != nullptr) {
        MaterialConstants* constants = reinterpret_cast<MaterialConstants*>(info.constants->mapped + constantOffsets[0]);
        *constants = *frames[0].material->GetConstants(info);
        constants->vertexFlags = usesShaderFrame ? 0x20923 : 0x40000000 | 0x20923;
        position.x = base.x + size.width - frameSize.right; position.y = base.y; quad.width = frameSize.right; quad.height = size.height - frameSize.bottom;
        DrawQuad(info, constants, position, quad);
    }
    constantOffsets[1] = info.constants->Allocate(sizeof(MaterialConstants), alignment);
    if (info.constants->mapped != nullptr) {
        MaterialConstants* constants = reinterpret_cast<MaterialConstants*>(info.constants->mapped + constantOffsets[1]);
        *constants = *frames[0].material->GetConstants(info);
        constants->vertexFlags = usesShaderFrame ? 0x60b17 : 0x40000000 | 0x60b17;
        position.x = base.x + frameSize.left; position.y = base.y - size.height + frameSize.bottom; quad.width = size.width - frameSize.left; quad.height = frameSize.bottom;
        DrawQuad(info, constants, position, quad);
    }
    constantOffsets[2] = info.constants->Allocate(sizeof(MaterialConstants), alignment);
    if (info.constants->mapped != nullptr) {
        MaterialConstants* constants = reinterpret_cast<MaterialConstants*>(info.constants->mapped + constantOffsets[2]);
        *constants = *frames[0].material->GetConstants(info);
        constants->vertexFlags = usesShaderFrame ? 0x40a2b : 0x40000000 | 0x40a2b;
        position.x = base.x; position.y = base.y - frameSize.top; quad.width = frameSize.left; quad.height = size.height - frameSize.top;
        DrawQuad(info, constants, position, quad);
    }
}
// OPEN 0x11783a0 _ZN2nn4ui2d6Window10DrawFrame4ERNS0_8DrawInfoERKNS_4util6Float2EPKNS1_5FrameERKNS0_15WindowFrameSizeEh: two words, the order of the two increments at the end of the loop
void Window::DrawFrame4(DrawInfo& info, const util::Float2& base, const Frame* frames, const WindowFrameSize& frameSize, u8 alpha) {
    util::Float2 positions[4]; Size quads[4];
    positions[0] = base; quads[0].width = size.width - frameSize.right; quads[0].height = frameSize.top;
    positions[1].x = base.x + size.width - frameSize.right; positions[1].y = base.y; quads[1].width = frameSize.right; quads[1].height = size.height - frameSize.bottom;
    positions[2].x = base.x; positions[2].y = base.y - frameSize.top; quads[2].width = frameSize.left; quads[2].height = size.height - frameSize.top;
    positions[3].x = base.x + frameSize.left; positions[3].y = base.y - size.height + frameSize.bottom; quads[3].width = size.width - frameSize.left; quads[3].height = frameSize.bottom;
    const bool usesShader = usesShaderFrame, sharesMaterial = oneMaterialForAll;
    const bool hasVertexColor = HasVertexColor();
    for (int i = 0; i < 4; ++i) {
        Material* material = frames[i].material;
        if (material == nullptr || !material->HasShader()) continue;
        if (hasVertexColor || material->usesVertexColor) {
            material->SetUp(info, alpha, false, false, globalMatrix, size, GetExtUserDataArray(), GetExtUserDataCount());
            if (usesShader) { frames[i].material->GetConstants(info)->SetFrameSize(size, frameSize); SetConstantColors(frames[i].material->GetConstants(info)); }
        } else {
            material->SetUp(info, alpha, true, false, globalMatrix, size, GetExtUserDataArray(), GetExtUserDataCount());
            if (usesShader) frames[i].material->GetConstants(info)->SetFrameSize(size, frameSize);
        }
        Material* target;
        if (!sharesMaterial || i == 0) target = frames[i].material;
        else {
            MaterialConstants* constants = frames[i].material->GetConstants(info);
            const MaterialConstants::Kept kept = constants->kept;
            *constants = *frames[0].material->GetConstants(info);
            constants->kept = kept;
            target = frames[i].material;
        }
        const u8 which = frames[i].textureFlip; const int flag = g_Frame4Flags[i], vertexFlags = g_Frame4Flips[which] | flag;
        SetVertexFlags(target, info, usesShader ? vertexFlags : vertexFlags | 0x40000000);
        DrawQuad(info, frames[i].material->GetConstants(info), positions[i], quads[i]);
    }
}
// 0x1178840 _ZN2nn4ui2d6Window10DrawFrame8ERNS0_8DrawInfoERKNS_4util6Float2EPKNS1_5FrameERKNS0_15WindowFrameSizeEh
void Window::DrawFrame8(DrawInfo& info, const util::Float2& base, const Frame* frames, const WindowFrameSize& frameSize, u8 alpha) {
    struct Quad { util::Float2 position; Size size; } quads[8];
    const float x = base.x, left = frameSize.left, innerX = x + left, width = size.width, y = base.y, right = frameSize.right, height = size.height, top = frameSize.top, bottom = frameSize.bottom;
    const float rightX = x + width - right, innerWidth = width - left - right, bottomY = y - height + bottom, innerHeight = height - top - bottom, innerY = y - top;
    quads[0].position.x = x; quads[0].position.y = y; quads[0].size.width = left; quads[0].size.height = top;
    quads[1].position.x = rightX; quads[1].position.y = y; quads[1].size.width = right; quads[1].size.height = top;
    quads[2].position.x = x; quads[2].position.y = bottomY; quads[2].size.width = left; quads[2].size.height = bottom;
    quads[3].position.x = rightX; quads[3].position.y = bottomY; quads[3].size.width = right; quads[3].size.height = bottom;
    quads[4].position.x = x; quads[4].position.y = innerY; quads[4].size.width = left; quads[4].size.height = innerHeight;
    quads[5].position.x = rightX; quads[5].position.y = innerY; quads[5].size.width = right; quads[5].size.height = innerHeight;
    quads[6].position.x = innerX; quads[6].position.y = y; quads[6].size.width = innerWidth; quads[6].size.height = top;
    quads[7].position.x = innerX; quads[7].position.y = bottomY; quads[7].size.width = innerWidth; quads[7].size.height = bottom;
    const bool usesShader = usesShaderFrame, sharesMaterial = oneMaterialForAll;
    const bool hasVertexColor = HasVertexColor();
    for (int i = 0; i < 8; ++i) {
        Material* material = frames[i].material;
        if (!material->HasShader()) continue;
        if (hasVertexColor || material->usesVertexColor) {
            material->SetUp(info, alpha, false, false, globalMatrix, size, GetExtUserDataArray(), GetExtUserDataCount());
            if (usesShader) { frames[i].material->GetConstants(info)->SetFrameSize(size, frameSize); SetConstantColors(frames[i].material->GetConstants(info)); }
        } else {
            material->SetUp(info, alpha, true, false, globalMatrix, size, GetExtUserDataArray(), GetExtUserDataCount());
            if (usesShader) frames[i].material->GetConstants(info)->SetFrameSize(size, frameSize);
        }
        const Material* current = frames[i].material;
        if (sharesMaterial && i != 0) {
            MaterialConstants* constants = current->GetConstants(info);
            const MaterialConstants::Kept kept = constants->kept;
            *constants = *frames[0].material->GetConstants(info);
            constants->kept = kept;
            const u8 which = frames[i].textureFlip; const int flag = g_Frame8Flags[i], vertexFlags = g_Frame8Flips[which] | flag;
            constants->vertexFlags = usesShader ? vertexFlags : vertexFlags | 0x40000000;
        } else {
            const u8 which = frames[i].textureFlip; const int flag = g_Frame8Flags[i], vertexFlags = g_Frame8Flips[which] | flag;
            SetVertexFlags(frames[i].material, info, usesShader ? vertexFlags : vertexFlags | 0x40000000);
        }
        MaterialConstants* constants = frames[i].material->GetConstants(info);
        const float quadX = quads[i].position.x, quadWidth = quads[i].size.width, quadY = quads[i].position.y, quadHeight = quads[i].size.height;
        const util::Float2 position = { quadX, quadY }; const Size quad = { quadWidth, quadHeight };
        DrawQuad(info, constants, position, quad);
    }
}
// OPEN 0x1178d10 _ZN2nn4ui2d6Window11DrawContentERNS0_8DrawInfoERKNS_4util6Float2ERKNS0_15WindowFrameSizeE: 11 words, registers of the inner width and height and the order of two loads
void Window::DrawContent(DrawInfo& info, const util::Float2& base, const WindowFrameSize& frameSize) {
    util::Float2 position = { base.x + frameSize.left, base.y - frameSize.top };
    const float width = size.width, height = size.height;
    Size quad = { width - frameSize.left - frameSize.right, height - frameSize.top - frameSize.bottom };
    if (hasInflation) {
        const float left = inflationLeft / 16.0f, right = inflationRight / 16.0f, top = inflationTop / 16.0f, bottom = inflationBottom / 16.0f;
        position.x -= left; position.y += top; quad.width += left + right; quad.height += top + bottom;
    }
    DrawQuad(info, contentMaterial->GetConstants(info), position, quad, content.texCoordCount, content.texCoords);
}
// 0x1178e10 _ZN2nn4ui2d6Window20DrawHorizontalFrame1ERNS0_8DrawInfoERKNS_4util6Float2EPKNS1_5FrameERKNS0_15WindowFrameSizeEh
void Window::DrawHorizontalFrame1(DrawInfo& info, const util::Float2& base, const Frame* frames, const WindowFrameSize& frameSize, u8 alpha) {
    Material* material = frames[0].material;
    if (!material->HasShader()) return;
    if (material->usesVertexColor || HasVertexColor()) {
        material->SetUp(info, alpha, false, false, globalMatrix, size, GetExtUserDataArray(), GetExtUserDataCount());
        SetConstantColors(frames[0].material->GetConstants(info));
        if (usesShaderFrame) frames[0].material->GetConstants(info)->SetFrameSize(size, frameSize);
    } else {
        material->SetUp(info, alpha, true, false, globalMatrix, size, GetExtUserDataArray(), GetExtUserDataCount());
        if (usesShaderFrame) frames[0].material->GetConstants(info)->SetFrameSize(size, frameSize);
    }
    SetVertexFlags(frames[0].material, info, usesShaderFrame ? 0x403 : 0x40000000 | 0x403);
    util::Float2 position = base; Size quad; quad.width = frameSize.left; quad.height = size.height;
    DrawQuad(info, frames[0].material->GetConstants(info), position, quad);
    constantOffsets[0] = info.constants->Allocate(sizeof(MaterialConstants), info.graphics->constantBufferAlignment);
    u8* const memory = info.constants->mapped + constantOffsets[0];
    if (memory == nullptr) return;
    MaterialConstants* constants = reinterpret_cast<MaterialConstants*>(memory);
    *constants = *frames[0].material->GetConstants(info);
    constants->vertexFlags = usesShaderFrame ? 0x20503 : 0x40020503;
    position.x = base.x + size.width - frameSize.right; position.y = base.y; quad.width = frameSize.right; quad.height = size.height;
    DrawQuad(info, constants, position, quad);
}
// OPEN 0x1179240 _ZN2nn4ui2d6Window20DrawHorizontalFrame2ERNS0_8DrawInfoERKNS_4util6Float2EPKNS1_5FrameERKNS0_15WindowFrameSizeEh: order of the blocks: the block of the first frame is placed right after the first drawing case, and the common drawing code before the copying code; the rest agrees
void Window::DrawHorizontalFrame2(DrawInfo& info, const util::Float2& base, const Frame* frames, const WindowFrameSize& frameSize, u8 alpha) {
    const bool hasVertexColor = HasVertexColor(), usesShader = usesShaderFrame;
    for (int i = 0; i < 2; ++i) {
        Material* material = frames[i].material;
        if (hasVertexColor || material->usesVertexColor) {
            material->SetUp(info, alpha, false, false, globalMatrix, size, GetExtUserDataArray(), GetExtUserDataCount());
            if (usesShader) { frames[i].material->GetConstants(info)->SetFrameSize(size, frameSize); SetConstantColors(frames[i].material->GetConstants(info)); }
        } else {
            material->SetUp(info, alpha, true, false, globalMatrix, size, GetExtUserDataArray(), GetExtUserDataCount());
            if (usesShader) frames[i].material->GetConstants(info)->SetFrameSize(size, frameSize);
        }
        util::Float2 position; Size quad;
        if (i == 0) { position = base; quad.width = frameSize.left; quad.height = size.height; }
        else { position.x = base.x + size.width - frameSize.right; position.y = base.y; quad.width = frameSize.right; quad.height = size.height; }
        if (i != 0 && oneMaterialForAll) {
            MaterialConstants* constants = frames[i].material->GetConstants(info);
            *constants = *frames[0].material->GetConstants(info);
            const int vertexFlags = g_HorizontalFrameFlags[i] | g_HorizontalFrameFlips[frames[i].textureFlip];
            constants->vertexFlags = usesShader ? vertexFlags : vertexFlags | 0x40000000;
            DrawQuad(info, constants, position, quad);
        } else {
            const u8 which = frames[i].textureFlip; const int flag = g_HorizontalFrameFlags[i], vertexFlags = g_HorizontalFrameFlips[which] | flag;
            SetVertexFlags(frames[i].material, info, usesShader ? vertexFlags : vertexFlags | 0x40000000);
            DrawQuad(info, frames[i].material->GetConstants(info), position, quad);
        }
        SetBlendFlags(frames[i].material, info);
    }
}
// 0x1179700 _ZN2nn4ui2d6Window29DrawHorizontalNoContentFrame1ERNS0_8DrawInfoERKNS_4util6Float2EPKNS1_5FrameERKNS0_15WindowFrameSizeEh
void Window::DrawHorizontalNoContentFrame1(DrawInfo& info, const util::Float2& base, const Frame* frames, const WindowFrameSize& frameSize, u8 alpha) {
    Material* material = frames[0].material;
    if (!material->HasShader()) return;
    if (material->usesVertexColor || HasVertexColor()) {
        material->SetUp(info, alpha, false, false, globalMatrix, size, GetExtUserDataArray(), GetExtUserDataCount());
        SetConstantColors(frames[0].material->GetConstants(info));
        if (usesShaderFrame) frames[0].material->GetConstants(info)->SetFrameSize(size, frameSize);
    } else {
        material->SetUp(info, alpha, true, false, globalMatrix, size, GetExtUserDataArray(), GetExtUserDataCount());
        if (usesShaderFrame) frames[0].material->GetConstants(info)->SetFrameSize(size, frameSize);
    }
    SetVertexFlags(frames[0].material, info, usesShaderFrame ? 0xc13 : 0x40000000 | 0xc13);
    util::Float2 position = base; Size quad; quad.width = frameSize.left; quad.height = size.height;
    DrawQuad(info, frames[0].material->GetConstants(info), position, quad);
    constantOffsets[0] = info.constants->Allocate(sizeof(MaterialConstants), info.graphics->constantBufferAlignment);
    if (info.constants->mapped == nullptr) return;
    u8* const memory = info.constants->mapped + constantOffsets[0];
    MaterialConstants* constants = reinterpret_cast<MaterialConstants*>(memory);
    *constants = *frames[0].material->GetConstants(info);
    constants->vertexFlags = usesShaderFrame ? 0x20503 : 0x40020503;
    position.x = base.x + size.width - frameSize.right; position.y = base.y; quad.width = frameSize.right; quad.height = size.height;
    DrawQuad(info, constants, position, quad);
}
// OPEN 0x1179b30 _ZN2nn4ui2d6Window29DrawHorizontalNoContentFrame2ERNS0_8DrawInfoERKNS_4util6Float2EPKNS1_5FrameERKNS0_15WindowFrameSizeEh: order of the blocks: the block of the first frame is placed right after the first drawing case, and the common drawing code before the copying code; the rest agrees
void Window::DrawHorizontalNoContentFrame2(DrawInfo& info, const util::Float2& base, const Frame* frames, const WindowFrameSize& frameSize, u8 alpha) {
    const bool hasVertexColor = HasVertexColor(), usesShader = usesShaderFrame;
    for (int i = 0; i < 2; ++i) {
        Material* material = frames[i].material;
        if (hasVertexColor || material->usesVertexColor) {
            material->SetUp(info, alpha, false, false, globalMatrix, size, GetExtUserDataArray(), GetExtUserDataCount());
            if (usesShader) { frames[i].material->GetConstants(info)->SetFrameSize(size, frameSize); SetConstantColors(frames[i].material->GetConstants(info)); }
        } else {
            material->SetUp(info, alpha, true, false, globalMatrix, size, GetExtUserDataArray(), GetExtUserDataCount());
            if (usesShader) frames[i].material->GetConstants(info)->SetFrameSize(size, frameSize);
        }
        util::Float2 position; Size quad;
        if (i == 0) { position = base; quad.width = frameSize.left; quad.height = size.height; }
        else { position.x = base.x + size.width - frameSize.right; position.y = base.y; quad.width = frameSize.right; quad.height = size.height; }
        if (i != 0 && oneMaterialForAll) {
            MaterialConstants* constants = frames[i].material->GetConstants(info);
            *constants = *frames[0].material->GetConstants(info);
            const int vertexFlags = g_HorizontalNoContentFrameFlags[i] | g_HorizontalNoContentFrameFlips[frames[i].textureFlip];
            constants->vertexFlags = usesShader ? vertexFlags : vertexFlags | 0x40000000;
            DrawQuad(info, constants, position, quad);
        } else {
            const u8 which = frames[i].textureFlip; const int flag = g_HorizontalNoContentFrameFlags[i], vertexFlags = g_HorizontalNoContentFrameFlips[which] | flag;
            SetVertexFlags(frames[i].material, info, usesShader ? vertexFlags : vertexFlags | 0x40000000);
            DrawQuad(info, frames[i].material->GetConstants(info), position, quad);
        }
        SetBlendFlags(frames[i].material, info);
    }
}
// 0x1176c80 _ZN2nn4ui2d6Window14SetVertexColorEiRKNS_4util8Unorm8x4E
void Window::SetVertexColor(int index, const util::Unorm8x4& color) { content.vertexColors[index] = color; }
inline void DeleteFrames(Window::Frame* frames, int count) {
    if (frames == nullptr) { return; } for (int i = 0; i < count; ++i) { if (Material* m = frames[i].material) { if (!(m->p49 & 1)) { m->V0(); Layout::FreeMemory(m); } } frames[i].material = nullptr; } Layout::FreeMemory(frames);
}
// 0x1176b50 _ZN2nn4ui2d6Window8FinalizeEPNS_3gfx6DeviceE
void Window::Finalize(gfx::Device* device) {
    Pane::Finalize(device); if (constantOffsets != nullptr) { Layout::FreeMemory(constantOffsets); }
    for (int i = 0; i < frameCount; ++i) { frames[i].material->Finalize(device); }
    DeleteFrames(frames, frameCount);
    if (contentMaterial != nullptr && !(contentMaterial->p49 & 1)) { contentMaterial->Finalize(device); if (Material* m = contentMaterial) { m->V0(); Layout::FreeMemory(m); } contentMaterial = nullptr; }
    reinterpret_cast<detail::TexCoordArray*>(&content.pf8)->Free();
}
struct ResWindowSizes { UNKNOWN(0, 0x54); s16 inflationLeft, inflationRight, inflationTop, inflationBottom; u16 frameSizeLeft, frameSizeRight, frameSizeTop, frameSizeBottom; };       // 0x54, 0x5c
// 0x1176780 _ZN2nn4ui2d6Window15InitializeSizesEPKNS0_14ResWindowSizesE
void Window::InitializeSizes(const ResWindowSizes* block) {
    inflationLeft = block->inflationLeft; inflationRight = block->inflationRight; inflationTop = block->inflationTop; inflationBottom = block->inflationBottom;
    if (inflationLeft != 0 || inflationRight != 0 || inflationTop != 0 || inflationBottom != 0) { hasInflation = 1; }
    switch (kind) {
    case 1: frameSizeLeft = block->frameSizeLeft; frameSizeRight = block->frameSizeRight; frameSizeTop = block->frameSizeTop; frameSizeBottom = block->frameSizeBottom; SetPaneHeight(block->frameSizeTop); break;
    case 2: frameSizeLeft = static_cast<int>(size.width) - block->frameSizeRight; frameSizeRight = block->frameSizeRight; frameSizeTop = block->frameSizeTop; frameSizeBottom = block->frameSizeBottom; SetPaneHeight(block->frameSizeTop); break;
    default: frameSizeLeft = block->frameSizeLeft; frameSizeRight = block->frameSizeRight; frameSizeTop = block->frameSizeTop; frameSizeBottom = block->frameSizeBottom; break;
    }
}
inline void AllocateFrames(Window* window, int count) {
    Window::Frame* frames = static_cast<Window::Frame*>(Layout::AllocateMemory(sizeof(Window::Frame) * count));
    if (frames != nullptr) { for (int i = 0; i < count; ++i) { new (&frames[i]) Window::Frame(); } window->frames = frames; window->frameCount = count; } else { window->frames = nullptr; }
}
inline Material* CopyMaterial(const Material* other, const Material::CopyArgs& args) { void* memory = Layout::AllocateMemory(sizeof(Material)); return memory != nullptr ? new (memory) Material(*other, args) : nullptr; }
// 0x1176850 _ZN2nn4ui2d6Window8CopyFromERKS1_PNS_3gfx6DeviceEPNS0_6LayoutEPKNS0_17RenderTargetStackE
void Window::CopyFrom(const Window& other, gfx::Device* device, Layout* layout, const RenderTargetStack* stack) {
    sizes = other.sizes;
    kind = other.kind; frameCount = other.frameCount; flags = other.flags; constantOffsetCount = 0;
    detail::TexCoordArray& coords = reinterpret_cast<detail::TexCoordArray&>(content.pf8);
    for (int i = 0; i < 4; ++i) { coords.Initialize(); content.vertexColors[i] = other.content.vertexColors[i]; }
    const int count = other.content.texCoordCount;
    if (count > 0) { coords.Reserve(count); coords.SetSize(count); for (int i = 0; i < count; ++i) { coords.SetCoord(i, static_cast<const detail::TexCoordQuad*>(other.content.texCoords)[i]); } }
    Material::CopyArgs args = { device, nullptr, layout, stack };
    contentMaterial = CopyMaterial(other.contentMaterial, args);
    const int total = frameCount; frameCount = 0; AllocateFrames(this, total);
    for (int i = 0; i < frameCount; ++i) { frames[i].textureFlip = other.frames[i].textureFlip; frames[i].material = CopyMaterial(other.frames[i].material, args); }
    if (other.constantOffsets != nullptr) {
        if (kind == 1) { constantOffsets = static_cast<u32*>(Layout::AllocateMemory(4)); constantOffsetCount = 1; } else if (kind == 2) { constantOffsets = static_cast<u32*>(Layout::AllocateMemory(4)); constantOffsetCount = 1; } else { constantOffsets = static_cast<u32*>(Layout::AllocateMemory(12)); constantOffsetCount = 3; }
    } else { constantOffsets = nullptr; }
}
struct ResWindowContent { util::Unorm8x4 vertexColors[4]; u16 material; u8 texCoordCount, padding; };       // 0, 0x10, 0x12; then the texture coordinates
struct ResWindowFrame { u16 material; u8 textureFlip, padding; };
struct ResWindow : ResPane {
    s16 inflation[4]; u16 frameSizes[4]; u8 frameCount, oneMaterialForAll : 1, usesShaderFrame : 1, kind : 2, hidesContent : 1, : 3, padding[2]; u32 contentOffset, frameOffsetsOffset;       // 0x54, 0x5c, 0x64, 0x65, 0x68, 0x6c
    const ResWindowContent* GetContent() const { return reinterpret_cast<const ResWindowContent*>(reinterpret_cast<const u8*>(this) + contentOffset); }
    const u32* GetFrameOffsets() const { return reinterpret_cast<const u32*>(reinterpret_cast<const u8*>(this) + frameOffsetsOffset); }
    const ResWindowFrame* GetFrame(u32 offset) const { return reinterpret_cast<const ResWindowFrame*>(reinterpret_cast<const u8*>(this) + offset); }
};
const struct ResMaterial* GetMaterialBlock(const BuildResSet* resources, u16 index);         // 0x1151b10
namespace vg { size_t GetAlignedSize(gfx::Device* device, int access, size_t size); }        // 0x1174910
inline Material* NewMaterial(BuildResult* result, gfx::Device* device, const ResMaterial* block, const ResMaterial* own, const BuildArgSet& args) { void* p = Layout::AllocateMemory(sizeof(Material)); return p != nullptr ? new (p) Material(result, device, block, own, args) : nullptr; }
// 0x11761f0 _ZN2nn4ui2d6WindowC2EPNS0_11BuildResultEPNS_3gfx6DeviceEPKNS0_9ResWindowES9_RKNS0_11BuildArgSetE
Window::Window(BuildResult* result, gfx::Device* device, const ResWindow* block, const ResWindow* own, const BuildArgSet& args) : Pane(result, device, block, args) {
    kind = 0; flags = 0; constantOffsets = nullptr; constantOffsetCount = 0; memset(&sizes, 0, sizeof(sizes));
    detail::TexCoordArray& coords = reinterpret_cast<detail::TexCoordArray&>(content.pf8);
    for (int i = 0; i < 4; ++i) { coords.Initialize(); reinterpret_cast<u32&>(content.vertexColors[i]) = 0xffffffff; }
    kind = 0; frameCount = 0; flags = 0; constantOffsetCount = 0; frames = nullptr; contentMaterial = nullptr; constantOffsets = nullptr;
    const ResWindow* source; if (own != nullptr && args.materialUsage == 0) { source = own; } else { source = block; }
    kind = source->kind; if (source->usesShaderFrame) { usesShaderFrame = 1; } if (source->oneMaterialForAll) { oneMaterialForAll = 1; } if (source->hidesContent) { hidesContent = 1; }
    const ResWindowContent* from = source->GetContent(); u32 count = from->texCoordCount; if (count > 3) { count = 3; }
    if (count > 0) { coords.Reserve(count); }
    InitializeSizes(reinterpret_cast<const ResWindowSizes*>(source));
    for (int i = 0; i < 4; ++i) { content.vertexColors[i] = from->vertexColors[i]; }
    if (count > 0 && content.pf8 != 0) { coords.Copy(from + 1, count); }
    {
        const ResMaterial* resource = GetMaterialBlock(args.ownResources, block->GetContent()->material); const ResMaterial* ownResource = own != nullptr ? GetMaterialBlock(args.resources, own->GetContent()->material) : nullptr;
        contentMaterial = NewMaterial(result, device, resource, ownResource, args); contentMaterial->BuildCaptures(result, device, args);
    }
    frameCount = 0; frames = nullptr;
    const int total = source->frameCount; if (total > 0) {
        frameCount = 0; AllocateFrames(this, total);
        const u32* sourceOffsets = source->GetFrameOffsets(); const u32* blockOffsets = block->GetFrameOffsets(); const u32* ownOffsets = own != nullptr ? own->GetFrameOffsets() : nullptr;
        for (int i = 0; i < frameCount; ++i) {
            frames[i].textureFlip = source->GetFrame(sourceOffsets[i])->textureFlip;
            const ResMaterial* resource = i < block->frameCount ? GetMaterialBlock(args.ownResources, block->GetFrame(blockOffsets[i])->material) : nullptr; const ResMaterial* ownResource = own != nullptr ? GetMaterialBlock(args.resources, own->GetFrame(ownOffsets[i])->material) : nullptr;
            frames[i].material = NewMaterial(result, device, resource, ownResource, args); frames[i].material->BuildCaptures(result, device, args);
        }
        if (source->frameCount == 1) {
            if (kind == 1 || kind == 2) { constantOffsets = static_cast<u32*>(Layout::AllocateMemory(4)); constantOffsetCount = 1; } else { constantOffsets = static_cast<u32*>(Layout::AllocateMemory(12)); constantOffsetCount = 3; }
            if (result != nullptr) { result->memorySize += vg::GetAlignedSize(device, 0x10, sizeof(MaterialConstants)) * constantOffsetCount; }
        }
    }
}
} }
