#pragma once
// The shaders of effects that cover the whole screen. All names are ours.
#include <memory>
#include <mutex>
#include <unordered_map>
#include "engine/Heap.h"

namespace engine {

class ShaderFactory;
class ScreenShader;     // a shader together with the shape of the full screen

// Makes the shaders from the archives.
class ScreenShaders : public ManagedSingleton<ScreenShaders> {      // size 0x48, instance at 0x1cc8d20
public:
    ScreenShaders() {}
    ~ScreenShaders();                       // 0x1028890
    // 0x1029200
    ScreenShader* create(const char* archive, const char* program, ShaderFactory* factory, const void* unknown3, int unknown4, const void* unknown5);
    static void destroy(ScreenShader* shader);     // 0x1027fe0
    struct Key {
        uint64_t mUnknown0, mUnknown8;
        bool operator==(const Key& other) const { return mUnknown0 == other.mUnknown0 && mUnknown8 == other.mUnknown8; }
    };
    struct Hash {
        size_t operator()(const Key& key) const { return key.mUnknown0; }
    };
    std::unordered_map<Key, std::shared_ptr<void>, Hash> mUnknown00;    // the types of both are not known
    std::mutex mMutex;      // +0x28
};
static_assert(sizeof(ScreenShaders) == 0x48, "");
template <> ScreenShaders::Pointer ManagedSingleton<ScreenShaders>::sInstance;

void destroyScreenShader(ScreenShader* shader);    // 0x10790a0
using ScreenShaderPtr = std::unique_ptr<ScreenShader, void (*)(ScreenShader*)>;
ScreenShaderPtr createScreenShader(const char* archive, const char* program, ShaderFactory* factory);     // no address, always inlined

// Number of a parameter in a shader; -1 until it is looked up.
struct ShaderSlot {
        void find(const ScreenShader* shader, const char* name);        // 0x1079120
    int mValue = -1;
};
// The same without the start value. The game forgets it for one slot (depth of field, shader 3).
struct UnsetShaderSlot {
    void find(const ScreenShader* shader, const char* name) { reinterpret_cast<ShaderSlot*>(this)->find(shader, name); }
    operator ShaderSlot() const { return *reinterpret_cast<const ShaderSlot*>(this); }
    int mValue;
};

}  // namespace engine
