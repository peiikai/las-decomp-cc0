// The files of an object: starts loading them and waits for all of them. Names are guesses.
// build: lto
// level: O3 (as component/resources.cpp, whose functions this one calls)
#include "actor/std.h"
#include "actor/Resources.h"

namespace per {
template <size_t Length, int Seldom> void load(ResourceSet* set, const Name& name);       // component/resources.cpp

struct Waiting { virtual ~Waiting(); };
typedef std::unordered_map<SharedName, ResourceHandle, SharedNameHash, SharedNameEqual>::iterator FileIterator;
typedef std::function<std::shared_ptr<Waiting>(FileIterator&)> FileWait;
Waiting* newWaiting(FileIterator begin, FileIterator end, const FileWait& wait);
// 0x014f7d0, shortened here: one object that waits for all of them.
__attribute__((noinline)) std::shared_ptr<Waiting> waitForAll(FileIterator begin, FileIterator end, FileWait wait) {
    return std::shared_ptr<Waiting>(newWaiting(begin, end, wait));
}
std::shared_ptr<Waiting> waitForFile(FileIterator& file);

__attribute__((used)) std::shared_ptr<Waiting> waitForSome(FileIterator begin, FileIterator end, const FileWait& wait) { return waitForAll(begin, end, wait); }     // some other caller

struct FileOwner { virtual ~FileOwner() {} virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); };
struct Loaded { virtual ~Loaded() {} virtual void w2(); virtual void w3(); };
// Laid out like ResourceSet, with a virtual base at the end.
template <int N, size_t Length, int Seldom> struct ObjectFiles : FileOwner, virtual Loaded {
    __attribute__((used)) ObjectFiles(const Name& name) {
        load<Length, Seldom>((ResourceSet*)this, name);
        mWaiting = waitForAll(mFiles.begin(), mFiles.end(), [](FileIterator& file) { return waitForFile(file); });
    }
    virtual ~ObjectFiles();
    std::unordered_map<SharedName, ResourceHandle, SharedNameHash, SharedNameEqual> mFiles;                    // 0x08
    std::shared_ptr<Waiting> mWaiting;                                                    // 0x30
    void* _40;                                                                            // not set here
};
template struct ObjectFiles<0, 17, 0>;
template struct ObjectFiles<0, 19, 0>;
template struct ObjectFiles<0, 24, 0>;
template struct ObjectFiles<0, 28, 1>;
template struct ObjectFiles<0, 23, 0>;
template struct ObjectFiles<1, 23, 0>;
template struct ObjectFiles<0, 20, 0>;
template struct ObjectFiles<1, 17, 0>;
}
// family 0x014ee80 _ZN3per11ObjectFilesILi0ELm17ELi0EEC1ERK4Name
// family 0x081cc30 _ZN3per11ObjectFilesILi0ELm19ELi0EEC1ERK4Name
// family 0x083e130 _ZN3per11ObjectFilesILi0ELm24ELi0EEC1ERK4Name
// family 0x08477c0 _ZN3per11ObjectFilesILi0ELm28ELi1EEC1ERK4Name
// family 0x086dd80 _ZN3per11ObjectFilesILi0ELm23ELi0EEC1ERK4Name
// family 0x0e4d820 _ZN3per11ObjectFilesILi1ELm23ELi0EEC1ERK4Name
// family 0x0ed3460 _ZN3per11ObjectFilesILi0ELm20ELi0EEC1ERK4Name
// family 0x0ed6150 _ZN3per11ObjectFilesILi1ELm17ELi0EEC1ERK4Name
