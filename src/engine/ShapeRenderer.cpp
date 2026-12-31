// build: lto GpuObject.cpp CommandList.cpp
// Draws the shapes of models, with command lists that are kept.
#include "engine/SceneModel.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

void createCommandList(GpuPtr<CommandList>* out, const nn::gfx::CommandBufferInfo& info, size_t size, size_t controlSize);     // 0xfe02a0

// 0x102eff0 _ZNK6engine13ShapeRenderer8isKindOfEPK8TypeInfo
// 0x102f020 _ZNK6engine13ShapeRenderer7getTypeEv
// 0x0fd9580 _ZN6engine13ShapeRenderer4typeEv

// 0x102ec80 _ZN6engine13ShapeRendererC2Ev
USED ShapeRenderer::ShapeRenderer() {
    for (int i = 0, count = Graphics::instance().mResources->mFrameCount; i < count; i++) {
        nn::gfx::CommandBufferInfo info{};
        info.setDefault();
        info.mQueues = 7;
        info.mUnknown3 = 0;
        info.mOneTime = true;
        Returned<GpuPtr<CommandList>> list([&](GpuPtr<CommandList>* p) { createCommandList(p, info, 0x800, 0x400); });
        list.value->reset();
        mCommandLists.push_back(std::move(list.value));
    }
    mUnknown88.clear();
}

// 0x102f040 _ZN6engine13ShapeRendererD2Ev
USED ShapeRenderer::~ShapeRenderer() { mCommandLists.clear(); }

// 0x102f1b0 _ZN6engine13ShapeRenderer4drawEPN2nn3gfx13CommandBufferEPNS_9DrawShapeE
void ShapeRenderer::draw(nn::gfx::CommandBuffer* commands, DrawShape* shape) {
    if (shape->mRecorded) {
        CommandList* list = mCommandLists[shape->mFrame].mObject;
        if (!(mRecorded & 1 << shape->mFrame)) {
            list->begin();
            record(&list->mCommands, shape);
            list->end();
            mRecorded |= 1 << shape->mFrame;
        }
        commands->copyCommands(&list->mCommands);
    } else {
        record(commands, shape);
    }
    bind(commands, shape);
    drawShape(commands, shape);
}

}  // namespace engine
