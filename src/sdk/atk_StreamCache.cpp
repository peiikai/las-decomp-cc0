// nn::atk::detail::fnd::StreamCache: keeps the last part of a stream that was read, or collects what is written. The names are guesses.
// level: O3 no-exceptions
// flags: -g
#include "sdk/atk_Stream.h"
namespace nn { namespace atk { namespace detail { namespace fnd {
inline FndResult StreamCache::SeekStream(s64 target) {
    if (static_cast<s64>(stream->GetCurrentPosition()) == target) return FndResult{ FndResult::False };
    if (!stream->CanSeek()) return FndResult{ FndResult::NotSupported };
    return stream->Seek(target, Stream::SeekOrigin_Begin);
}
    inline FndResult StreamCache::WriteBack() {
    FndResult result = SeekStream(cachePosition); if (result.IsFailed()) return result;
    result.value = FndResult::Ok; stream->Write(buffer, cachedLength, &result); access = LastAccess_None; ClearCache(); return result;
}
inline bool StreamCache::IsFlushNeeded() const { return cachedLength != 0 && access == LastAccess_Write; }
inline size_t StreamCache::ReadCache(void* data, size_t count) {
    if (stream == nullptr || buffer == nullptr || size == 0) return 0;
    if (access != LastAccess_Read || cachePosition == InvalidPosition || position < cachePosition) return 0;
    const size_t begin = position - cachePosition; const size_t end = begin + count; const size_t n = cachedLength >= end ? count : (cachedLength > begin ? cachedLength : begin) - begin;
    if (n != 0) { memcpy(data, buffer + begin, n); position += n; }
    return n;
}
// 0x1116b70 _ZN2nn3atk6detail3fnd11StreamCache4ReadEPvmPNS2_9FndResultEPNS2_14AccessCallbackES4_
size_t StreamCache::Read(void* data, size_t length, FndResult* result, AccessCallback* callback, void* argument) {
    if (!IsInitialized()) {
        if (callback != nullptr) callback->OnBeginAccess(argument);
        const size_t n = stream->Read(data, length, result);
        if (callback != nullptr) callback->OnEndAccess(argument);
        return n;
    }
    if (IsFlushNeeded()) { const FndResult r = WriteBack(); if (r.IsFailed()) { if (result != nullptr) *result = r; return 0; } }
    size_t done = ReadCache(data, length); if (done >= length) return length;
    const FndResult r = SeekStream(position); if (r.IsFailed()) { if (result != nullptr) *result = r; return 0; }
    const size_t rest = length - done; size_t n;
    if (rest > size) {
        if (callback != nullptr) callback->OnBeginAccess(argument);
        FndResult r2 = { FndResult::Ok }; n = stream->Read(data, rest, &r2);
        if (callback != nullptr) callback->OnEndAccess(argument);
        if (result != nullptr) *result = r2;
        if (r2.IsFailed()) { if (IsFlushNeeded()) WriteBack(); ClearCache(); return done; }
        const size_t c = size < n ? size : n; cachePosition = position - c; cachedLength = c; memcpy(buffer, static_cast<char*>(data) + (0 - static_cast<s16>(c)), size);
    } else {
        if (callback != nullptr) callback->OnBeginAccess(argument);
        FndResult r2 = { FndResult::Ok }; n = stream->Read(buffer, size, &r2);
        if (callback != nullptr) callback->OnEndAccess(argument);
        if (result != nullptr) *result = r2;
        if (r2.IsFailed()) { if (IsFlushNeeded()) WriteBack(); ClearCache(); return done; }
        access = LastAccess_Read; cachePosition = position; cachedLength = n; memcpy(static_cast<char*>(data) + done, buffer, n < rest ? n : rest);
    }
    position += rest; done += n;
    if (done >= length) { if (result != nullptr) result->value = FndResult::Ok; return length; }
    return done;
}
// OPEN 0x1117000 _ZN2nn3atk6detail3fnd11StreamCache5WriteEPKvmPNS2_9FndResultE: the game loads the cached length and the access a second time before the flush
size_t StreamCache::Write(const void* data, size_t length, FndResult* result) {
    if (!IsInitialized()) return stream->Write(data, length, result);
    if (size < length) {
        if (IsFlushNeeded()) { const FndResult r = WriteBack(); if (r.IsFailed()) { if (result != nullptr) *result = r; return 0; } }
        return stream->Write(data, length, result);
    }
        const size_t used = access == LastAccess_Read ? 0 : cachedLength; if (size - used < length) { if (IsFlushNeeded()) { const FndResult r = WriteBack(); if (r.IsFailed()) { if (result != nullptr) *result = r; return 0; } } }

    memcpy(buffer + cachedLength, data, length);
    if (access == LastAccess_Write) cachedLength += length; else { access = LastAccess_Write; cachePosition = position; cachedLength = length; }
    position += length;
    if (cachedLength != 0 && cachedLength == size) { const FndResult r = WriteBack(); if (r.IsFailed()) { if (result != nullptr) *result = r; return length; } }
    if (result != nullptr) result->value = FndResult::Ok;
    return length;
}
// 0x1117360 _ZN2nn3atk6detail3fnd11StreamCache4SeekElNS2_6Stream10SeekOriginE
FndResult StreamCache::Seek(s64 offset, Stream::SeekOrigin origin) {
    const s64 streamSize = stream->GetSize();
    if (!IsInitialized()) return stream->Seek(offset, origin);
    if (!stream->CanSeek()) return FndResult{ FndResult::NotSupported };
    switch (origin) {
    case Stream::SeekOrigin_Begin: if (offset < 0 || streamSize <= offset) return FndResult{ FndResult::NotSupported }; position = offset; break;
    case Stream::SeekOrigin_Current: if (streamSize <= position + offset) return FndResult{ FndResult::NotSupported }; position = position + offset; break;
    case Stream::SeekOrigin_End: if (streamSize < offset) return FndResult{ FndResult::NotSupported }; position = streamSize - offset; break;
    default: return FndResult{ FndResult::NotSupported };
    }
    return FndResult{ FndResult::Ok };
}
} } } }
