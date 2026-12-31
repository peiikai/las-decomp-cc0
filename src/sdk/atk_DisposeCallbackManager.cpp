// nn::atk::detail::driver::DisposeCallbackManager: who must be told when a piece of sound data goes away. The names are guesses, after older sound libraries.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Channel.h"
namespace nn { namespace atk { namespace detail { namespace driver {
// 0x10f7070 _ZN2nn3atk6detail6driver22DisposeCallbackManager11GetInstanceEv
DisposeCallbackManager& DisposeCallbackManager::GetInstance() { static DisposeCallbackManager instance; return instance; }
// 0x10f70d0 _ZN2nn3atk6detail6driver22DisposeCallbackManager8RegisterEPNS2_15DisposeCallbackE
void DisposeCallbackManager::Register(DisposeCallback* callback) { callbacks.push_back(*callback); }
// 0x10f70f0 _ZN2nn3atk6detail6driver22DisposeCallbackManager10UnregisterEPNS2_15DisposeCallbackE
void DisposeCallbackManager::Unregister(DisposeCallback* callback) { callbacks.erase(callbacks.at(callbacks.ToNode(*callback))); }
// 0x10f7120 _ZN2nn3atk6detail6driver22DisposeCallbackManager7DisposeEPKvm
void DisposeCallbackManager::Dispose(const void* address, size_t size) {
    const void* const end = static_cast<const char*>(address) + size;
    for (auto it = GetInstance().callbacks.begin(); it != GetInstance().callbacks.end();) { auto current = it++; current->InvalidateData(address, end); }
}
} } } }
