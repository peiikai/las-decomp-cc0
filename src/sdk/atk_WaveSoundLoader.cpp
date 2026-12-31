// nn::atk::detail::driver::WaveSoundLoader: loads the files of a wave sound on the thread for tasks. The names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_WaveSoundPlayer.h"
namespace nn { namespace atk { namespace detail { namespace driver {
// 0x1111760 _ZN2nn3atk6detail6driver15WaveSoundLoaderD2Ev
WaveSoundLoader::~WaveSoundLoader() { loadTask.event.Wait(); freeTask.event.Wait(); }
// OPEN 0x11117b0 _ZN2nn3atk6detail6driver15WaveSoundLoader10InitializeERKNS2_16WaveSoundLoadArgE: the store of the two files' zeros comes before the copy in the game (4 words)
void WaveSoundLoader::Initialize(const WaveSoundLoadArg& arg) {
    loadTask.event.Wait(); freeTask.event.Wait();
    loadTask.status = Task::Status_Free; freeTask.status = Task::Status_Free; loadTask.isSuccess = false; loadTask.arg = arg; loadTask.waveSoundFile = nullptr; loadTask.waveFile = nullptr; loadTask.slot = nullptr; loadTask.loader = &loader;
    freeTask.arg = arg; freeTask.slot = nullptr; freeTask.loader = &loader;
}
// 0x1111870 _ZN2nn3atk6detail6driver15WaveSoundLoader7TryLoadEv
bool WaveSoundLoader::TryLoad() {
    if (loadTask.slot == nullptr) { loadTask.slot = loadTask.arg.slots->Alloc(); if (loadTask.slot == nullptr) return false; }
    if (loadTask.status == Task::Status_Done || loadTask.status == Task::Status_Cancel) return true;
    if (loadTask.status == Task::Status_Free) TaskManager::GetInstance().AppendTask(&loadTask, TaskManager::Priority_Middle);
    return false;
}
// 0x11118e0 _ZN2nn3atk6detail6driver15WaveSoundLoader7IsInUseEv
bool WaveSoundLoader::IsInUse() { if (!loadTask.event.TryWait()) return true; if (!freeTask.event.TryWait()) return true; return false; }
// 0x1111930 _ZN2nn3atk6detail6driver15WaveSoundLoader8LoadTask7ExecuteERNS1_17TaskProfileLoggerE
void WaveSoundLoader::LoadTask::Execute(TaskProfileLogger&) {
    loader->Initialize(arg.archive);
        if (arg.item.file == nullptr) {
        const u32 id = arg.item.fileId;
        if (id != 0xffffffff) { if (!loader->LoadData(id, slot, FileManager::LoadFlag_WaveSound, 0)) { ReportArgument a(id); Report(0x3e9, &a); slot->state = 2; isSuccess = false; return; } arg.item.file = loader->GetFile(id); }
    }
    const void* wave = GetWaveFile(arg.item.file, arg.index, arg.archive, &static_cast<const FileManager&>(*arg.manager));
    if (wave == nullptr) {
        if (!loader->LoadWaveArchiveByWaveSoundFile(arg.item.file, arg.index, slot)) { Report(0x3ea, ReportArgument(arg.item.fileId));slot->state = 2; isSuccess = false; return; }
        wave = GetWaveFile(arg.item.file, arg.index, arg.archive, &static_cast<const FileManager&>(*loader));
    }
    waveSoundFile = arg.item.file; waveFile = wave; slot->state = 2; isSuccess = true;
}
} } } }
