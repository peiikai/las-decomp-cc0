#pragma once
#include <vector>

namespace nn { namespace hid {
class __attribute__((visibility("default"))) VibrationPlayer {
public:
    bool IsPlaying() const;
    void Stop();
    void Unload();
};
}}  // namespace nn::hid

// Placeholder name: plays controller vibrations.
class VibrationManager {
public:
    VibrationManager();   // 0x0882780
    ~VibrationManager();  // 0x0882ac0
    static VibrationManager& instance() {
        static VibrationManager sInstance;  // 0x1cb1a60
        return sInstance;
    }

    char _000[0x608];
    std::vector<nn::hid::VibrationPlayer*> mPlayers;  // 0x608
    char _620[0x390];
};

void playVibration(int id, float pan);  // 0x0883f60
void stopVibrations(nn::hid::VibrationPlayer** begin, nn::hid::VibrationPlayer** end);  // 0x0882da0
