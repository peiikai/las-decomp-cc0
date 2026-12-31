// build: lto
// Reads the parameters of a formatted text.
#include "lib/format.h"

// Reads a number with an optional minus sign; `rest` is where it ends, the start of the text if there is none.
inline int readNumber(const TextView& text, const char*& rest) {
    const char* at = text.begin();
    const char* end = text.end();
    int sign = 1;
    if (end - at >= 1 && *at == '-') { sign = -1; at++; }
    int number = 0;
    const char* digits = at;
    for (; at < end && *at >= '0' && *at <= '9'; at++) number = number * 10 + (*at - '0');
    rest = at;
    (void)digits;
    return number * sign;
}

size_t readIndex(const char*& at, const char* end) {
    const char* rest;
    int index = readNumber(TextView(at, end), rest);
    if (rest == at || index < 0) throw std::invalid_argument("Invalid parameter index.");
    at = rest;
    return index;
}

int readWidth(const char*& at, const char* end) {
    if (*at != ',') return 0;
    ++at;
    const char* rest;
    int width = readNumber(TextView(at, end), rest);
    if (rest == at) throw std::invalid_argument("Invalid alignment specifier.");
    at = rest;
    return width;
}

inline void checkRoom(size_t length) {
    if (length >= 64) throw std::invalid_argument("Custom format specifier too long.");
}

// Copies what stands after the colon, with doubled braces made single; returns its length.
__attribute__((used)) size_t readForm(char (&form)[64], const char*& at, const char* end) {
    if (*at == '}') { ++at; return 0; }
    if (*at != ':') throw std::invalid_argument("Invalid custom format specifier.");
    ++at;
    size_t length = 0;
    while (at < end) {
        char c = *at++;
        if (c == '}') {
            if (at < end && *at == '}') { checkRoom(length); form[length++] = *at++; }
            else return length;
        } else if (c == '{') {
            if (at < end && *at == '{') { checkRoom(length); form[length++] = *at++; }
            else throw std::invalid_argument("Invalid custom format specifier.");
        } else { checkRoom(length); form[length++] = c; }
    }
    throw std::invalid_argument("Invalid custom format specifier.");
}

void writeArgument(Writer&, size_t, int, const char*, size_t) { throw std::invalid_argument("Parameter index is out of range."); }
void flushText(Writer& out, const char* from, const char* to) {
    size_t length = to - from;
    if (length) out.mStream->write(from, length);
}

// Goes past a brace; a second one behind it stands for the character itself and is written.
bool writeBrace(std::ostream& out, const char*& at, const char* end, char brace) {
    ++at;
    if (at >= end || *at != brace) return false;
    out.write(at++, 1);
    return true;
}

void writeClosing(std::ostream& out, const char*& at, const char* end) {
    if (!writeBrace(out, at, end, '}')) throw std::invalid_argument("Invalid format.");
}


void writeValue(std::ostream& out, ValueKind value, const TextView&) {
    switch (value) {
    case ValueKind::U8: writeValue(out, "u8"); break;
    case ValueKind::U16: writeValue(out, "u16"); break;
    case ValueKind::U32: writeValue(out, "u32"); break;
    case ValueKind::S8: writeValue(out, "s8"); break;
    case ValueKind::S16: writeValue(out, "s16"); break;
    case ValueKind::S32: writeValue(out, "s32"); break;
    case ValueKind::F32: writeValue(out, "f32"); break;
    case ValueKind::F64: writeValue(out, "f64"); break;
    case ValueKind::String: writeValue(out, "string"); break;
    case ValueKind::List: writeValue(out, "list"); break;
    default: writeValue(out, "(unknown)"); break;
    }
}

void writeValue(std::ostream& out, Regions value, const TextView&) {
    switch (value) {
    case Regions::None: writeValue(out, "None"); break;
    case Regions::JP: writeValue(out, "JP"); break;
    case Regions::US: writeValue(out, "US"); break;
    case Regions::EU: writeValue(out, "EU"); break;
    case Regions::CN: writeValue(out, "CN"); break;
    case Regions::TW: writeValue(out, "TW"); break;
    case Regions::KR: writeValue(out, "KR"); break;
    case Regions::All: writeValue(out, "All"); break;
    default: writeValue(out, unsigned(value)); break;
    }
}

// Matched against the game (one address of each family):
// family 0x0024370 _Z8readFormRA64_cRPKcS2_
