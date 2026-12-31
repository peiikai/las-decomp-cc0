// nn::atk::detail::fnd::FileStreamImpl: the access without the cache. The names follow the public library, the members are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Stream.h"
namespace nn { namespace atk { namespace detail { namespace fnd {
// 0x1116300 _ZN2nn3atk6detail3fnd14FileStreamImpl10ReadDirectEPvmPNS2_9FndResultE
size_t FileStreamImpl::ReadDirect(void* buffer, size_t length, FndResult* result) {
    ValidateAlignment(buffer); size_t count = 0; u32 r;
    if (fs::ReadFile(&count, handle, position, buffer, length).IsSuccess()) { r = count == length ? FndResult::Ok : FndResult::False; position += count; } else r = FndResult::IoError;
    if (result != nullptr) result->value = r;
    return count;
}
// 0x1116390 _ZN2nn3atk6detail3fnd14FileStreamImpl11WriteDirectEPKvmPNS2_9FndResultE
size_t FileStreamImpl::WriteDirect(const void* buffer, size_t length, FndResult* result) {
    ValidateAlignment(buffer); fileSize = InvalidPosition; fs::WriteOption option; u32 r;
    if (fs::WriteFile(handle, position, buffer, length, option).IsSuccess()) { position += length; r = FndResult::Ok; } else r = FndResult::IoError;
    if (result != nullptr) result->value = r;
    return length;
}
// 0x1116420 _ZN2nn3atk6detail3fnd14FileStreamImpl10SeekDirectElNS2_6Stream10SeekOriginE
FndResult FileStreamImpl::SeekDirect(s64 offset, SeekOrigin origin) {
    const s64 size = GetSize(); s64 p = 0;
    switch (origin) {
    case SeekOrigin_Begin: p = offset < 0 ? 0 : offset; break;
    case SeekOrigin_End: p = size - (offset < 0 ? offset : 0); break;
    case SeekOrigin_Current:
        if (offset > 0) { p = static_cast<s64>(GetCurrentPosition()) + offset; if (p > size) p = size; }
        else if (offset < 0) p = static_cast<s64>(GetCurrentPosition()) > -offset ? static_cast<s64>(GetCurrentPosition()) + offset : 0;
        else p = GetCurrentPosition();
        break;
    }
    position = p; return FndResult{ FndResult::Ok };
}
// 0x1116660 _ZN2nn3atk6detail3fnd14FileStreamImpl12DirectStream4ReadEPvmPNS2_9FndResultE
size_t FileStreamImpl::DirectStream::Read(void* buffer, size_t length, FndResult* result) { return owner->ReadDirect(buffer, length, result); }
// 0x11166f0 _ZN2nn3atk6detail3fnd14FileStreamImpl12DirectStream5WriteEPKvmPNS2_9FndResultE
size_t FileStreamImpl::DirectStream::Write(const void* buffer, size_t length, FndResult* result) { return owner->WriteDirect(buffer, length, result); }
// 0x1116780 _ZN2nn3atk6detail3fnd14FileStreamImpl12DirectStream4SeekElNS2_6Stream10SeekOriginE
FndResult FileStreamImpl::DirectStream::Seek(s64 offset, SeekOrigin origin) { return owner->SeekDirect(offset, origin); }
} } } }
