// Waiting for files that are read together. Names are guesses.
#include "game/Tasks.h"

// One file on its way.
struct FileRequest {
    char _00[0x30];
    std::shared_ptr<event::UpdateTask> mRead;            // 0x30
    std::shared_ptr<event::SkippableUpdateTask> mOther;  // 0x40, used when there is no other
};

// What there is to wait for.
// 0x081d5f0 _ZNSt3__110__function6__funcIZ10fileWaitervE3$_0NS_9allocatorIS2_EEFNS_10shared_ptrI8WaitableEERKNS5_I11FileRequestEEEEclESB_
std::function<std::shared_ptr<Waitable>(const std::shared_ptr<FileRequest>&)> fileWaiter() {
    return [](const std::shared_ptr<FileRequest>& file) -> std::shared_ptr<Waitable> {
        return file->mRead ? file->mRead : file->mOther;
    };
}
