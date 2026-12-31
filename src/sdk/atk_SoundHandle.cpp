// The handles of one kind of sound, made from the common handle.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_BasicSound.h"
namespace nn { namespace atk {
class SequenceSoundHandle; class StreamSoundHandle;
namespace detail {
class SequenceSound : public BasicSound { public: static const RuntimeTypeInfo* GetRuntimeTypeInfoStatic() { static const RuntimeTypeInfo info(BasicSound::GetRuntimeTypeInfoStatic()); return &info; } void* unknown210[2]; SequenceSoundHandle* temporaryHandle; };   // 0x210, 0x220
class StreamSound : public BasicSound { public: static const RuntimeTypeInfo* GetRuntimeTypeInfoStatic() { static const RuntimeTypeInfo info(BasicSound::GetRuntimeTypeInfoStatic()); return &info; } void* unknown210[2]; StreamSoundHandle* temporaryHandle; };   // 0x210, 0x220
}
class SequenceSoundHandle { public: explicit SequenceSoundHandle(SoundHandle* handle); bool IsAttachedSound() const { return sound != nullptr; } detail::SequenceSound* sound; };
class StreamSoundHandle { public: explicit StreamSoundHandle(SoundHandle* handle); bool IsAttachedSound() const { return sound != nullptr; } detail::StreamSound* sound; };
// 0x10e04b0 _ZN2nn3atk19SequenceSoundHandleC2EPNS0_11SoundHandleE
SequenceSoundHandle::SequenceSoundHandle(SoundHandle* handle) : sound(nullptr) {
    if (handle == nullptr) { return; }
    detail::BasicSound* basic = handle->sound;
    if (basic == nullptr) { return; }
    detail::SequenceSound* derived = detail::DynamicCast<detail::SequenceSound>(basic);
    if (derived == nullptr) { return; }
    sound = derived;
    if (sound->IsAttachedTemporaryHandle()) { sound->DetachTemporaryHandle(); }
    sound->temporaryHandle = this;
}
// 0x10e7490 _ZN2nn3atk17StreamSoundHandleC2EPNS0_11SoundHandleE
StreamSoundHandle::StreamSoundHandle(SoundHandle* handle) : sound(nullptr) {
    if (handle == nullptr) { return; }
    detail::BasicSound* basic = handle->sound;
    if (basic == nullptr) { return; }
    detail::StreamSound* derived = detail::DynamicCast<detail::StreamSound>(basic);
    if (derived == nullptr) { return; }
    sound = derived;
    if (sound->IsAttachedTemporaryHandle()) { sound->DetachTemporaryHandle(); }
    sound->temporaryHandle = this;
}
} }
