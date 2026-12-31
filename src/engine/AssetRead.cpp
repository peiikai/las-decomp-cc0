// build: lto AssetReadUsers.cpp AssetBufferUsers.cpp AssetJobUsers.cpp AssetJobs.cpp AssetBuffers.cpp AssetFilePointer.cpp AssetManager.cpp
// flags: -g
// level: O3
// Reads the file of a request: from an archive, from memory or from the reader. Names are ours.
#include "engine/AssetBuffer.h"

namespace engine {

static inline AssetLoader* findLoader(AssetManager* manager, const AssetId& id) {
    std::lock_guard<std::mutex> lock(manager->mMutex);
    auto it = manager->mLoaders.find(id);
    return it != manager->mLoaders.end() ? it->second : nullptr;
}
static inline void setParts(AssetKey& to, const char* text, std::shared_ptr<AssetFile> file) {
    to.mFile = std::move(file);
    to.mPath.mText = text;
}
static inline const std::shared_ptr<AssetFile>& asFile(const std::shared_ptr<char>& memory) { return reinterpret_cast<const std::shared_ptr<AssetFile>&>(memory); }
static bool isEmpty(const AssetBuffer& bytes) { return AssetBuffer(bytes.mMemory, bytes.mData, bytes.mSize).mData == nullptr; }

struct AtEnd {
    AtEnd(std::function<void()> function) : mFunction(function) {}
    ~AtEnd() { mFunction(); }
    std::function<void()> mFunction;
};
struct ReaderUse {
    ReaderUse(const std::shared_ptr<AssetReader>& reader) : mReader(reader) { if (mReader) mReader->begin(); }
    ~ReaderUse() { if (mReader) mReader->end(); }
    std::shared_ptr<AssetReader> mReader;
};
struct JobAndData {
    std::shared_ptr<AssetJob> mJob;
    AssetBuffer mData;
};

static inline void setDone(AssetManager* manager, const std::shared_ptr<AssetRequest>& request, const std::shared_ptr<AssetState>& file) {
    request->mData.mState = file;
    request->moveAfter(&manager->mRequests1);
}
static inline void setArchive(AssetRequest& request, const std::shared_ptr<AssetFile>& file, const char* const& text, const size_t& length) {
    setParts(request.mData.mArchive, text, file);
    request.mData.mArchive.mPath.mLength = length;
}

static inline JobAndData startFromStream(AssetManager* manager, AssetLoader* loader, AssetNames& names, const std::shared_ptr<std::istream>& stream, size_t size) {
    if (loader->unknown3()) {
        std::shared_ptr<AssetJob> job = manager->startStream(loader, names, stream, size, true);
        return JobAndData{job, AssetBuffer()};
    }
    size_t headSize = loader->unknown6();
    char small[0x40];
    AssetBuffer head;
    if (headSize) {
        head = AssetBuffer::make(*manager, headSize, small);
        if (isEmpty(head)) return JobAndData();
        if (!stream->read(static_cast<char*>(head.mData), headSize)) return JobAndData();
    }
    size_t align = loader->unknown7(head, names.mUnknown60);
    AssetBuffer buffer = AssetBuffer::make(*manager, size, align);
    if (isEmpty(buffer)) return JobAndData();
    if (headSize) {
        memcpy(buffer.mData, head.mData, headSize);
        head.clear();
    }
    char* data = static_cast<char*>(buffer.mData);
    if (!stream->read(data + headSize, size - headSize)) return JobAndData();
    setParts(names.mArchive, data, asFile(buffer.mMemory));
    names.mArchive.mPath.mLength = buffer.mSize;
    std::shared_ptr<AssetJob> job = manager->startMade(loader, names, true);
    return JobAndData{job, buffer};
}

static inline std::shared_ptr<AssetState> load(AssetManager* manager, const std::shared_ptr<AssetRequest>& request, AssetRequest::Data& data, const std::shared_ptr<AssetReader>& reader, AssetLoader* loader) {
    std::shared_ptr<AssetState> file;
    AssetNames names;
    names.mUnknown0.clear();
    names.mKey.mFile = data.mUnknown60[0].mFile;
    names.mKey.mPath.mText = data.mUnknown60[0].mPath.mText;
    names.mKey.mPath.mLength = data.mUnknown60[0].mPath.mLength;
    names.mArchive.clear();
    setParts(names.mUnknown60, data.mUnknownb8.mPath.mText, data.mUnknownb8.mFile);
    names.mUnknown60.mPath.mLength = data.mUnknownb8.mPath.mLength;
    if (AssetData(data.mUnknownd8[0]).mData) {
        std::shared_ptr<AssetJob> job = manager->startJob(loader, names, data.mUnknownd8[0], true);
        if (job) file = job->getFile();
        if (file) {
            std::lock_guard<std::recursive_mutex> lock(manager->mReaderMutex);
            setArchive(*request, data.mUnknownd8[0].mFile, data.mUnknownd8[0].mPath.mText, data.mUnknownd8[0].mPath.mLength);
        }
    } else {
        std::shared_ptr<std::istream> stream = reader->open(data.mUnknown60[0]);
        if (stream) {
            JobAndData made = startFromStream(manager, loader, names, stream, data.mUnknowna0);
            std::shared_ptr<AssetJob> job = made.mJob;
            if (job) file = job->getFile();
            if (file) {
                std::lock_guard<std::recursive_mutex> lock(manager->mReaderMutex);
                setArchive(*request, asFile(made.mData.mMemory), static_cast<const char*>(made.mData.mData), made.mData.mSize);
            }
        }
    }
    if (!file) return nullptr;
    return file;
}

static inline std::shared_ptr<AssetState> readFile(AssetManager* manager, const std::shared_ptr<AssetRequest>& request, const std::shared_ptr<AssetReader>& reader) {
    AssetRequest::Data& data = request->mData;
    AssetKey* names = data.mUnknown60;
    AssetKey key = data.mKey;
    if (!reader->find(names, TextPart(key.mPath))) return nullptr;
    if (!data.mUnknownd8[1].mPath.mText) {
        AssetLoader* loader = findLoader(manager, data.mLoader);
        if (!loader) return nullptr;
        std::shared_ptr<AssetState> file = load(manager, request, data, reader, loader);
        if (!file) return nullptr;
        std::lock_guard<std::recursive_mutex> lock(manager->mReaderMutex);
        setDone(manager, request, file);
        return file;
    }
    AssetHandle handle;
    std::shared_ptr<AssetPending> pending;
    std::shared_ptr<AssetRequest> outer = manager->request(names[0], &handle, &pending, true);
    if (pending) manager->read(outer, pending, std::shared_ptr<AssetReader>(reader));
    AssetFilePointer archive = AssetFilePointer::make(handle);
    if (!archive.mFile) return nullptr;
    std::lock_guard<std::recursive_mutex> lock(manager->mReaderMutex);
    if (!AssetArchiveKey(std::move(AssetArchiveKey(request->mData.mArchive))).mText) return nullptr;
    std::shared_ptr<AssetJob> job = manager->makeJob(*request, true);
    if (!job) return nullptr;
    std::shared_ptr<AssetState> file = job->getFile();
    if (!file) return nullptr;
    setDone(manager, request, file);
    return file;
}

// OPEN 0x0fbdea0 _ZN6engine12AssetManager4readERKNSt3__110shared_ptrINS_12AssetRequestEEERKNS2_INS_12AssetPendingEEERKNS2_INS_11AssetReaderEEE
// 68 bytes too long: the slot of the key for startJob and some registers are not right.
void AssetManager::read(const std::shared_ptr<AssetRequest>& request, const std::shared_ptr<AssetPending>& pending, const std::shared_ptr<AssetReader>& reader) {
    AssetKey key = request->mData.mKey;
    if (!pending) return;
    AtEnd atEnd([pending] {
        if (!pending->isDone()) pending->setFile(nullptr);
    });
    ReaderUse use(reader);
    std::shared_ptr<AssetState> file = readFile(this, request, use.mReader);
    if (file) pending->setFile(file);
}

}  // namespace engine
