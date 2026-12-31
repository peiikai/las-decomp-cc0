// build: lto MessageLists.cpp MessageAssets.cpp
// A message project (.msbp) as an asset: its file, the .msbt files that belong to it and their numbers by name.
#include "engine/MessageFile.h"
#include <functional>

#define USED __attribute__((used))

namespace engine {
struct MessageFilePair;
void resetPairs(MessageFilePair* first, MessageFilePair* last);     // 0x10ad4e0
void freeMessage(MessageBinary* file);      // 0x10a9be0
std::shared_ptr<MessageTexts> getMessageTexts(const AssetHandle& handle);       // 0x10adb80

// OPEN 0x10ac850 _ZN6engine14MessageProjectC1ERKNS_15MessageFileDataE: the search loop of the list exists four times in the game (needs `level: O3`), and resize must stay a call
MessageProject::MessageProject(const MessageFileData& data) : AssetBase(data), mData(data.mData), mFile(nullptr) {
    mFile = MessageProjectBinary::create(mData.mText.mText);
    int count = mFile->getSourceCount();
    mTexts.resize(count);
    mTexts.shrink_to_fit();
    for (int i = 0; i < count; ++i) {
        SharedText name = getSourceName(i);
        mNumbers.emplace(name.mText, i);
    }
}
USED void makeProjects(MessageProject* out, const MessageFileData* const* data) {
    new (&out[0]) MessageProject(*data[0]);
    new (&out[1]) MessageProject(*data[1]);
}

USED void makeRoom(MessageProject* project, size_t count) {
    project->mNumbers.rehash(count);
    project->mNumbers.rehash(count * 2);
}

static inline MessageFilePair* getFirst(MessageProject* project) { return reinterpret_cast<MessageFilePair*>(project->mTexts.data()); }
static inline MessageFilePair* getLast(MessageProject* project) { return reinterpret_cast<MessageFilePair*>(project->mTexts.data() + project->mTexts.size()); }
// 0x10ad230 _ZN6engine14MessageProjectD2Ev
MessageProject::~MessageProject() {
    resetPairs(getFirst(this), getLast(this));
    if (mFile) {
        freeMessage(mFile);
        mFile = nullptr;
    }
    mData.clear();
}
USED void useProject(MessageProject* project) { project->MessageProject::~MessageProject(); }

// Keeps a file that is there now in the list of its project; the file learns which project it belongs to.
struct MessageTextsLoaded {
    void operator()() const {
        const AssetHandle& entry = reinterpret_cast<const AssetHandle&>(mProject->mTexts[mNumber]);
        if (entry.mPending != mHandle.mPending || entry.mFile != mHandle.mFile) return;
        std::shared_ptr<MessageTexts> texts = getMessageTexts(mHandle);
        if (texts) texts->mProject = mProject;
    }
    std::shared_ptr<MessageProject> mProject;
    AssetHandle mHandle;                // +0x10
    int mNumber;                        // +0x30
};
// 0x10adaa0 _ZNSt3__110__function6__funcIN6engine18MessageTextsLoadedENS_9allocatorIS3_EEFvvEEclEv
USED void useLoaded(std::function<void()>* out, const MessageTextsLoaded& loaded) { new (out) std::function<void()>(loaded); }
}  // namespace engine
