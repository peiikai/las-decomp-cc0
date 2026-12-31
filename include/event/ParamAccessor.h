#pragma once
#include "util/StringView.h"

namespace evfl {

struct ResParams;  // parameter table of one event in a .bfevfl file

// Looks up an event's parameters by name. The getters throw when the parameter is missing or has another type.
class ParamAccessor {
public:
    explicit ParamAccessor(const ResParams* params) : mParams(params) {}
    ~ParamAccessor() {}

    bool getBool(const ore::StringView& name) const;            // 0x109f7b0
    int getInt(const ore::StringView& name) const;              // 0x109f860
    float getFloat(const ore::StringView& name) const;          // 0x109fba0

private:
    const ResParams* mParams;
};

// Free functions that return a class write it through a first `out` argument in x0 (see docs/NOTES.md).
void getString(ore::StringView* out, const ParamAccessor& params, const ore::StringView& name);  // 0x109fc50

}  // namespace evfl
