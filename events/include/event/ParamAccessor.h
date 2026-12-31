#pragma once
#include <evfl/Param.h>
#include "util/StringView.h"

namespace event {
struct ActorRef;
}

namespace evfl {

inline ore::StringRef toLibrary(const ore::StringView& s) { return ore::StringRef(s.data(), s.size()); }

// The game's own layer over the library's ParamAccessor (our name). The getters throw when the parameter is missing or has another type.
class ParamReader {
public:
    explicit ParamReader(const void* params) : mParams(params) {}
    ~ParamReader() {}

    bool getBool(const ore::StringView& name) const;            // 0x109f7b0
    int getInt(const ore::StringView& name) const;              // 0x109f860
    float getFloat(const ore::StringView& name) const;          // 0x109fba0
    ore::StringView getString(const ore::StringView& name) const;  // 0x109fc50
    event::ActorRef getActor(const ore::StringView& name) const;   // 0x109f4a0

private:
    bool tryGetBool(bool* value, const ore::StringView& name) const;
    bool tryGetFloat(float* value, const ore::StringView& name) const;

    const void* mParams;  // a ParamAccessor; the type here is not the library's, or the link step would pass the pointer itself
};

}  // namespace evfl
