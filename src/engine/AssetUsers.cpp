// build: lto
// flags: -g
// Only holds callers and placeholders for AssetRequests.cpp, so that the link has as many uses of each function as the game. Not code of the game;
// read (0xfbdea0), makeJob (0xfc05e0) and copyText (0x23df0) are not written yet.
#include "engine/WorkQueue.h"
#include "engine/AssetLoader.h"
namespace engine {
extern const std::shared_ptr<AssetJob>& find2(AssetManager*, const AssetRequest&, bool);
__attribute__((noinline)) std::shared_ptr<AssetJob> AssetManager::makeJob(const AssetRequest& q, bool again) { return find2(this, q, again); }
__attribute__((noinline)) AssetKey copyText(const char* text, size_t length) { extern const AssetKey& find3(const char*, size_t); return find3(text, length); }
extern void find4(AssetManager*, const void*, const AssetPending*, long, const void*);
__attribute__((noinline)) void AssetManager::read(const std::shared_ptr<AssetRequest>& request, const std::shared_ptr<AssetPending>& pending, const std::shared_ptr<AssetReader>& reader) { find4(this, &request, pending.get(), reinterpret_cast<const long*>(&pending)[1], &reader); }
__attribute__((used,minsize)) void use7(AssetManager& m, const TextPart& k) { m.cancel(k); m.cancel(k); }
__attribute__((used,minsize)) void use6(AssetPending& p, const std::shared_ptr<AssetState>& f) { p.setFile(f); p.setFile(f); }
__attribute__((used,minsize)) bool use4(AssetManager& m, const AssetKey& k) { return m.mWaiting.find(k) == m.mWaiting.end(); }
__attribute__((used,minsize)) std::shared_ptr<AssetRequest> use5(AssetManager& m, const AssetKey& k) { return m.getRequest(k); }
__attribute__((used)) void use0(std::function<void()>& f) { WorkQueue::current().post(f); }
__attribute__((used,minsize)) void use1(AssetManager& m, const TextPart& p, AssetHandle* h) { *h = m.load(p); }
__attribute__((used,minsize)) void use2(AssetManager& m, const TextPart& p, AssetHandle* h, const AssetKey& k) { *h = m.load(p); h[1] = m.load(p); m.request(k, h, nullptr, true); }
}
