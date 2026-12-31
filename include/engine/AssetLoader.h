#pragma once
// Reads the files of one or more kinds. The manager finds the loader for a file by the end of its name. Names are ours.
#include <atomic>
#include <condition_variable>
#include <functional>
#include <istream>
#include <map>
#include <memory>
#include <mutex>
#include <unordered_map>
#include "engine/FixedString.h"
#include "engine/GraphicsResources.h"
#include "engine/Heap.h"
#include "lib/text_part.h"

namespace engine {

// The number of a kind of loader, the same in every run.
struct AssetId {
    bool operator==(const AssetId& other) const { return memcmp(mData, other.mData, sizeof(mData)) == 0; }
    uint8_t mData[16];
};
size_t hashId(const AssetId& id);       // 0xfbb160
struct AssetIdHash {
    size_t operator()(const AssetId& id) const { return hashId(id); }
};

struct ExtensionHash {
    size_t operator()(const FixedString<16>& text) const {
        size_t hash = 0xcbf29ce484222325;
        for (size_t i = 0; i < text.mLength; i++) hash = (hash ^ uint8_t(text.mText[i])) * 0x100000001b3;
        return hash;
    }
};

struct AssetState;
struct AssetKey;
struct AssetNames;
struct AssetData;
class AssetLoader {
public:
    virtual ~AssetLoader() {}
    virtual const AssetId& getId() const = 0;
    virtual bool unknown3() const { return false; }     // 0x95810
    virtual bool unknown4() const { return true; }      // 0x95820
    virtual TextPart getExtensions() const = 0;         // +0x28: like ".a;.b"
    virtual size_t unknown6() const { return 0; }       // 0x95850: how much of the file it wants to see first
    virtual size_t unknown7(AssetData head, AssetData archive) const;               // +0x38, 0x95860: 0x20
    virtual std::shared_ptr<AssetState> load(const AssetNames& names, const std::shared_ptr<std::istream>& stream, size_t size) const;     // +0x40, 0x95870
    virtual std::shared_ptr<AssetState> make(const AssetNames& names) const = 0;    // +0x48
};
class ShaderLoader : public AssetLoader {       // vtable 0x1c48450, size 0x38
public:
    virtual ~ShaderLoader();
    virtual const AssetId& getId() const;
    virtual TextPart getExtensions() const;
    virtual std::shared_ptr<AssetState> make(const AssetNames& names) const;
    void* mUnknown8 = nullptr;
    std::mutex mMutex{};                // +0x10
    std::condition_variable mDone{};    // +0x30
};
class TextureLoader : public AssetLoader {      // vtable 0x1c48ab8, size 8
public:
    virtual ~TextureLoader();
    virtual const AssetId& getId() const;
    virtual TextPart getExtensions() const;
    virtual std::shared_ptr<AssetState> make(const AssetNames& names) const;
};
class ModelLoader : public AssetLoader {        // vtable 0x1c490b0, size 0x40
public:
    ModelLoader();                      // 0x1048c20
    virtual ~ModelLoader();
    virtual const AssetId& getId() const;
    virtual TextPart getExtensions() const;
    virtual std::shared_ptr<AssetState> make(const AssetNames& names) const;
    uint64_t mUnknown8[7];
};

// The three kinds that are always there.
class ArchiveLoader : public AssetLoader {      // vtable 0x1c33180, size 8: ".xgar"
public:
    virtual ~ArchiveLoader();
    virtual const AssetId& getId() const;
    virtual TextPart getExtensions() const;
    virtual std::shared_ptr<AssetState> make(const AssetNames& names) const;
};
class DefaultLoader1 : public AssetLoader {     // vtable 0x1c341a8, size 8
public:
    virtual ~DefaultLoader1();
    virtual const AssetId& getId() const;
    virtual TextPart getExtensions() const;
    virtual std::shared_ptr<AssetState> make(const AssetNames& names) const;
};
class DefaultLoader2 : public AssetLoader {     // vtable 0x1c337a8, size 8
public:
    virtual ~DefaultLoader2();
    virtual const AssetId& getId() const;
    virtual TextPart getExtensions() const;
    virtual std::shared_ptr<AssetState> make(const AssetNames& names) const;
};

// Reads the files. The usual one has a buffer of 4 MB.
struct AssetKey;
class AssetReader {
public:
    virtual ~AssetReader() {}
    virtual void begin() = 0;                           // +0x10: before the first call, end after the last
    virtual void end() noexcept = 0;
    virtual bool find(AssetKey* names, const TextPart& path) = 0;                   // +0x20: fills in the names of AssetRequest from +0x60 on
    virtual std::shared_ptr<std::istream> open(const AssetKey& name) = 0;           // +0x28
};
class BufferedReader : public AssetReader {     // vtable 0x1c33808, size 0x40
public:
    explicit BufferedReader(size_t size) : mBuffer(new uint8_t[size]), mSize(size) {}
    virtual ~BufferedReader();          // 0xfca6d0
    virtual void begin();               // 0xfca750
    virtual void end() noexcept;            // 0xfca790
    virtual bool find(AssetKey* names, const TextPart& path);                       // 0xfca7c0
    virtual std::shared_ptr<std::istream> open(const AssetKey& name);               // 0xfcb700
    std::unique_ptr<uint8_t[]> mBuffer;
    size_t mSize;
    std::mutex mMutex{};                // +0x18
    std::atomic<int> mUsers{0};         // +0x38: the first one locks
};

// Something that is not there yet.
struct AssetEventAdder;
struct AssetWaitable {
    virtual ~AssetWaitable() {}
    virtual AssetEventAdder* getEvent() = 0;            // +0x10
    virtual bool isDone() const = 0;                    // +0x18
};
// How far something is. The one who waits for it can give it up.
class AssetFile;
struct AssetType;
struct AssetState : virtual AssetWaitable {
    virtual AssetEventAdder* getEvent() = 0;
    virtual bool isDone() const = 0;                    // +0x18
    virtual void unknown4() = 0;
    virtual bool isKind(const AssetType& type) const = 0;       // +0x28
    uint64_t mUnknown8[10];
    std::atomic<bool> mCancelled;       // +0x58
};

struct AssetKey {               // size 0x20
    AssetKey() : mPath(nullptr, 0) {}
    AssetKey(const std::shared_ptr<AssetFile>& archive, const TextPart& path) : mFile(archive), mPath(path) {}
    bool operator==(const AssetKey& other) const;
    void clear() {
        mFile.reset();
        mPath = TextPart(nullptr, 0);
    }
    std::shared_ptr<AssetFile> mFile;   // the archive that it is in, if any
    TextPart mPath;                     // +0x10
};

// Tells others when something is done. The second table is for those who only add themselves.
class AssetEvent;
struct AssetEventAdder {                // vtable 0x1b59698
    explicit AssetEventAdder(AssetEvent* event) : mEvent(event) {}
    ~AssetEventAdder() { mEvent = nullptr; }
    virtual bool isWaiting() const;     // 0xb0bd0
    AssetEvent* mEvent;
};
class AssetEvent {                      // vtable 0x1b59650
public:
    AssetEvent() : mAdder(this) {}
    virtual ~AssetEvent() {}             // 0xb0be0
    virtual void reset() = 0;
    virtual bool isWaiting() const = 0;
    virtual int add(const std::function<void()>& function) = 0;         // +0x20: 0 if it is done already
    virtual void unknown5() = 0;
    virtual void unknown6() = 0;
    AssetEventAdder mAdder;
};
class AssetEventList : public AssetEvent {      // vtable 0x1b59608
public:
    AssetEventList() {}
    virtual ~AssetEventList() {}
    virtual void reset();
    virtual bool isWaiting() const;
    virtual int add(const std::function<void()>& function);
    virtual void unknown5();
    virtual void unknown6();
    std::map<int, std::function<void()>> mFunctions;    // +0x18
    std::atomic<int> mNext{1};          // +0x30: 0 when it is done
    int mUnknown34 = 1;
    std::recursive_mutex mMutex;        // +0x38
};
class AssetQueueEvent : public AssetEventList {         // vtable 0x1b596b0, size 0x58: the functions run where they were added
public:
    AssetQueueEvent() {}
    virtual int add(const std::function<void()>& function);
};

struct AssetJob : virtual AssetWaitable {
    virtual std::shared_ptr<AssetState> getFile() const = 0;    // +0x20
};
class AssetPending final : public AssetJob, public std::enable_shared_from_this<AssetPending> {       // vtable 0x1c32a88, size 0xa0
public:
    explicit AssetPending(const AssetKey& key) : mKey(key) {}
    __attribute__((noinline)) virtual ~AssetPending();          // 0xfc5cd0
    void setFile(const std::shared_ptr<AssetState>& file);      // 0xfbfd00
    virtual AssetEventAdder* getEvent();
    virtual bool isDone() const { return mEvent.mNext == 0; }
    virtual std::shared_ptr<AssetState> getFile() const;
    AssetKey mKey;                      // +0x18
    std::shared_ptr<AssetState> mFile;  // +0x38
    AssetQueueEvent mEvent;             // +0x48
};

// The event of something that is there from the beginning.
class AssetNoEvent : public AssetEvent {        // vtable 0x1c20350, size 0x18
public:
    AssetNoEvent() {}
    virtual void reset();
    virtual bool isWaiting() const;
    virtual int add(const std::function<void()>& function);
    virtual void unknown5();
    virtual void unknown6();
};
struct AssetStoppable {
    virtual ~AssetStoppable() {}
    virtual void stop() = 0;
    virtual bool isStopped() const = 0;
};
struct AssetStoppableWaitable : virtual AssetWaitable, virtual AssetStoppable {};
struct AssetStoppableJob : virtual AssetJob, virtual AssetStoppableWaitable {};
struct AssetFinishedWaitable : virtual AssetWaitable {
    virtual void wait() {}
};
// A file that was there already. A type of its own: its pointer is released more often than that of AssetState.
struct AssetReadyFile : AssetState {};
// A job that was done at once.
struct AssetFinishedJob : AssetFinishedWaitable, virtual AssetStoppableJob {            // vtable 0x1c32728, size 0x48
    explicit AssetFinishedJob(const std::shared_ptr<AssetState>& file) : mFile(file, static_cast<AssetReadyFile*>(file.get())) {}
    virtual AssetEventAdder* getEvent() { return &mEvent.mAdder; }
    virtual bool isDone() const { return true; }
    virtual std::shared_ptr<AssetState> getFile() const { return mFile; }
    virtual void stop() {}
    virtual bool isStopped() const { return false; }
    AssetNoEvent mEvent;                // +0x08
    std::shared_ptr<AssetReadyFile> mFile;  // +0x20
};
struct AssetFinishedJob2 final : AssetFinishedJob {     // vtable 0x1c32288
    explicit AssetFinishedJob2(const std::shared_ptr<AssetState>& file) : AssetFinishedJob(file) {}
};
// A job that a thread does.
class AssetThreadJob final : public AssetJob {          // vtable 0x1c324d0, size 0x90
public:
    explicit AssetThreadJob(const AssetKey& key) : mKey(key) {}
    __attribute__((noinline)) virtual ~AssetThreadJob() {}
    virtual AssetEventAdder* getEvent() { return &mEvent.mAdder; }
    virtual bool isDone() const { return mEvent.mNext == 0; }
    virtual std::shared_ptr<AssetState> getFile() const { return mFile; }
    void finish(const std::shared_ptr<AssetState>& file) {
        if (isDone()) return;
        mFile = file;
        AssetEvent& event = mEvent;
        event.unknown6();
    }
    AssetQueueEvent mEvent;             // +0x08
    AssetKey mKey;                      // +0x60
    std::shared_ptr<AssetState> mFile;  // +0x80
};

// Reads from memory.
class MemoryStream : public std::istream {      // size 0xd8
public:
    explicit MemoryStream(const AssetKey& data);        // 0xfce090
    virtual ~MemoryStream();
    uint64_t mUnknowna8[6];
};

// What the one who asked for a file gets: something to wait for, or the file itself. (FileHandle in ShaderFiles.cpp)
struct AssetHandle {
    AssetHandle() {}
    AssetHandle(const std::shared_ptr<AssetPending>& pending) : mPending(pending) {}
    AssetHandle(const std::shared_ptr<AssetState>& file) : mFile(file) {}
    std::shared_ptr<AssetPending> mPending;
    std::shared_ptr<AssetState> mFile;  // +0x10
};

// Something to be loaded. They stand in lists; a list begins with one that is empty.
struct AssetRequest {           // size 0x168
    AssetRequest() : mData(), mPrevious(this), mNext(this) {}
    AssetRequest(const AssetKey& key, AssetRequest* before) : mData{key} { insertAfter(before); }
    ~AssetRequest() { unlink(); }       // 0xfb9cb0
    void unlink() {
        mNext->mPrevious = mPrevious;
        mPrevious->mNext = mNext;
        mNext = this;
        mPrevious = this;
    }
    void insertAfter(AssetRequest* other) {
        mPrevious = other;
        mNext = other->mNext;
        mNext->mPrevious = this;
        mPrevious->mNext = this;
    }
    void moveAfter(AssetRequest* other) {
        unlink();
        insertAfter(other);
    }
    void cancel() {
        std::shared_ptr<AssetState> state = mData.mState.lock();
        if (state) state->mCancelled = true;
        unlink();
    }

    struct Data {
        __attribute__((always_inline)) ~Data() {}
        AssetKey mKey;
        std::weak_ptr<AssetJob> mPending;       // +0x20
        std::weak_ptr<AssetState> mState;       // +0x30
        AssetKey mArchive;              // +0x40
        AssetKey mUnknown60[2];
        uint64_t mUnknowna0;
        AssetId mLoader;                // +0xa8
        AssetKey mUnknownb8;
        AssetKey mUnknownd8[3];
        AssetKey mUnknown138;
    } mData;
    AssetRequest* mPrevious;            // +0x158
    AssetRequest* mNext;
};
// The names that a loader gets when it makes its file.
struct AssetNames {             // size 0x80
    AssetKey mUnknown0, mKey, mArchive, mUnknown60;
};
struct AssetKeyHash { size_t operator()(const AssetKey& key) const; };

class AssetManager {            // size 0x4b8
public:
    AssetManager();                     // 0xfb9660
    ~AssetManager();                    // 0xfbba00
    static AssetManager& instance() {
        if (!sInstance) sInstance = new AssetManager();
        return *sInstance;
    }
    void add(AssetLoader* loader) {
        std::lock_guard<std::mutex> lock(mMutex);
        addNow(loader);
    }
    void remove(const AssetId& id);     // 0xfc6520
    bool addNow(AssetLoader* loader);   // 0xfba110
    void cancelAll();                   // 0xfbb5a0
    void cancel(const TextPart& path);  // 0xfc3280
    void cancelAllLocked();             // 0xfc6410
    void setUnknownf8(void* value);     // 0xfc64a0
    void addDefaultLoaders();           // 0xfb9c10
    void setReader(std::shared_ptr<AssetReader> reader);        // 0xfb9b40
    AssetHandle load(const TextPart& path);                     // 0xfbbe50
    std::shared_ptr<AssetRequest> request(const AssetKey& key, AssetHandle* handle, std::shared_ptr<AssetPending>* pending, bool again);   // 0xfbc650
    std::shared_ptr<AssetRequest> getRequest(const AssetKey& key);      // 0xfc4c30
    std::shared_ptr<AssetJob> makeJob(const AssetRequest& request, bool again);         // 0xfc05e0
    std::shared_ptr<AssetJob> startJob(AssetLoader* loader, AssetNames& names, AssetKey archive, bool again);      // 0xfc0bb0
    std::shared_ptr<AssetJob> startStream(AssetLoader* loader, const AssetNames& names, const std::shared_ptr<std::istream>& stream, size_t size, bool again);     // 0xfc0da0
    std::shared_ptr<AssetJob> startMade(AssetLoader* loader, const AssetNames& names, bool again);       // 0xfc1770
    void finish(const std::shared_ptr<AssetRequest>& request, const std::shared_ptr<AssetPending>& pending, const std::shared_ptr<AssetJob>& job);
    void read(const std::shared_ptr<AssetRequest>& request, const std::shared_ptr<AssetPending>& pending, const std::shared_ptr<AssetReader>& reader);   // 0xfbdea0

    static AssetManager* sInstance;     // 0x1cc6db8
    void* mUnknown0;
    ThreadPoolStorage mThreads1;        // +0x08
    ThreadPoolStorage mThreads2;        // +0x80
    void* mUnknownf8 = nullptr;
    std::shared_ptr<AssetReader> mReader;       // +0x100
    std::unordered_map<AssetId, AssetLoader*, AssetIdHash> mLoaders;                    // +0x110
    std::unordered_map<FixedString<16>, AssetLoader*, ExtensionHash> mByExtension;      // +0x138
    std::unordered_map<AssetKey, std::shared_ptr<AssetRequest>, AssetKeyHash> mWaiting;      // +0x160
    AssetRequest mRequests1;            // +0x188
    AssetRequest mRequests2;            // +0x2f0
    std::unique_ptr<AssetLoader> mArchiveLoader;        // +0x458
    std::unique_ptr<AssetLoader> mLoader1;
    std::unique_ptr<AssetLoader> mLoader2;
    std::mutex mMutex;                  // +0x470
    std::recursive_mutex mReaderMutex;  // +0x490
    std::atomic<int> mUnknown4b0{0};
};
static_assert(sizeof(AssetManager) == 0x4b8, "");

// Work that other threads leave for the thread that draws.
class RenderJobs : public ManagedSingleton<RenderJobs> {        // size 0x6e0, instance at 0x1cc6d98
public:
    RenderJobs();                       // 0xfac140
    ~RenderJobs();
    void run();                         // 0xfae1b0
    uint64_t mUnknown0[0xdc];
};
template <> RenderJobs::Pointer ManagedSingleton<RenderJobs>::sInstance;

}  // namespace engine
