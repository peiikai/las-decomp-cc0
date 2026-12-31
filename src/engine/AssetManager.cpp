// build: lto ../families/lib/format_number.cpp
// level: O3
// Which loader reads which files. Names are ours.
#include "engine/AssetLoader.h"
#include "engine/WorkQueue.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

// What the compiler makes of the tables.
// 0x0fbab70 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine7AssetIdEPNS2_11AssetLoaderEEENS_22__unordered_map_hasherIS3_S6_NS2_11AssetIdHashELb1EEENS_21__unordered_map_equalIS3_S6_NS_8equal_toIS3_EELb1EEENS_9allocatorIS6_EEE4findIS3_EENS_15__hash_iteratorIPNS_11__hash_nodeIS6_PvEEEERKT_
// 0x0fbac90 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine11FixedStringILm16EEEPNS2_11AssetLoaderEEENS_22__unordered_map_hasherIS4_S7_NS2_13ExtensionHashELb1EEENS_21__unordered_map_equalIS4_S7_NS_8equal_toIS4_EELb1EEENS_9allocatorIS7_EEE4findIS4_EENS_15__hash_iteratorIPNS_11__hash_nodeIS7_PvEEEERKT_
// OPEN 0x0fbae30 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine11FixedStringILm16EEEPNS2_11AssetLoaderEEENS_22__unordered_map_hasherIS4_S7_NS2_13ExtensionHashELb1EEENS_21__unordered_map_equalIS4_S7_NS_8equal_toIS4_EELb1EEENS_9allocatorIS7_EEE8__rehashEm: lost with __release_shared 1000 6
// OPEN 0x0fbb2e0 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine7AssetIdEPNS2_11AssetLoaderEEENS_22__unordered_map_hasherIS3_S6_NS2_11AssetIdHashELb1EEENS_21__unordered_map_equalIS3_S6_NS_8equal_toIS3_EELb1EEENS_9allocatorIS6_EEE8__rehashEm: lost with __release_shared 1000 6
// 0x0fbb6d0 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine8AssetKeyENS_10shared_ptrINS2_12AssetRequestEEEEENS_22__unordered_map_hasherIS3_S7_NS2_12AssetKeyHashELb1EEENS_21__unordered_map_equalIS3_S7_NS_8equal_toIS3_EELb1EEENS_9allocatorIS7_EEE5eraseENS_21__hash_const_iteratorIPNS_11__hash_nodeIS7_PvEEEE
// 0x0fbb7b0 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine8AssetKeyENS_10shared_ptrINS2_12AssetRequestEEEEENS_22__unordered_map_hasherIS3_S7_NS2_12AssetKeyHashELb1EEENS_21__unordered_map_equalIS3_S7_NS_8equal_toIS3_EELb1EEENS_9allocatorIS7_EEE6removeENS_21__hash_const_iteratorIPNS_11__hash_nodeIS7_PvEEEE
// OPEN 0x0fba050 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine8AssetKeyENS_10shared_ptrINS2_12AssetRequestEEEEENS_22__unordered_map_hasherIS3_S7_NS2_12AssetKeyHashELb1EEENS_21__unordered_map_equalIS3_S7_NS_8equal_toIS3_EELb1EEENS_9allocatorIS7_EEE17__deallocate_nodeEPNS_16__hash_node_baseIPNS_11__hash_nodeIS7_PvEEEE: lost with __release_shared 1000 6
// 0x0fb9f70 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine8AssetKeyENS_10shared_ptrINS2_12AssetRequestEEEEENS_22__unordered_map_hasherIS3_S7_NS2_12AssetKeyHashELb1EEENS_21__unordered_map_equalIS3_S7_NS_8equal_toIS3_EELb1EEENS_9allocatorIS7_EEED2Ev
// 0x0fb9fb0 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine11FixedStringILm16EEEPNS2_11AssetLoaderEEENS_22__unordered_map_hasherIS4_S7_NS2_13ExtensionHashELb1EEENS_21__unordered_map_equalIS4_S7_NS_8equal_toIS4_EELb1EEENS_9allocatorIS7_EEED2Ev
// 0x0fba000 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine7AssetIdEPNS2_11AssetLoaderEEENS_22__unordered_map_hasherIS3_S6_NS2_11AssetIdHashELb1EEENS_21__unordered_map_equalIS3_S6_NS_8equal_toIS3_EELb1EEENS_9allocatorIS6_EEED2Ev
// 0x0fc6670 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine11FixedStringILm16EEEPNS2_11AssetLoaderEEENS_22__unordered_map_hasherIS4_S7_NS2_13ExtensionHashELb1EEENS_21__unordered_map_equalIS4_S7_NS_8equal_toIS4_EELb1EEENS_9allocatorIS7_EEE5eraseENS_21__hash_const_iteratorIPNS_11__hash_nodeIS7_PvEEEE
// 0x0fc66c0 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine11FixedStringILm16EEEPNS2_11AssetLoaderEEENS_22__unordered_map_hasherIS4_S7_NS2_13ExtensionHashELb1EEENS_21__unordered_map_equalIS4_S7_NS_8equal_toIS4_EELb1EEENS_9allocatorIS7_EEE6removeENS_21__hash_const_iteratorIPNS_11__hash_nodeIS7_PvEEEE
// 0x0fc67f0 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine7AssetIdEPNS2_11AssetLoaderEEENS_22__unordered_map_hasherIS3_S6_NS2_11AssetIdHashELb1EEENS_21__unordered_map_equalIS3_S6_NS_8equal_toIS3_EELb1EEENS_9allocatorIS6_EEE5eraseENS_21__hash_const_iteratorIPNS_11__hash_nodeIS6_PvEEEE
// 0x0fc6830 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine7AssetIdEPNS2_11AssetLoaderEEENS_22__unordered_map_hasherIS3_S6_NS2_11AssetIdHashELb1EEENS_21__unordered_map_equalIS3_S6_NS_8equal_toIS3_EELb1EEENS_9allocatorIS6_EEE6removeENS_21__hash_const_iteratorIPNS_11__hash_nodeIS6_PvEEEE
// 0x0fbbcb0 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine11FixedStringILm16EEEPNS2_11AssetLoaderEEENS_22__unordered_map_hasherIS4_S7_NS2_13ExtensionHashELb1EEENS_21__unordered_map_equalIS4_S7_NS_8equal_toIS4_EELb1EEENS_9allocatorIS7_EEE5clearEv
// 0x0fbbd80 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine7AssetIdEPNS2_11AssetLoaderEEENS_22__unordered_map_hasherIS3_S6_NS2_11AssetIdHashELb1EEENS_21__unordered_map_equalIS3_S6_NS_8equal_toIS3_EELb1EEENS_9allocatorIS6_EEE5clearEv
// 0x0fc6630 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine7AssetIdEPNS2_11AssetLoaderEEENS_22__unordered_map_hasherIS3_S6_NS2_11AssetIdHashELb1EEENS_21__unordered_map_equalIS3_S6_NS_8equal_toIS3_EELb1EEENS_9allocatorIS6_EEE14__erase_uniqueIS3_EEmRKT_

// 0x0fbb160 _ZN6engine6hashIdERKNS_7AssetIdE
USED __attribute__((noinline)) size_t hashId(const AssetId& id) {
    size_t hash = 0;
    for (size_t i = 0; i < 16; i++) hash ^= id.mData[i] + 0x9e3779b9 + (hash << 6) + (hash >> 2);
    return hash;
}

inline void assign(TextPart& to, const TextPart& from) { to.mText = from.mText; to.mLength = from.mLength; }
inline size_t find(const TextPart& text, char c, size_t from) {
    for (size_t i = from; i < text.mLength; i++) if (text.mText[i] == c) return i;
    return size_t(-1);
}
inline bool startsWith(const TextPart& text, char c) {
    if (!text.mText) throw std::invalid_argument("比較対象のいずれか、または両方が無効な参照です.");
    return text.mLength != 0 && text.mText[0] == c;
}

// A loader is left out when there is one of its kind already, or one for the same files.
// 0x0fb9cb0 _ZN6engine12AssetRequestD2Ev
// 0x0fba110 _ZN6engine12AssetManager6addNowEPNS_11AssetLoaderE
USED bool AssetManager::addNow(AssetLoader* loader) {
    if (mLoaders.find(loader->getId()) != mLoaders.end()) return false;
    TextPart extensions = loader->getExtensions();
    if (extensions.mLength == 0) return false;

    size_t count = 0;
    size_t begin = 0, end = find(extensions, ';', 0);
    do {
        TextPart name = extensions.part(begin, end - begin);
        if (name.mLength != 0) {
            if (startsWith(name, '.')) assign(name, name.part(1));
            bool known = mByExtension.find(name) != mByExtension.end();
            if (!known) count++;
            if (known) return false;
        }
        begin = end == size_t(-1) ? size_t(-1) : end + 1;
        end = find(extensions, ';', begin);
    } while (begin != size_t(-1));
    if (count == 0) return false;

    mLoaders[loader->getId()] = loader;
    begin = 0;
    end = find(extensions, ';', 0);
    do {
        TextPart name = extensions.part(begin, end - begin);
        if (startsWith(name, '.')) assign(name, name.part(1));
        mByExtension.emplace(name, loader);
        begin = end == size_t(-1) ? size_t(-1) : end + 1;
        end = find(extensions, ';', begin);
    } while (begin != size_t(-1));
    return true;
}

// The three usual ones stay.
// 0x0fc6520 _ZN6engine12AssetManager6removeERKNS_7AssetIdE
USED void AssetManager::remove(const AssetId& id) {
    std::lock_guard<std::mutex> lock(mMutex);
    if (mArchiveLoader->getId() == id || mLoader1->getId() == id || mLoader2->getId() == id) return;
    auto found = mLoaders.find(id);
    if (found == mLoaders.end()) return;
    AssetLoader* loader = found->second;
    for (auto it = mByExtension.begin(); it != mByExtension.end();) {
        if (it->second == loader) it = mByExtension.erase(it);
        else ++it;
    }
    mLoaders.erase(id);
}

static WorkThread makeThread1(int, const std::function<void()>& function) { return WorkThread(0x1402, 0x10000, function); }
static WorkThread makeThread2(int, const std::function<void()>& function) { return WorkThread(0x1302, 0x10000, function); }

// 0x0fb9aa0 _ZN6engine10makeReaderEv
std::shared_ptr<BufferedReader> makeReader() { return std::make_shared<BufferedReader>(0x400000); }

// 0x0fbb5a0 _ZN6engine12AssetManager9cancelAllEv
USED void AssetManager::cancelAll() {
    while (!mWaiting.empty()) {
        auto it = mWaiting.begin();
        std::shared_ptr<AssetRequest> request = it->second;
        if (request) request->cancel();
        mWaiting.erase(it);
    }
}

// Nothing may be under way when the reader changes.
// 0x0fb9b40 _ZN6engine12AssetManager9setReaderENSt3__110shared_ptrINS_11AssetReaderEEE
USED void AssetManager::setReader(std::shared_ptr<AssetReader> reader) {
    std::lock_guard<std::recursive_mutex> lock1(mReaderMutex);
    std::lock_guard<std::mutex> lock2(mMutex);
    cancelAll();
    mReader = reader;
}

// 0x0fc6410 _ZN6engine12AssetManager15cancelAllLockedEv
USED void AssetManager::cancelAllLocked() {
    std::lock_guard<std::recursive_mutex> lock(mReaderMutex);
    cancelAll();
}

// 0x0fc64a0 _ZN6engine12AssetManager12setUnknownf8EPv
USED void AssetManager::setUnknownf8(void* value) {
    std::lock_guard<std::recursive_mutex> lock1(mReaderMutex);
    std::lock_guard<std::mutex> lock2(mMutex);
    cancelAll();
    mUnknown4b0.load();         // most likely an assertion that is left out
    mUnknownf8 = value;
}

// 0x0fb9c10 _ZN6engine12AssetManager17addDefaultLoadersEv
USED void AssetManager::addDefaultLoaders() {
    addNow(mArchiveLoader.get());
    addNow(mLoader1.get());
    addNow(mLoader2.get());
}

// 0x0fb9660 _ZN6engine12AssetManagerC2Ev
USED AssetManager::AssetManager()
    : mThreads1(1, makeThread1), mThreads2(1, makeThread2), mArchiveLoader(new ArchiveLoader), mLoader1(new DefaultLoader1), mLoader2(new DefaultLoader2) {
    std::shared_ptr<BufferedReader> reader = makeReader();
    setReader(reader);
    addDefaultLoaders();
}

// Work that was already handed to this thread is done before the loaders go.
// 0x0fbba00 _ZN6engine12AssetManagerD2Ev
USED AssetManager::~AssetManager() {
    cancelAll();
    WorkQueue& queue = WorkQueue::current();
    while (queue.runOne()) {}
    setReader(nullptr);
    mUnknownf8 = nullptr;
    mByExtension.clear();
    mLoaders.clear();
    mArchiveLoader = nullptr;
    mLoader1 = nullptr;
    mLoader2 = nullptr;
}

}  // namespace engine
