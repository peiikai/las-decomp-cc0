// build: lto Texture.cpp
// flags: -g
// level: O3
// The samplers in use, one for each description.
#include <math.h>
#include <memory>
#include <mutex>
#include <unordered_map>
#include "engine/ScreenTextures.h"

#define USED __attribute__((used))      // called from other files

namespace engine {

extern const uint64_t cHashTable[256];      // 0x1702df8, of the usual sum of 64 bits

// What the graphics library reads of a description. All names are ours.
struct SamplerKey {             // size 0x20
    enum { cAddress_Border = 3 };       // outside of the texture is the color of the border
    enum { cFilter_Compare = 0x80 };
    bool usesBorder() const { return mAddressU == cAddress_Border || mAddressV == cAddress_Border || mAddressW == cAddress_Border; }
    uint8_t mAddressU, mAddressV, mAddressW;
    uint8_t mCompare;           // +0x03
    uint8_t mBorder;            // +0x04
    uint8_t mAnisotropy;        // +0x05
    uint16_t mFilter;           // +0x06
    float mMinLevel, mMaxLevel, mLevelBias;     // +0x08
    int mReserved[3];
};
inline bool isNear(float a, float b) { return fabsf(a - b) < 1.1920929e-07f; }
__attribute__((always_inline)) inline bool operator==(const SamplerKey& a, const SamplerKey& b) {
    bool border = a.usesBorder() || b.usesBorder();
    bool compare = (a.mFilter & SamplerKey::cFilter_Compare) || (b.mFilter & SamplerKey::cFilter_Compare);
    if (a.mAddressU != b.mAddressU || a.mAddressV != b.mAddressV || a.mFilter != b.mFilter || a.mAddressW != b.mAddressW) return false;
    if (!isNear(a.mMinLevel, b.mMinLevel) || !isNear(a.mMaxLevel, b.mMaxLevel) || !isNear(a.mLevelBias, b.mLevelBias)) return false;
    if (a.mAnisotropy != b.mAnisotropy) return false;
    if (border && compare) return a.mBorder == b.mBorder && a.mCompare == b.mCompare;
    if (border) return a.mBorder == b.mBorder;
    if (compare) return a.mCompare == b.mCompare;
    return true;
}
struct SamplerHash {
    __attribute__((always_inline)) size_t operator()(const SamplerKey& key) const {
        const uint8_t* data = reinterpret_cast<const uint8_t*>(&key);
        uint64_t hash = ~0ull;
        for (int i = 0; i < 0x14; i++) hash = cHashTable[(uint8_t)(hash ^ data[i])] ^ (hash >> 8);
        return hash;
    }
};

class SamplerCache {            // size 0x48, at +0x80a0 of GraphicsResources
public:
    SamplerCache();
    std::unordered_map<SamplerKey, std::shared_ptr<TextureView>, SamplerHash> mSamplers;
    std::recursive_mutex mMutex;        // +0x28
};

// 0x0fe1100 _ZN6engine12SamplerCacheC2Ev
USED SamplerCache::SamplerCache() {}

// 0x0fe1210 _ZN6engineL11findSamplerERNS_12SamplerCacheERKNS_10SamplerKeyE
static __attribute__((noinline)) std::weak_ptr<TextureView> findSampler(SamplerCache& cache, const SamplerKey& key) {
    std::lock_guard<std::recursive_mutex> lock(cache.mMutex);
    auto found = cache.mSamplers.find(key);
    if (found != cache.mSamplers.end()) return found->second;
    std::shared_ptr<TextureView> sampler = std::make_shared<TextureView>();
    sampler->mImpl.initialize(Graphics::instance().mResources->mDevice, reinterpret_cast<const nn::gfx::SamplerInfo&>(key));
    sampler->mSlot = acquireSamplerSlot(sampler.get());
    sampler->mInitialized = true;
    cache.mSamplers.emplace(key, sampler);
    return sampler;
}
// 0x0fe1150 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine10SamplerKeyENS_10shared_ptrINS2_11TextureViewEEEEENS_22__unordered_map_hasherIS3_S7_NS2_11SamplerHashELb1EEENS_21__unordered_map_equalIS3_S7_NS_8equal_toIS3_EELb1EEENS_9allocatorIS7_EEED2Ev
// 0x0fe1190 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine10SamplerKeyENS_10shared_ptrINS2_11TextureViewEEEEENS_22__unordered_map_hasherIS3_S7_NS2_11SamplerHashELb1EEENS_21__unordered_map_equalIS3_S7_NS_8equal_toIS3_EELb1EEENS_9allocatorIS7_EEE17__deallocate_nodeEPNS_16__hash_node_baseIPNS_11__hash_nodeIS7_PvEEEE
// 0x0fe1ef0 _ZNSt3__112__hash_tableINS_17__hash_value_typeIN6engine10SamplerKeyENS_10shared_ptrINS2_11TextureViewEEEEENS_22__unordered_map_hasherIS3_S7_NS2_11SamplerHashELb1EEENS_21__unordered_map_equalIS3_S7_NS_8equal_toIS3_EELb1EEENS_9allocatorIS7_EEE8__rehashEm
USED void use(SamplerCache& cache, SamplerCache& other) {
    cache.~SamplerCache();
    other.~SamplerCache();
}
USED std::weak_ptr<TextureView> use(SamplerCache& cache, const SamplerKey& key, const SamplerKey& other) {
    std::weak_ptr<TextureView> sampler = findSampler(cache, key);
    return sampler.expired() ? findSampler(cache, other) : sampler;
}

}  // namespace engine
