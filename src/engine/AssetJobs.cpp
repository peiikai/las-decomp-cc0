// build: lto AssetJobUsers.cpp AssetManager.cpp
// flags: -g
// level: O3
// How the archive of a file is read before the file itself. Names are ours.
#include "engine/AssetLoader.h"
#include "engine/WorkQueue.h"

namespace engine {

static inline AssetLoader* findLoader(AssetManager* manager, const AssetId& id) {
    std::lock_guard<std::mutex> lock(manager->mMutex);
    auto it = manager->mLoaders.find(id);
    return it != manager->mLoaders.end() ? it->second : nullptr;
}
static inline void set(AssetKey& to, AssetKey key) { to = std::move(key); }
static inline void setParts(AssetKey& to, const char* text, std::shared_ptr<AssetFile> file) {
    to.mFile = std::move(file);
    to.mPath.mText = text;
}

// 0x0fc2390 _ZNSt3__120__packaged_task_funcINS_6__bindIZN6engine12AssetManager9startMadeEPNS2_11AssetLoaderERKNS2_10AssetNamesEbE3$_1JEEENS_9allocatorISA_EEFvvEED2Ev
// 0x0fc23a0 _ZNSt3__120__packaged_task_funcINS_6__bindIZN6engine12AssetManager9startMadeEPNS2_11AssetLoaderERKNS2_10AssetNamesEbE3$_1JEEENS_9allocatorISA_EEFvvEED0Ev
// 0x0fc23d0 _ZNSt3__120__packaged_task_funcINS_6__bindIZN6engine12AssetManager9startMadeEPNS2_11AssetLoaderERKNS2_10AssetNamesEbE3$_1JEEENS_9allocatorISA_EEFvvEE9__move_toEPNS_20__packaged_task_baseISD_EE
// 0x0fc24e0 _ZNSt3__120__packaged_task_funcINS_6__bindIZN6engine12AssetManager9startMadeEPNS2_11AssetLoaderERKNS2_10AssetNamesEbE3$_1JEEENS_9allocatorISA_EEFvvEE7destroyEv
// 0x0fc24f0 _ZNSt3__120__packaged_task_funcINS_6__bindIZN6engine12AssetManager9startMadeEPNS2_11AssetLoaderERKNS2_10AssetNamesEbE3$_1JEEENS_9allocatorISA_EEFvvEE18destroy_deallocateEv
// 0x0fc2520 _ZNSt3__120__packaged_task_funcINS_6__bindIZN6engine12AssetManager9startMadeEPNS2_11AssetLoaderERKNS2_10AssetNamesEbE3$_1JEEENS_9allocatorISA_EEFvvEEclEv
// 0x0fc4200 _ZNSt3__120__packaged_task_funcINS_6__bindIZN6engine12AssetManager11startStreamEPNS2_11AssetLoaderERKNS2_10AssetNamesERKNS_10shared_ptrINS_13basic_istreamIcNS_11char_traitsIcEEEEEEmbE3$_0JEEENS_9allocatorISI_EEFvvEED2Ev
// 0x0fc4210 _ZNSt3__120__packaged_task_funcINS_6__bindIZN6engine12AssetManager11startStreamEPNS2_11AssetLoaderERKNS2_10AssetNamesERKNS_10shared_ptrINS_13basic_istreamIcNS_11char_traitsIcEEEEEEmbE3$_0JEEENS_9allocatorISI_EEFvvEED0Ev
// 0x0fc4240 _ZNSt3__120__packaged_task_funcINS_6__bindIZN6engine12AssetManager11startStreamEPNS2_11AssetLoaderERKNS2_10AssetNamesERKNS_10shared_ptrINS_13basic_istreamIcNS_11char_traitsIcEEEEEEmbE3$_0JEEENS_9allocatorISI_EEFvvEE9__move_toEPNS_20__packaged_task_baseISL_EE
// 0x0fc4380 _ZNSt3__120__packaged_task_funcINS_6__bindIZN6engine12AssetManager11startStreamEPNS2_11AssetLoaderERKNS2_10AssetNamesERKNS_10shared_ptrINS_13basic_istreamIcNS_11char_traitsIcEEEEEEmbE3$_0JEEENS_9allocatorISI_EEFvvEE7destroyEv
// 0x0fc4390 _ZNSt3__120__packaged_task_funcINS_6__bindIZN6engine12AssetManager11startStreamEPNS2_11AssetLoaderERKNS2_10AssetNamesERKNS_10shared_ptrINS_13basic_istreamIcNS_11char_traitsIcEEEEEEmbE3$_0JEEENS_9allocatorISI_EEFvvEE18destroy_deallocateEv
// 0x0fc43c0 _ZNSt3__120__packaged_task_funcINS_6__bindIZN6engine12AssetManager11startStreamEPNS2_11AssetLoaderERKNS2_10AssetNamesERKNS_10shared_ptrINS_13basic_istreamIcNS_11char_traitsIcEEEEEEmbE3$_0JEEENS_9allocatorISI_EEFvvEEclEv
// 0x0fc2140 _ZNSt3__110__function6__funcIZN6engine10ThreadPool7enqueueIZNS2_12AssetManager9startMadeEPNS2_11AssetLoaderERKNS2_10AssetNamesEbE3$_1EENS_6futureIvEEOT_EUlvE_NS_9allocatorISG_EEFvvEED2Ev
// 0x0fc21b0 _ZNSt3__110__function6__funcIZN6engine10ThreadPool7enqueueIZNS2_12AssetManager9startMadeEPNS2_11AssetLoaderERKNS2_10AssetNamesEbE3$_1EENS_6futureIvEEOT_EUlvE_NS_9allocatorISG_EEFvvEED0Ev
// 0x0fc2220 _ZNKSt3__110__function6__funcIZN6engine10ThreadPool7enqueueIZNS2_12AssetManager9startMadeEPNS2_11AssetLoaderERKNS2_10AssetNamesEbE3$_1EENS_6futureIvEEOT_EUlvE_NS_9allocatorISG_EEFvvEE7__cloneEv
// 0x0fc2280 _ZNKSt3__110__function6__funcIZN6engine10ThreadPool7enqueueIZNS2_12AssetManager9startMadeEPNS2_11AssetLoaderERKNS2_10AssetNamesEbE3$_1EENS_6futureIvEEOT_EUlvE_NS_9allocatorISG_EEFvvEE7__cloneEPNS0_6__baseISJ_EE
// 0x0fc22c0 _ZNSt3__110__function6__funcIZN6engine10ThreadPool7enqueueIZNS2_12AssetManager9startMadeEPNS2_11AssetLoaderERKNS2_10AssetNamesEbE3$_1EENS_6futureIvEEOT_EUlvE_NS_9allocatorISG_EEFvvEE7destroyEv
// 0x0fc2320 _ZNSt3__110__function6__funcIZN6engine10ThreadPool7enqueueIZNS2_12AssetManager9startMadeEPNS2_11AssetLoaderERKNS2_10AssetNamesEbE3$_1EENS_6futureIvEEOT_EUlvE_NS_9allocatorISG_EEFvvEE18destroy_deallocateEv
// 0x0fc2380 _ZNSt3__110__function6__funcIZN6engine10ThreadPool7enqueueIZNS2_12AssetManager9startMadeEPNS2_11AssetLoaderERKNS2_10AssetNamesEbE3$_1EENS_6futureIvEEOT_EUlvE_NS_9allocatorISG_EEFvvEEclEv
// 0x0fc3e40 _ZNSt3__110__function6__funcIZN6engine10ThreadPool7enqueueIZNS2_12AssetManager11startStreamEPNS2_11AssetLoaderERKNS2_10AssetNamesERKNS_10shared_ptrINS_13basic_istreamIcNS_11char_traitsIcEEEEEEmbE3$_0EENS_6futureIvEEOT_EUlvE_NS_9allocatorISO_EEFvvEED2Ev
// 0x0fc3eb0 _ZNSt3__110__function6__funcIZN6engine10ThreadPool7enqueueIZNS2_12AssetManager11startStreamEPNS2_11AssetLoaderERKNS2_10AssetNamesERKNS_10shared_ptrINS_13basic_istreamIcNS_11char_traitsIcEEEEEEmbE3$_0EENS_6futureIvEEOT_EUlvE_NS_9allocatorISO_EEFvvEED0Ev
// 0x0fc3f20 _ZNKSt3__110__function6__funcIZN6engine10ThreadPool7enqueueIZNS2_12AssetManager11startStreamEPNS2_11AssetLoaderERKNS2_10AssetNamesERKNS_10shared_ptrINS_13basic_istreamIcNS_11char_traitsIcEEEEEEmbE3$_0EENS_6futureIvEEOT_EUlvE_NS_9allocatorISO_EEFvvEE7__cloneEv
// 0x0fc3f80 _ZNKSt3__110__function6__funcIZN6engine10ThreadPool7enqueueIZNS2_12AssetManager11startStreamEPNS2_11AssetLoaderERKNS2_10AssetNamesERKNS_10shared_ptrINS_13basic_istreamIcNS_11char_traitsIcEEEEEEmbE3$_0EENS_6futureIvEEOT_EUlvE_NS_9allocatorISO_EEFvvEE7__cloneEPNS0_6__baseISR_EE
// 0x0fc3fc0 _ZNSt3__110__function6__funcIZN6engine10ThreadPool7enqueueIZNS2_12AssetManager11startStreamEPNS2_11AssetLoaderERKNS2_10AssetNamesERKNS_10shared_ptrINS_13basic_istreamIcNS_11char_traitsIcEEEEEEmbE3$_0EENS_6futureIvEEOT_EUlvE_NS_9allocatorISO_EEFvvEE7destroyEv
// 0x0fc4020 _ZNSt3__110__function6__funcIZN6engine10ThreadPool7enqueueIZNS2_12AssetManager11startStreamEPNS2_11AssetLoaderERKNS2_10AssetNamesERKNS_10shared_ptrINS_13basic_istreamIcNS_11char_traitsIcEEEEEEmbE3$_0EENS_6futureIvEEOT_EUlvE_NS_9allocatorISO_EEFvvEE18destroy_deallocateEv
// 0x0fc4080 _ZNSt3__110__function6__funcIZN6engine10ThreadPool7enqueueIZNS2_12AssetManager11startStreamEPNS2_11AssetLoaderERKNS2_10AssetNamesERKNS_10shared_ptrINS_13basic_istreamIcNS_11char_traitsIcEEEEEEmbE3$_0EENS_6futureIvEEOT_EUlvE_NS_9allocatorISO_EEFvvEEclEv
// 0x0fc29e0 _ZN6engine16AssetFinishedJob8getEventEv
// 0x0fc29f0 _ZNK6engine16AssetFinishedJob6isDoneEv
// 0x0fc2a00 _ZN6engine21AssetFinishedWaitable4waitEv
// 0x0fc2a10 _ZNK6engine16AssetFinishedJob7getFileEv
// 0x0fc2a40 _ZN6engine16AssetFinishedJob4stopEv
// 0x0fc2a50 _ZNK6engine16AssetFinishedJob9isStoppedEv
// 0x0fc2b90 _ZTv0_n56_NK6engine16AssetFinishedJob7getFileEv
// 0x0fc2bc0 _ZTv0_n32_N6engine16AssetFinishedJob4stopEv
// 0x0fc2bd0 _ZTv0_n40_NK6engine16AssetFinishedJob9isStoppedEv
// 0x0fc26c0 _ZN6engine14AssetThreadJobD1Ev
// 0x0fc26d0 _ZN6engine14AssetThreadJobD0Ev
// 0x0fc2700 _ZN6engine14AssetThreadJob8getEventEv
// 0x0fc2710 _ZNK6engine14AssetThreadJob6isDoneEv
// 0x0fc2730 _ZNK6engine14AssetThreadJob7getFileEv
// 0x0fc2760 _ZN6engine14AssetThreadJobD2Ev
// 0x0fc2840 _ZNSt3__120__shared_ptr_emplaceIN6engine14AssetThreadJobENS_9allocatorIS2_EEED2Ev
// 0x0fc2870 _ZNSt3__120__shared_ptr_emplaceIN6engine14AssetThreadJobENS_9allocatorIS2_EEED0Ev
// 0x0fc28b0 _ZNSt3__120__shared_ptr_emplaceIN6engine14AssetThreadJobENS_9allocatorIS2_EEE16__on_zero_sharedEv
// 0x0fc1eb0 _ZNSt3__110shared_ptrIN6engine14AssetThreadJobEE11make_sharedIJRKNS1_8AssetKeyEEEES3_DpOT_
// 0x0fc1fd0 _ZZN6engine12AssetManager9startMadeEPNS_11AssetLoaderERKNS_10AssetNamesEbEN3$_1D2Ev
// 0x0fc4580 _ZNSt3__122__compressed_pair_elemINS_6__bindIZN6engine12AssetManager11startStreamEPNS2_11AssetLoaderERKNS2_10AssetNamesERKNS_10shared_ptrINS_13basic_istreamIcNS_11char_traitsIcEEEEEEmbE3$_0JEEELi0ELb0EED2Ev
// 0x0fc43d0 _ZZN6engine12AssetManager11startStreamEPNS_11AssetLoaderERKNS_10AssetNamesERKNSt3__110shared_ptrINS6_13basic_istreamIcNS6_11char_traitsIcEEEEEEmbENK3$_0clEv
// 0x0fc4090 _ZNSt3__124__packaged_task_functionIFvvEEC2INS_6__bindIZN6engine12AssetManager11startStreamEPNS5_11AssetLoaderERKNS5_10AssetNamesERKNS_10shared_ptrINS_13basic_istreamIcNS_11char_traitsIcEEEEEEmbE3$_0JEEEEEOT_
// 0x0fc3670 _ZN6engine10ThreadPool7enqueueIZNS_12AssetManager11startStreamEPNS_11AssetLoaderERKNS_10AssetNamesERKNSt3__110shared_ptrINS8_13basic_istreamIcNS8_11char_traitsIcEEEEEEmbE3$_0EENS8_6futureIvEEOT_
// 0x0fc3cb0 _ZNSt3__110shared_ptrINS_13packaged_taskIFvvEEEE11make_sharedIJNS_6__bindIZN6engine12AssetManager11startStreamEPNS7_11AssetLoaderERKNS7_10AssetNamesERKNS0_INS_13basic_istreamIcNS_11char_traitsIcEEEEEEmbE3$_0JEEEEEES4_DpOT_
// 0x0fc3d70 _ZNSt3__15dequeINS_8functionIFvvEEENS_9allocatorIS3_EEE12emplace_backIJZN6engine10ThreadPool7enqueueIZNS8_12AssetManager11startStreamEPNS8_11AssetLoaderERKNS8_10AssetNamesERKNS_10shared_ptrINS_13basic_istreamIcNS_11char_traitsIcEEEEEEmbE3$_0EENS_6futureIvEEOT_EUlvE_EEEvDpOT_
// 0x0fc28d0 _ZN6engine17AssetFinishedJob2D1Ev
// 0x0fc2960 _ZN6engine17AssetFinishedJob2D0Ev
// 0x0fc2a60 _ZTv0_n24_N6engine17AssetFinishedJob2D1Ev
// 0x0fc2b00 _ZTv0_n24_N6engine17AssetFinishedJob2D0Ev
// 0x0fc2be0 _ZN6engine16AssetFinishedJobD1Ev
// 0x0fc2c70 _ZN6engine16AssetFinishedJobD0Ev
// 0x0fc2cf0 _ZTv0_n24_N6engine16AssetFinishedJobD1Ev
// 0x0fc2d90 _ZTv0_n24_N6engine16AssetFinishedJobD0Ev
// 0x0fc2e20 _ZNSt3__120__shared_ptr_emplaceIN6engine17AssetFinishedJob2ENS_9allocatorIS2_EEED2Ev
// 0x0fc2ec0 _ZNSt3__120__shared_ptr_emplaceIN6engine17AssetFinishedJob2ENS_9allocatorIS2_EEED0Ev
// 0x0fc4730 _ZNSt3__110shared_ptrIN6engine12MemoryStreamEE11make_sharedIJRNS1_8AssetKeyEEEES3_DpOT_
// 0x0fc47b0 _ZNSt3__110shared_ptrIN6engine12MemoryStreamEED2Ev

// 0x0fc05e0 _ZN6engine12AssetManager7makeJobERKNS_12AssetRequestEb
std::shared_ptr<AssetJob> AssetManager::makeJob(const AssetRequest& request, bool again) {
    AssetLoader* loader = findLoader(this, request.mData.mLoader);
    AssetKey archive = request.mData.mArchive;
    AssetNames names;
    set(names.mKey, request.mData.mKey);
    set(names.mUnknown0, request.mData.mUnknown138);
    set(names.mArchive, archive);
    setParts(names.mUnknown60, request.mData.mUnknownb8.mPath.mText, request.mData.mUnknownb8.mFile);
    names.mUnknown60.mPath.mLength = request.mData.mUnknownb8.mPath.mLength;
    return startJob(loader, names, archive, again);
}

// 0x0fc0bb0 _ZN6engine12AssetManager8startJobEPNS_11AssetLoaderERNS_10AssetNamesENS_8AssetKeyEb
std::shared_ptr<AssetJob> AssetManager::startJob(AssetLoader* loader, AssetNames& names, AssetKey archive, bool again) {
    if (loader->unknown3()) {
        std::shared_ptr<MemoryStream> stream = std::make_shared<MemoryStream>(archive);
        return startStream(loader, names, stream, archive.mPath.mLength, again);
    }
    setParts(names.mArchive, archive.mPath.mText, archive.mFile);
    names.mArchive.mPath.mLength = archive.mPath.mLength;
    return startMade(loader, names, again);
}

// 0x0fc0da0 _ZN6engine12AssetManager11startStreamEPNS_11AssetLoaderERKNS_10AssetNamesERKNSt3__110shared_ptrINS6_13basic_istreamIcNS6_11char_traitsIcEEEEEEmb
std::shared_ptr<AssetJob> AssetManager::startStream(AssetLoader* loader, const AssetNames& names, const std::shared_ptr<std::istream>& stream, size_t size, bool again) {
    if (again || loader->unknown4()) {
        std::lock_guard<std::recursive_mutex> lock(mReaderMutex);
        std::shared_ptr<AssetState> file = loader->load(names, stream, size);
        return std::make_shared<AssetFinishedJob2>(file);
    }
    std::shared_ptr<AssetThreadJob> job = std::make_shared<AssetThreadJob>(names.mKey);
    reinterpret_cast<ThreadPool&>(mThreads2).enqueue([job, loader, names, stream, size] {
        std::lock_guard<std::recursive_mutex> lock(AssetManager::instance().mReaderMutex);
        std::shared_ptr<AssetState> file = loader->load(names, stream, size);
        job->finish(file);
    });
    return job;
}

// 0x0fc1770 _ZN6engine12AssetManager9startMadeEPNS_11AssetLoaderERKNS_10AssetNamesEb
std::shared_ptr<AssetJob> AssetManager::startMade(AssetLoader* loader, const AssetNames& names, bool again) {
    if (again || loader->unknown4()) {
        std::lock_guard<std::recursive_mutex> lock(mReaderMutex);
        std::shared_ptr<AssetState> file = loader->make(names);
        return std::make_shared<AssetFinishedJob2>(file);
    }
    std::shared_ptr<AssetThreadJob> job = std::make_shared<AssetThreadJob>(names.mKey);
    reinterpret_cast<ThreadPool&>(mThreads2).enqueue([job, loader, names] {
        std::lock_guard<std::recursive_mutex> lock(AssetManager::instance().mReaderMutex);
        std::shared_ptr<AssetState> file = loader->make(names);
        job->finish(file);
    });
    return job;
}

}  // namespace engine
