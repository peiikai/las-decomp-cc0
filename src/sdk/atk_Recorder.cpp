// nn::atk::detail: the ring buffers that hand data of the sound thread to others: performance frames, recorded output, profiles of tasks. The names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Task.h"
#include "sdk/atk_Effect.h"
namespace nn { namespace atk { namespace detail {
namespace driver {
// 0x1119c50 _ZN2nn3atk6detail6driver17PerformanceWriter6RecordEPKvmNS_2os4TickE
void PerformanceWriter::Record(const void* data, size_t size, os::Tick begin) {
    if (writeIndex == readIndex) return;
    const int index = writeIndex; frames[index].begin = begin; memcpy(frames[index].buffer, data, size);
    const int next = index + 1; writeIndex = next >= count ? 0 : next;
}
}
class SampleRing {                                                         // 0x28 bytes
public:
    u32 Write(const s16* samples, u32 n);                                  // 0x1119cd0
    s16* buffer; UNKNOWN(8, 0xc); u32 size; std::atomic<u32> count; u32 readPosition, writePosition, p1c, channel, frame;   // 0, 0xc, 0x10, 0x18, 0x20
};
// 0x1119cd0 _ZN2nn3atk6detail10SampleRing5WriteEPKsj
u32 SampleRing::Write(const s16* samples, u32 n) {
        if (n == 0) return 0;
    {
        const u32 channels = driver::HardwareManager::GetInstance().GetOutputChannelCount(); const u32 used = driver::HardwareManager::GetInstance().rendererSampleCount * channels + count;
        const u32 rest = (size < used ? used : size) - used; n = rest < n ? rest : n; if (n == 0) return n;
    }
    const u32 channels = driver::HardwareManager::GetInstance().GetOutputChannelCount(), frames = driver::HardwareManager::GetInstance().rendererSampleCount;
    for (u32 i = 0; i != n; ++i) {
        u32 position = writePosition + channel + frame * channels; position -= position < size ? 0 : size; buffer[position] = samples[i];
        ++frame; if (frame >= frames) { frame = 0; ++channel; if (channel >= channels) {
        channel = 0; const u32 next = writePosition + frames * channels; writePosition = next - (next < size ? 0 : size); count += frames * channels;
        } }
    }
    return n;
}
class OutputRecorder {
public:
    void Write(const s16* samples, u32 n);                                 // 0x1119e00
    UNKNOWN(0, 8); volatile int state; UNKNOWN(c, 0x218); os::MessageQueueType queue; UNKNOWN(248, 0x2d0); SampleRing ring;   // 8, 0x218, 0x2d0
};
// 0x1119e00 _ZN2nn3atk6detail14OutputRecorder5WriteEPKsj
void OutputRecorder::Write(const s16* samples, u32 n) {
    if (state == 0) return; if (state != 2) return;
    ring.Write(samples, n); if (state == 0) return; os::TrySendMessageQueue(&queue, 1);
}
// 0x1119f90 _ZN2nn3atk6detail17TaskProfileLogger6RecordERKNS1_11TaskProfileE
void TaskProfileLogger::Record(const TaskProfile& profile) {
    os::LockMutex(&mutex); typedef driver::RingReader<TaskProfile> Reader;
    for (util::IntrusiveListNode* p = root.next; &root != p; p = p->next) reinterpret_cast<Reader*>(p)->Write(profile);
    os::UnlockMutex(&mutex);
}
} } }
