// build: lto
// flags: -g
// Only holds callers and a placeholder for AssetJobs.cpp, so that the link has as many uses of each function as the game. Not code of the game;
// the constructor of MemoryStream (0xfce090) is not written yet. It only reads its argument.
#include "engine/AssetLoader.h"
namespace engine {
__attribute__((noinline)) MemoryStream::MemoryStream(const AssetKey& data) : std::istream(nullptr) {
    mUnknowna8[0] = reinterpret_cast<uint64_t>(data.mFile.get());
    mUnknowna8[1] = reinterpret_cast<uint64_t>(data.mPath.mText);
    mUnknowna8[2] = data.mPath.mLength;
    mUnknowna8[3] = reinterpret_cast<const uint64_t*>(&data)[1];
}
__attribute__((used,minsize)) void use1(AssetManager& m, const AssetRequest& r, std::shared_ptr<AssetJob>* job) { *job = m.makeJob(r, true); job[1] = m.makeJob(r, false); }
__attribute__((used,minsize)) void use5(const AssetKey& k, std::shared_ptr<MemoryStream>* s) { *s = std::make_shared<MemoryStream>(k); s[1] = std::make_shared<MemoryStream>(k); }
__attribute__((used,minsize)) std::shared_ptr<AssetJob> use2(AssetManager& m, AssetLoader* loader, AssetNames& names, const AssetKey& k) { return m.startJob(loader, names, k, true); }
__attribute__((used,minsize)) std::shared_ptr<AssetJob> use3(AssetManager& m, AssetLoader* loader, AssetNames& names) { return m.startMade(loader, names, true); }
__attribute__((used,minsize)) std::shared_ptr<AssetJob> use4(AssetManager& m, AssetLoader* loader, AssetNames& names, const std::shared_ptr<std::istream>& s) { return m.startStream(loader, names, s, 0, true); }
}
