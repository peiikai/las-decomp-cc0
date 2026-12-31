// From open-ead/EventFlow (no license stated), adapted.
#pragma once

#include <ore/BinaryFile.h>
#include <ore/EnumUtil.h>
#include <ore/ResDic.h>
#include <ore/StringView.h>
#include <ore/Types.h>

namespace ore {

struct ResDic;
struct ResEndian;

struct ResMetaData {
    struct ActorIdentifier {
        BinTPtr<BinString> name;
        BinTPtr<BinString> sub_name;
    };


    union Value {
        BinTPtr<ResMetaData> container;
        // Also used for booleans. Anything that is != 0 is treated as true.
        int i;
        float f;
        BinTPtr<BinString> str;
        BinTPtr<BinWString> wstr;
        ActorIdentifier actor;
    };

    ORE_ENUM(DataType, kArgument, kContainer, kInt, kBool, kFloat, kString, kWString, kIntArray, kBoolArray, kFloatArray, kStringArray, kWStringArray, kActorIdentifier)

    /// @warning Only usable if type == kContainer.
    const ResMetaData* Get(const StringRef& key, DataType::Type expected_type) const {
        const int idx = dictionary.Get()->FindIndex(key);
        if (idx == -1)
            return nullptr;

        const auto* meta = (&value.container + idx)->Get();
        if (!meta || meta->type != expected_type)
            return nullptr;

        return meta;
    }

    // The game has these as functions of their own.
    bool FindInt(int* result, const StringRef& key) const;
    bool FindBool(bool* result, const StringRef& key) const;
    bool FindFloat(float* result, const StringRef& key) const;
    bool FindString(StringRef* result, const StringRef& key) const;
    bool FindActorIdentifier(StringRef* name, StringRef* sub_name, const StringRef& key) const;

    SizedEnum<DataType::Type, u8> type;
    u16 num_items;
    BinTPtr<ResDic> dictionary;
    Value value;
};

// 0x109ced0, 0x109d4f0, 0x109b810 are the ones that stayed functions of their own.
inline bool ResMetaData::FindInt(int* result, const StringRef& key) const {
    const auto* entry = Get(key, DataType::kInt);
    if (!entry)
        return false;
    *result = entry->value.i;
    return true;
}

inline bool ResMetaData::FindBool(bool* result, const StringRef& key) const {
    bool found = false;
    const int idx = dictionary.Get()->FindIndex(key);
    if (idx != -1) {
        const auto* entry = (&value.container)[idx].Get();
        if (entry && entry->type == DataType::kBool) {
            *result = entry->value.i != 0;
            found = true;
        }
    }
    return found;
}

inline bool ResMetaData::FindFloat(float* result, const StringRef& key) const {
    const auto* entry = Get(key, DataType::kFloat);
    if (!entry)
        return false;
    *result = entry->value.f;
    return true;
}

inline bool ResMetaData::FindString(StringRef* result, const StringRef& key) const {
    bool found = false;
    const int idx = dictionary.Get()->FindIndex(key);
    if (idx != -1) {
        const auto* entry = (&value.container)[idx].Get();
        if (entry && entry->type == DataType::kString) {
            *result = *entry->value.str.Get();
            found = true;
        }
    }
    return found;
}

inline bool ResMetaData::FindActorIdentifier(StringRef* name, StringRef* sub_name, const StringRef& key) const {
    bool found = false;
    const int idx = dictionary.Get()->FindIndex(key);
    if (idx != -1) {
        const auto* entry = (&value.container)[idx].Get();
        if (entry && entry->type == DataType::kActorIdentifier) {
            *name = *entry->value.actor.name.Get();
            *sub_name = *entry->value.actor.sub_name.Get();
            found = true;
        }
    }
    return found;
}

// XXX: is this unused?
struct ResUserData {
    ORE_ENUM(DataType, kInt, kFloat, kString, kWString, kStream)
};

void SwapEndian(ResEndian* endian, ResMetaData* res);

}  // namespace ore
