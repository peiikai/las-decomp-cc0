// nn::atk::detail::driver::ChannelManager: the notes that sound now, and the memory for them. The names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Channel.h"
namespace nn { namespace atk { namespace detail { namespace driver {
namespace { inline size_t AlignUp(size_t n, size_t a) { return (n + a - 1) & ~(a - 1); } inline size_t Max(size_t a, size_t b) { return a > b ? a : b; } }
// 0x110c340 _ZN2nn3atk6detail6driver14ChannelManager11GetInstanceEv
ChannelManager& ChannelManager::GetInstance() { static ChannelManager instance; return instance; }
// 0x110c410 _ZN2nn3atk6detail6driver14ChannelManager10InitializeEPvmiRKNS0_20OutputBusMixSettingsE
void ChannelManager::Initialize(void* buffer, size_t size, int channelCount, const OutputBusMixSettings& s) {
    if (isInitialized) return;
    const size_t bufferSize = AlignUp(OutputBusMix::GetRequiredMemorySize(s), 4); mixBufferSize = bufferSize;
    const bool isMixUsed = bufferSize != 0; const size_t poolSize = isMixUsed ? sizeof(PoolImpl) : 0;
    const size_t mixSize = isMixUsed ? sizeof(OutputBusMix) * channelCount : 0, mixBuffersSize = bufferSize * channelCount;
    const size_t channelSize = size - mixBuffersSize - mixSize - poolSize * 2;
    count = pool.CreateImpl(buffer, channelSize, sizeof(Channel), 64);
    if (bufferSize != 0) {
        char* p = static_cast<char*>(buffer) + channelSize;
        mixPool = reinterpret_cast<Pool<OutputBusMix>*>(p); new (mixPool) Pool<OutputBusMix>(); p += poolSize;
        mixPool->CreateImpl(p, mixSize, sizeof(OutputBusMix)); p += mixSize;
        mixBufferPool = reinterpret_cast<PoolImpl*>(p); new (mixBufferPool) PoolImpl(); p += poolSize;
        mixBufferPool->CreateImpl(p, mixBuffersSize, Max(OutputBusMix::GetRequiredMemorySize(s), 8));
    }
    isInitialized = true; settings = s;
}
// 0x110c540 _ZN2nn3atk6detail6driver14ChannelManager8FinalizeEv
void ChannelManager::Finalize() {
    if (!isInitialized) return;
    for (ChannelList::iterator it = list.begin(); it != list.end();) { Channel* channel = &*it; ++it; channel->Stop(); channel->CallCallback(Channel::CallbackStatus_Cancel); Free(channel); }
    if (mixPool != nullptr) { mixPool->DestroyImpl(); mixPool = nullptr; }
    if (mixBufferPool != nullptr) { mixBufferPool->DestroyImpl(); mixBufferPool = nullptr; }
    pool.DestroyImpl(); isInitialized = false;
}
// 0x110c5e0 _ZN2nn3atk6detail6driver14ChannelManager4FreeEPNS2_7ChannelE
void ChannelManager::Free(Channel* channel) {
    if (PoolImpl* bufferPool = mixBufferPool) if (mixPool != nullptr) {
        OutputBusMix* mix = channel->outputBusMix;
        if (void* buffer = mix->GetBuffer()) bufferPool->FreeImpl(buffer);
        if (mix != nullptr) mixPool->FreeImpl(mix);
    }
    list.erase(ChannelList::at(&channel->link)); pool.Free(channel);
}
// 0x110c6a0 _ZN2nn3atk6detail6driver14ChannelManager5AllocEv
Channel* ChannelManager::Alloc() {
    Channel* channel = pool.Alloc(); if (channel == nullptr) return nullptr;
    if (mixPool != nullptr) {
        OutputBusMix* mix = mixPool->Alloc();
        if (mix == nullptr) { pool.Free(channel); return nullptr; }
        void* buffer = mixBufferPool->AllocImpl();
        if (buffer == nullptr) { pool.Free(channel); mixPool->FreeImpl(mix); return nullptr; }
        mix->Initialize(buffer, mixBufferSize, settings); channel->outputBusMix = mix;
    }
    list.push_back(*channel); return channel;
}
// 0x110c780 _ZN2nn3atk6detail6driver14ChannelManager9UpdateAllEv
void ChannelManager::UpdateAll() {
    for (ChannelList::iterator it = list.begin(); it != list.end();) { Channel* channel = &*it++; channel->Update(true); if (!channel->IsActive()) { channel->CallCallback(Channel::CallbackStatus_Stopped); Free(channel); } }
}
// 0x110c810 _ZN2nn3atk6detail6driver14ChannelManager16UpdateAudioFrameEv
void ChannelManager::UpdateAudioFrame() {
    for (ChannelList::iterator it = list.begin(); it != list.end();) {
        Channel* channel = &*it++;
        if (channel->IsActive()) { if (channel->IsRun()) continue; channel->Update(true); }
        if (!channel->IsActive()) { channel->CallCallback(Channel::CallbackStatus_Stopped); Free(channel); }
    }
}
} } } }
