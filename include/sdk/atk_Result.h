// nn::Result as the sound library uses it.
#pragma once
#include "sdk/base.h"
namespace nn {
class Result { public: bool IsSuccess() const { return value == 0; } bool IsFailure() const { return !IsSuccess(); } u32 GetModule() const { return value & 0x1ff; } u32 GetDescription() const { return (value >> 9) & 0x1fff; } u32 value; };
}
