// Files that an object needs (models, textures), requested by name and kept in a map. All names are guesses; offsets are from the game.
#pragma once
#include <unordered_map>
#include "actor/Factory.h"

// A name that keeps the buffer it points into alive.
struct SharedName {
    SharedName() : mData(nullptr), mLength(0) {}
    SharedName(const SharedName& o) : mOwner(o.mOwner), mData(o.mData), mLength(o.mLength) {}
    SharedName(SharedName&& o) : mOwner(std::move(o.mOwner)), mData(o.mData), mLength(o.mLength) {}
    SharedName(const std::shared_ptr<char>& owner, const char* data, size_t length) : mOwner(owner), mData(data), mLength(length) {}
    SharedName& operator=(SharedName&& o) { mOwner = std::move(o.mOwner); mData = o.mData; mLength = o.mLength; return *this; }
    const char* data() const { return mData; }
    size_t size() const { return mLength; }

    std::shared_ptr<char> mOwner;   // 0x00
    const char* mData;              // 0x10
    size_t mLength;                 // 0x18
};
struct SharedNameHash {             // FNV-1a
    size_t operator()(const SharedName& s) const {
        const char* p = s.data(); size_t n = s.size();
        size_t h = 0xcbf29ce484222325;
        for (size_t i = 0; i < n; i++) h = (h ^ (unsigned char)p[i]) * 0x100000001b3;
        return h;
    }
};
struct SharedNameEqual {
    bool operator()(const SharedName& a, const SharedName& b) const {
        const char *p = a.data(), *q = b.data(), *end = q + b.size();
        if (!p || !q) return p == q;
        if (a.size() != b.size()) return false;
        while (q < end)
            if (*p++ != *q++) return false;
        return true;
    }
};

struct LoadedFile {                 // a file that is loaded
    char _0[0x18];
    SharedName mName;               // 0x18
};
struct FileRequest {            // a file that is still being read
    char _0[0x38];
    SharedName mName;               // 0x38
};

// What the loader gives back: the file itself or the request for it.
struct ResourceHandle {
    // The number only gives each call its own profile counts: small functions were inlined before the game was profiled.
    template <int Call> SharedName name() const {
        if (mResource) return mResource->mName;
        if (mRequest) return mRequest->mName;
        return SharedName();
    }
    std::shared_ptr<LoadedFile> mResource;          // 0x00
    std::shared_ptr<FileRequest> mRequest;    // 0x10
};

struct ResourceLoader {             // 0x4b8 bytes
    ResourceLoader();                               // 0xfb9660
    static ResourceLoader* instance() {
        if (!sInstance) sInstance = new ResourceLoader;
        return sInstance;
    }
    // 0xfbbe50. The real body is long and not written yet; this one only tells the compiler what kind of function it calls.
    __attribute__((noinline)) ResourceHandle request(const Name& name) {
        ResourceHandle handle;
        find(&handle, name);
        return handle;
    }
    void find(ResourceHandle* out, const Name& name);

    char _[0x4b8];
    static ResourceLoader* sInstance;               // 0x1cc6db8
};

// The files of one kind of object. The game has one function for each file of a list; it requests its file and calls the next one.
struct ResourceSet {
    virtual ~ResourceSet();
    __attribute__((always_inline)) void request(const Name& name) {
        ResourceHandle handle = ResourceLoader::instance()->request(name);
        if (handle.name<0>().data()) mFiles.emplace(handle.name<1>(), handle);
    }

    std::unordered_map<SharedName, ResourceHandle, SharedNameHash, SharedNameEqual> mFiles;     // 0x8
};
