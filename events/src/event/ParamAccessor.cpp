// Reads the parameters of an event. A missing parameter is an error in the flow file and ends in an exception.
#include "event/ParamAccessor.h"

namespace evfl {

// Puts the parameter's name into the message ("no parameter of type ... named '{0}' was found").
void formatMessage(char* text, const ore::StringView& format, const ore::StringView& name);  // 0x109f700

// 0x109f690 _ZN4evfl16missingParameterERKN3ore10StringViewES3_
std::invalid_argument missingParameter(const ore::StringView& format, const ore::StringView& name) {
    char text[0x208] = {};
    formatMessage(text, format, name);
    return std::invalid_argument(text);
}

inline bool ParamReader::tryGetBool(bool* value, const ore::StringView& name) const {
    return static_cast<const ParamAccessor*>(mParams)->FindBool(value, toLibrary(name));
}

inline bool ParamReader::tryGetFloat(float* value, const ore::StringView& name) const {
    return static_cast<const ParamAccessor*>(mParams)->FindFloat(value, toLibrary(name));
}

// 0x109f7b0 _ZNK4evfl11ParamReader7getBoolERKN3ore10StringViewE
bool ParamReader::getBool(const ore::StringView& name) const {
    bool value;
    if (!tryGetBool(&value, name))
        throw missingParameter("Bool 型の '{0}' というパラメータが見つかりません.", name);
    return value;
}

// 0x109fba0 _ZNK4evfl11ParamReader8getFloatERKN3ore10StringViewE
float ParamReader::getFloat(const ore::StringView& name) const {
    float value;
    if (!tryGetFloat(&value, name))
        throw missingParameter("Float 型の '{0}' というパラメータが見つかりません.", name);
    return value;
}

}  // namespace evfl
