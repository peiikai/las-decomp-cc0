// From open-ead/EventFlow (no license stated), adapted.
#pragma once

#include <iterator>
#include <ore/IterRange.h>
#include <ore/StringView.h>
#include <type_traits>

namespace ore {

namespace detail {
namespace EnumUtil {

int FindIndex(int value, const IterRange<const int*>& values);
void Parse(const IterRange<StringRef*>& out, StringRef definition);

constexpr int CountValues(const char* text_all, size_t text_all_len) {
    int count = 1;
    for (size_t i = 0; i < text_all_len; ++i) {
        if (text_all[i] == ',')
            ++count;
    }
    return count;
}

}  // namespace EnumUtil
}  // namespace detail

template <class T>
struct Enum {
public:
    struct Info {
        Info() { T::Init(); }

        StringRef name{};
        IterRange<StringRef*> members{};
    };

    static struct Info& Info() { return s_Info; }

private:
    static struct Info s_Info;
};

template <class T>
struct Enum<T>::Info Enum<T>::s_Info{};

#define ORE_ENUM(NAME, ...)                                                                        \
    class NAME {                                                                                   \
    public:                                                                                        \
        enum Type { __VA_ARGS__ };                                                                 \
                                                                                                   \
        static void Init() {                                                                       \
            static ore::StringRef names[cCount];                                                  \
            ore::detail::EnumUtil::Parse(ore::IterRange<ore::StringRef*>(names), cTextAll);       \
            ore::Enum<NAME>::Info().name = #NAME;                                                  \
            ore::Enum<NAME>::Info().members = ore::IterRange<ore::StringRef*>(names);             \
        }                                                                                          \
                                                                                                   \
        static constexpr int Size() { return cCount; }                                             \
        static constexpr Type Invalid() { return Type(Size()); }                                   \
                                                                                                   \
    private:                                                                                       \
        static constexpr const char* cTextAll = #__VA_ARGS__;                                      \
        static constexpr size_t cTextAllLen = sizeof(#__VA_ARGS__);                                \
        static constexpr int cCount = ore::detail::EnumUtil::CountValues(cTextAll, cTextAllLen);   \
    };

// FIXME
template <class T>
class ValuedEnum {
public:
    struct Info {
        Info() { T::Init(); }

        StringRef name{};
        IterRange<StringRef*> members{};
    };

    static struct Info& Info() { return s_Info; }

private:
    static struct Info s_Info;
};

template <class T>
struct ValuedEnum<T>::Info ValuedEnum<T>::s_Info{};

#define ORE_VALUED_ENUM(NAME, ...)                                                                 \
    class NAME {                                                                                   \
    public:                                                                                        \
        enum Type { __VA_ARGS__ };                                                                 \
                                                                                                   \
        static void Init() {                                                                       \
            static ore::StringRef names[cCount];                                                  \
            ore::detail::EnumUtil::Parse(ore::IterRange<ore::StringRef*>(names), cTextAll);       \
            ore::ValuedEnum<NAME>::Info().name = #NAME;                                            \
            ore::ValuedEnum<NAME>::Info().members = ore::IterRange<ore::StringRef*>(names);       \
        }                                                                                          \
                                                                                                   \
        static constexpr int Size() { return cCount; }                                             \
        static constexpr Type Invalid() { return Type(Size()); }                                   \
                                                                                                   \
    private:                                                                                       \
        static constexpr const char* cTextAll = #__VA_ARGS__;                                      \
        static constexpr size_t cTextAllLen = sizeof(#__VA_ARGS__);                                \
        static constexpr int cCount = ore::detail::EnumUtil::CountValues(cTextAll, cTextAllLen);   \
    };

/// For storing an enum with a particular storage size when specifying the underlying type of the
/// enum is not an option.
template <typename Enum, typename Storage>
struct SizedEnum {
    static_assert(std::is_enum<Enum>(), "size");
    static_assert(!std::is_enum<Storage>(), "size");

    constexpr SizedEnum() = default;
    constexpr SizedEnum(Enum value) { *this = value; }
    constexpr operator Enum() const { return static_cast<Enum>(mValue); }
    constexpr SizedEnum& operator=(Enum value) {
        mValue = static_cast<Storage>(value);
        return *this;
    }

    Storage mValue;
};

}  // namespace ore
