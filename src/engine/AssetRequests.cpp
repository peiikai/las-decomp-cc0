// build: lto AssetUsers.cpp AssetPending.cpp
// flags: -g
// level: O3
// How a file is asked for: the work is left for the threads of the manager. Names are ours.
#include "engine/WorkQueue.h"
#include "engine/AssetLoader.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

AssetKey copyText(const char* text, size_t length);     // 0x23df0: into a buffer of its own

// 0x0fbd800 _ZNSt3__110__function6__funcIZN6engine10ThreadPool7enqueueIZNS2_12AssetManager4loadERK8TextPartE3$_0EENS_6futureIvEEOT_EUlvE_NS_9allocatorISE_EEFvvEED2Ev
// 0x0fbd870 _ZNSt3__110__function6__funcIZN6engine10ThreadPool7enqueueIZNS2_12AssetManager4loadERK8TextPartE3$_0EENS_6futureIvEEOT_EUlvE_NS_9allocatorISE_EEFvvEED0Ev
// 0x0fbd8e0 _ZNKSt3__110__function6__funcIZN6engine10ThreadPool7enqueueIZNS2_12AssetManager4loadERK8TextPartE3$_0EENS_6futureIvEEOT_EUlvE_NS_9allocatorISE_EEFvvEE7__cloneEv
// 0x0fbd940 _ZNKSt3__110__function6__funcIZN6engine10ThreadPool7enqueueIZNS2_12AssetManager4loadERK8TextPartE3$_0EENS_6futureIvEEOT_EUlvE_NS_9allocatorISE_EEFvvEE7__cloneEPNS0_6__baseISH_EE
// 0x0fbd980 _ZNSt3__110__function6__funcIZN6engine10ThreadPool7enqueueIZNS2_12AssetManager4loadERK8TextPartE3$_0EENS_6futureIvEEOT_EUlvE_NS_9allocatorISE_EEFvvEE7destroyEv
// 0x0fbd9e0 _ZNSt3__110__function6__funcIZN6engine10ThreadPool7enqueueIZNS2_12AssetManager4loadERK8TextPartE3$_0EENS_6futureIvEEOT_EUlvE_NS_9allocatorISE_EEFvvEE18destroy_deallocateEv
// 0x0fbda40 _ZNSt3__110__function6__funcIZN6engine10ThreadPool7enqueueIZNS2_12AssetManager4loadERK8TextPartE3$_0EENS_6futureIvEEOT_EUlvE_NS_9allocatorISE_EEFvvEEclEv
// 0x0fbfd00 _ZN6engine12AssetPending7setFileERKNSt3__110shared_ptrINS_10AssetStateEEE
// 0x0fc00e0 _ZNSt3__110shared_ptrIN6engine12AssetPendingEEC2IS2_EERKNS_8weak_ptrIT_EENS_9enable_ifIXsr14is_convertibleIPS6_PS2_EE5valueENS3_5__natEE4typeE
// 0x0fc0150 _ZNSt3__110__function6__funcIZN6engine12AssetPending7setFileERKNS_10shared_ptrINS2_10AssetStateEEEE3$_1NS_9allocatorIS9_EEFvvEED2Ev
// 0x0fc02d0 _ZNSt3__110__function6__funcIZN6engine12AssetPending7setFileERKNS_10shared_ptrINS2_10AssetStateEEEE3$_1NS_9allocatorIS9_EEFvvEE7destroyEv
// 0x0fc0390 _ZNSt3__110__function6__funcIZN6engine12AssetPending7setFileERKNS_10shared_ptrINS2_10AssetStateEEEE3$_1NS_9allocatorIS9_EEFvvEEclEv
// 0x0fc5cd0 _ZN6engine12AssetPendingD1Ev
// 0x0fc5ce0 _ZN6engine12AssetPendingD0Ev
// 0x0fc5d10 _ZN6engine12AssetPending8getEventEv
// 0x0fc5d20 _ZNK6engine12AssetPending6isDoneEv
// 0x0fc5d40 _ZNK6engine12AssetPending7getFileEv
// 0x0fc5f70 _ZNSt3__120__shared_ptr_emplaceIN6engine12AssetPendingENS_9allocatorIS2_EEED2Ev
// 0x0fc5fa0 _ZNSt3__120__shared_ptr_emplaceIN6engine12AssetPendingENS_9allocatorIS2_EEED0Ev
// 0x0fc5fe0 _ZNSt3__120__shared_ptr_emplaceIN6engine12AssetPendingENS_9allocatorIS2_EEE16__on_zero_sharedEv
// 0x0fc5b60 _ZNSt3__110__function6__funcIZN6engine12AssetManager7requestERKNS2_8AssetKeyEPNS2_11AssetHandleEPNS_10shared_ptrINS2_12AssetPendingEEEbE3$_2NS_9allocatorISD_EEFvvEEclEv
// 0x0fbbe50 _ZN6engine12AssetManager4loadERK8TextPart
// 0x0fbda50 _ZNSt3__120__packaged_task_funcINS_6__bindIZN6engine12AssetManager4loadERK8TextPartE3$_0JEEENS_9allocatorIS8_EEFvvEED2Ev
// 0x0fbdb10 _ZNSt3__120__packaged_task_funcINS_6__bindIZN6engine12AssetManager4loadERK8TextPartE3$_0JEEENS_9allocatorIS8_EEFvvEED0Ev
// 0x0fbdbd0 _ZNSt3__120__packaged_task_funcINS_6__bindIZN6engine12AssetManager4loadERK8TextPartE3$_0JEEENS_9allocatorIS8_EEFvvEE9__move_toEPNS_20__packaged_task_baseISB_EE
// 0x0fbdcf0 _ZNSt3__120__packaged_task_funcINS_6__bindIZN6engine12AssetManager4loadERK8TextPartE3$_0JEEENS_9allocatorIS8_EEFvvEE18destroy_deallocateEv
// 0x0fbdda0 _ZNSt3__120__packaged_task_funcINS_6__bindIZN6engine12AssetManager4loadERK8TextPartE3$_0JEEENS_9allocatorIS8_EEFvvEEclEv
AssetHandle AssetManager::load(const TextPart& path) {
    std::shared_ptr<AssetPending> pending;
    AssetHandle handle;
    std::shared_ptr<AssetReader> reader;
    {
        std::lock_guard<std::mutex> lock(mMutex);
        reader = mReader;
    }
    if (!reader) return AssetHandle();
    AssetKey key(nullptr, path);
    std::shared_ptr<AssetRequest> request = this->request(key, &handle, &pending, false);
    if (!pending) return handle;
    std::weak_ptr<AssetPending> weak = pending;
    reinterpret_cast<ThreadPool&>(mThreads1).enqueue([this, request, weak, reader] { read(request, weak.lock(), reader); });
    return handle;
}

AssetEventAdder* AssetPending::getEvent() { return &mEvent.mAdder; }

inline bool AssetKey::operator==(const AssetKey& other) const {
    const char *q = other.mPath.mText, *p = mPath.mText, *end = q + other.mPath.mLength;
    bool noOther = !q, noText = !p;
    if (noOther || noText) return noOther && noText;
    if (mPath.mLength != other.mPath.mLength) return false;
    while (q < end) if (*p++ != *q++) return false;
    return true;
}
inline size_t AssetKeyHash::operator()(const AssetKey& key) const {
    size_t hash = 0xcbf29ce484222325;
    for (size_t i = 0; i < key.mPath.mLength; i++) hash = (hash ^ uint8_t(key.mPath.mText[i])) * 0x100000001b3;
    return hash;
}
static bool hasOwner(AssetKey key) { return key.mFile != nullptr; }

// OPEN 0x0fc4c30 _ZN6engine12AssetManager10getRequestERKNS_8AssetKeyE: lost with __release_shared 1000 6
// 0x0fc33c0 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine8AssetKeyENS_10shared_ptrINS2_12AssetRequestEEEEENS_22__unordered_map_hasherIS3_S7_NS2_12AssetKeyHashELb1EEENS_21__unordered_map_equalIS3_S7_NS_8equal_toIS3_EELb1EEENS_9allocatorIS7_EEE4findIS3_EENS_15__hash_iteratorIPNS_11__hash_nodeIS7_PvEEEERKT_
// 0x0fc6000 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine8AssetKeyENS_10shared_ptrINS2_12AssetRequestEEEEENS_22__unordered_map_hasherIS3_S7_NS2_12AssetKeyHashELb1EEENS_21__unordered_map_equalIS3_S7_NS_8equal_toIS3_EELb1EEENS_9allocatorIS7_EEE8__rehashEm
std::shared_ptr<AssetRequest> AssetManager::getRequest(const AssetKey& key) {
    std::lock_guard<std::recursive_mutex> lock(mReaderMutex);
    std::shared_ptr<AssetRequest> request;
    AssetKey own = key;
    auto it = mWaiting.find(own);
    if (it != mWaiting.end()) {
        request = it->second;
    } else {
        if (!hasOwner(own)) own = copyText(own.mPath.mText, own.mPath.mLength);
        request = std::make_shared<AssetRequest>(own, &mRequests2);
        mWaiting.emplace(own, request);
    }
    return request;
}

static std::shared_ptr<AssetPending> getPending(const AssetRequest& r) { std::shared_ptr<AssetJob> job = r.mData.mPending.lock(); return std::shared_ptr<AssetPending>(job, static_cast<AssetPending*>(job.get())); }
static TextPart getPath(AssetKey key) { return key.mPath; }
static bool isEmpty(AssetKey key) { return getPath(key).mText == nullptr; }

static inline void whenDone(const std::shared_ptr<AssetWaitable>& object, std::function<void()> function) {
    if (object) {
        if (!object->getEvent()->mEvent->add(function)) WorkQueue::current().post(function);
    } else {
        WorkQueue::current().post(function);
    }
}
inline void AssetManager::finish(const std::shared_ptr<AssetRequest>& request, const std::shared_ptr<AssetPending>& pending, const std::shared_ptr<AssetJob>& job) {
    std::lock_guard<std::recursive_mutex> lock(mReaderMutex);
    std::shared_ptr<AssetState> file = job->getFile();
    pending->setFile(file);
    request->mData.mState = file;
    if (!file) request->moveAfter(&mRequests2);
}
// 0x0fc3280 _ZN6engine12AssetManager6cancelERK8TextPart
void AssetManager::cancel(const TextPart& path) {
    std::lock_guard<std::recursive_mutex> lock(mReaderMutex);
    auto it = mWaiting.find(AssetKey(nullptr, path));
    if (it == mWaiting.end()) return;
    std::shared_ptr<AssetRequest> request = it->second;
    if (request) request->cancel();
    mWaiting.erase(it);
}


void AssetPending::setFile(const std::shared_ptr<AssetState>& file) {
    mFile = file;
    if (file && !file->isDone()) {
        std::shared_ptr<AssetPending> self = shared_from_this();
        whenDone(file, [self] {
            AssetEvent& event = self->mEvent;
            event.unknown6();
        });
    } else {
        AssetEvent& event = mEvent;
        event.unknown6();
    }
}
std::shared_ptr<AssetState> AssetPending::getFile() const {
    if (isDone()) return mFile;
    return nullptr;
}

// OPEN 0x0fbc650 _ZN6engine12AssetManager7requestERKNS_8AssetKeyEPNS_11AssetHandleEPNSt3__110shared_ptrINS_12AssetPendingEEEb: lost with __release_shared 1000 6
// 0x0fc5410 _ZNSt3__110shared_ptrIN6engine12AssetPendingEE11make_sharedIJNS1_8AssetKeyEEEES3_DpOT_
std::shared_ptr<AssetRequest> AssetManager::request(const AssetKey& key, AssetHandle* handle, std::shared_ptr<AssetPending>* pending, bool again) {
    std::lock_guard<std::recursive_mutex> lock(mReaderMutex);
    *handle = AssetHandle();
    *pending = nullptr;
    std::shared_ptr<AssetRequest> request = getRequest(key);
    std::shared_ptr<AssetPending> waiting = getPending(*request);
    if (waiting) { if (!waiting->isDone()) {
        *handle = AssetHandle(waiting);
        return request;
    } }
    std::shared_ptr<AssetState> file = request->mData.mState.lock();
    if (file) {
        *handle = AssetHandle(file);
        return request;
    }
    AssetKey archive = request->mData.mArchive;
    if (!isEmpty(archive)) {
        std::shared_ptr<AssetJob> job = makeJob(*request, again);
        if (job) {
            if (job->isDone()) {
                std::shared_ptr<AssetState> done = job->getFile();
                if (done) {
                    request->mData.mState = done;
                    request->moveAfter(&mRequests1);
                    *handle = AssetHandle(done);
                    return request;
                }
                request->mData.mArchive.clear();
            } else {
                std::shared_ptr<AssetPending> made = std::make_shared<AssetPending>(AssetKey(request->mData.mKey));
                *handle = AssetHandle(made);
                request->mData.mPending = handle->mPending;
                request->moveAfter(&mRequests1);
                whenDone(job, [this, request, made, job] { finish(request, made, job); });
                return request;
            }
        } else {
            request->mData.mArchive.clear();
        }
    }
    *pending = std::make_shared<AssetPending>(AssetKey(request->mData.mKey));
    *handle = AssetHandle(*pending);
    request->mData.mPending = handle->mPending;
    return request;
}

}  // namespace engine
